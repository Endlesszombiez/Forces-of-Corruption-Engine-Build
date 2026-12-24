// Petroglyph save-state writer, part 1: header, strings, values, tables, metatables,
// protos (ldump.c functions with the Petroglyph registries). Recovered from
// 0x1407c0f70, 0x1407c1380, 0x1407c14e0, 0x1407c15c0, 0x1407c1bc0, 0x1407c1c50,
// 0x1407c1f40, 0x1407c20a0 and 0x1407c27a0. Root-proto collection is in
// lua_q_roots.cpp. Calls to unrecovered code use reimpl::call; luaH_next,
// luaM_realloc and find_thread_index are the recovered leaf entry points.

#include "leaf_api_lua_q.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_q/lua_q_common.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

using namespace lua50;
using lua_q::DumpBlock;
using lua_q::DumpByte;
using lua_q::DumpState;
using lua_q::SaveStateView;
using lua_q::View;

static_assert(sizeof(Value) == 8);

namespace leaf {

// lundump.c's counterpart in ldump.c: the Petroglyph header, 12 writes in this order:
// the 4 signature bytes at 0x1408fd714, version 0x51, endianness (a folded "return 1"
// stub at 0x14018ceb0), then the sizes and flags of the build: 4, 8, 4, 6, 8, 9, 9, 8.
// The last write is the lua_Number test value 31415926.535897933 at 0x1408fd740.
// The meaning of the 6, 8, 9, 9, 8 bytes is not identified.
void DumpHeader(DumpState* D) {
    DumpBlock(D, "\x1bLup", 4);
    DumpByte(D, 0x51);
    DumpByte(D, static_cast<lu_byte>(tiny::Return_Constant<0x1>()));
    DumpByte(D, 4);
    DumpByte(D, 8);
    DumpByte(D, 4);
    DumpByte(D, 6);
    DumpByte(D, 8);
    DumpByte(D, 9);
    DumpByte(D, 9);
    DumpByte(D, 8);
    const double number_test = 31415926.535897933;
    DumpBlock(D, &number_test, 8);
}

// A TString as a length word and its bytes, length including the NUL. A null
// string writes a zero length word and nothing else.
void DumpString(TString* ts, DumpState* D) {
    if (ts != nullptr) {
        std::size_t len = ts->len + 1;
        DumpBlock(D, &len, 8);
        DumpBlock(D, getstr(ts), len);
    } else {
        std::size_t zero = 0;
        DumpBlock(D, &zero, 8);
    }
}

// Writes a TObject: the type tag (1 byte) and its data when not skip. With skip set
// nothing is written for the value itself; the referenced objects are visited
// instead (a registration pass). Tables, metatables and userdata go through the
// registries of the state, closures and threads through the registry indices.
void DumpValue(const TObject* o, DumpState* D, bool skip) {
    lua_State* L = D->L;
    if (!skip) {
        DumpByte(D, static_cast<lu_byte>(o->tt));
    }
    switch (o->tt) {
    case LUA_TBOOLEAN: {
        if (!skip) {
            DumpByte(D, static_cast<lu_byte>(o->value.b));
            return;
        }
        break;
    }
    case LUA_TLIGHTUSERDATA:
    case LUA_TNUMBER: {
        if (!skip) {
            DumpBlock(D, &o->value, 8);
            return;
        }
        break;
    }
    case LUA_TSTRING: {
        if (!skip) {
            DumpString(reinterpret_cast<TString*>(o->value.gc), D);
            return;
        }
        break;
    }
    case LUA_TTABLE: {
        DumpTable(reinterpret_cast<Table*>(o->value.gc), D, skip);
        return;
    }
    case LUA_TFUNCTION: {
        Closure* cl = reinterpret_cast<Closure*>(o->value.gc);
        if (!skip) {
            DumpByte(D, cl->l.isC);
        }
        if (cl->l.isC == 0) {
            // Lua closure: its Proto index and upvalue count only.
            if (!skip) {
                int index = cl->l.p->index;
                DumpBlock(D, &index, 4);
                std::uint32_t nups = cl->l.nupvalues;
                DumpBlock(D, &nups, 4);
            }
            return;
        }
        // C closure: its registry index, upvalue count and the upvalues.
        if (!skip) {
            int index = cl->c.index;
            DumpBlock(D, &index, 4);
            std::uint32_t nups = cl->c.nupvalues;
            DumpBlock(D, &nups, 4);
        }
        if (cl->c.nupvalues != 0) {
            for (int i = 0; i < static_cast<int>(cl->c.nupvalues); ++i) {
                DumpValue(&cl->c.upvalue[i], D, skip);
            }
        }
        return;
    }
    case LUA_TUSERDATA: {
        Udata* u = reinterpret_cast<Udata*>(o->value.gc);
        int index = lua_q::userdata_index(L, u);
        if (!skip) {
            DumpBlock(D, &index, 4);
            return;
        }
        if (index != 0) {
            return;  // already registered
        }
        // The userdata hook (save-game path only) may refuse the userdata; the
        // index it is given is the next free slot of the userdata registry.
        if (D->userdata_hook != nullptr) {
            int next_index = lua_q::View(L)->userdata.count + 1;
            if (D->userdata_hook(L, 1, next_index, u + 1, u->len, D->data) == 0) {
                return;
            }
        }
        lua_q::userdata_add(L, u);
        if (u->metatable != nullptr) {
            DumpMetaTable(u->metatable, D, true);
        }
        return;
    }
    case LUA_TTHREAD: {
        if (!skip) {
            int index = find_thread_index(L, reinterpret_cast<lua_State*>(o->value.gc));
            DumpBlock(D, &index, 4);
        }
        return;
    }
    default:
        break;
    }
}

// A table as a registry index when not skip; otherwise the table is registered and,
// with skip, its metatable and its entries are visited (metatable first).
void DumpTable(Table* t, DumpState* D, bool skip) {
    lua_State* L = D->L;
    if (!skip) {
        int index = lua_q::table_index(L, t);
        DumpBlock(D, &index, 4);
        return;
    }
    if (lua_q::table_index(L, t) != 0) {
        return;  // already registered
    }
    lua_q::table_add(L, t);
    Table* mt = t->metatable;
    if (mt != nullptr && lua_q::metatable_index(L, mt) == 0) {
        lua_q::metatable_add(L, mt);
        TObject kv[2] = {};
        kv[0].tt = LUA_TNIL;
        while (luaH_next(L, mt, kv) != 0) {
            DumpValue(&kv[0], D, true);
            DumpValue(&kv[1], D, true);
        }
    }
    TObject kv[2] = {};
    kv[0].tt = LUA_TNIL;
    while (luaH_next(L, t, kv) != 0) {
        DumpValue(&kv[0], D, true);
        DumpValue(&kv[1], D, true);
    }
}

// Metatable reference. Without flag: the metatable's registry index. With flag: the
// metatable is registered (if new) and its entries are visited.
void DumpMetaTable(Table* t, DumpState* D, bool flag) {
    lua_State* L = D->L;
    if (flag && lua_q::metatable_index(L, t) != 0) {
        return;
    }
    if (!flag) {
        int index = lua_q::metatable_index(L, t);
        DumpBlock(D, &index, 4);
        return;
    }
    lua_q::metatable_add(L, t);
    TObject kv[2] = {};
    kv[0].tt = LUA_TNIL;
    while (luaH_next(L, t, kv) != 0) {
        DumpValue(&kv[0], D, true);
        DumpValue(&kv[1], D, true);
    }
}

// Writes every registered metatable: its entries (key, value), a nil tag as the end
// marker, then the table's flags byte (the metamethod-absence cache at +0xa).
void DumpMetaTables(DumpState* D) {
    lua_State* L = D->L;
    SaveStateView* S = View(L);
    for (int i = 0; i < S->metatables.count; ++i) {
        Table* t = S->metatables.array[i];
        TObject kv[2] = {};
        kv[0].tt = LUA_TNIL;
        while (luaH_next(L, t, kv) != 0) {
            DumpValue(&kv[0], D, false);
            DumpValue(&kv[1], D, false);
        }
        DumpByte(D, 0);
        DumpByte(D, t->flags);
    }
}

// Writes every registered table: a byte telling whether it has a metatable, the
// metatable's registry index when it has one, then the entries, the nil end marker
// and the flags byte, as DumpMetaTables does.
void DumpTables(DumpState* D) {
    lua_State* L = D->L;
    SaveStateView* S = View(L);
    for (int i = 0; i < S->tables.count; ++i) {
        Table* t = S->tables.array[i];
        DumpByte(D, t->metatable != nullptr ? 1 : 0);
        if (t->metatable != nullptr) {
            int index = lua_q::metatable_index(L, t->metatable);
            DumpBlock(D, &index, 4);
        }
        TObject kv[2] = {};
        kv[0].tt = LUA_TNIL;
        while (luaH_next(L, t, kv) != 0) {
            DumpValue(&kv[0], D, false);
            DumpValue(&kv[1], D, false);
        }
        DumpByte(D, 0);
        DumpByte(D, t->flags);
    }
}

// One Proto (ldump.c DumpFunction): source (null when it is the parent's), line
// numbers, the index, the flags, line info, local variables, upvalue names,
// constants, child protos and code. The child protos get the source of this proto
// as their parent. The index field is a Petroglyph addition (Proto::index).
void DumpFunction(const Proto* f, const TString* parent, DumpState* D) {
    DumpString(f->source == parent ? nullptr : f->source, D);
    DumpBlock(D, &f->lineDefined, 4);
    DumpBlock(D, &f->index, 4);
    DumpByte(D, f->nups);
    DumpByte(D, f->numparams);
    DumpByte(D, f->is_vararg);
    DumpByte(D, f->maxstacksize);
    int sizelineinfo = f->sizelineinfo;
    DumpBlock(D, &sizelineinfo, 4);
    DumpBlock(D, f->lineinfo, static_cast<std::size_t>(sizelineinfo) << 2);
    int sizelocvars = f->sizelocvars;
    DumpBlock(D, &sizelocvars, 4);
    for (int i = 0; i < sizelocvars; ++i) {
        const LocVar& lv = f->locvars[i];
        DumpString(lv.varname, D);
        DumpBlock(D, &lv.startpc, 4);
        DumpBlock(D, &lv.endpc, 4);
    }
    int sizeupvalues = f->sizeupvalues;
    DumpBlock(D, &sizeupvalues, 4);
    for (int i = 0; i < sizeupvalues; ++i) {
        DumpString(f->upvalues[i], D);
    }
    int sizek = f->sizek;
    DumpBlock(D, &sizek, 4);
    for (int i = 0; i < sizek; ++i) {
        const TObject* k = &f->k[i];
        DumpByte(D, static_cast<lu_byte>(k->tt));
        if (k->tt == LUA_TNUMBER) {
            DumpBlock(D, &k->value, 8);
        } else if (k->tt == LUA_TSTRING) {
            DumpString(reinterpret_cast<TString*>(k->value.gc), D);
        }
    }
    int sizep = f->sizep;
    DumpBlock(D, &sizep, 4);
    for (int i = 0; i < sizep; ++i) {
        DumpFunction(f->p[i], f->source, D);
    }
    int sizecode = f->sizecode;
    DumpBlock(D, &sizecode, 4);
    DumpBlock(D, f->code, static_cast<std::size_t>(sizecode) << 2);
}

// luaU_dump (ldump.c): the header, then the Proto. The writer state has no userdata
// hook here.
void luaU_dump(lua_State* L, const Proto* f, lua_Chunkwriter writer, void* data) {
    DumpState D = {L, writer, data, nullptr};
    DumpHeader(&D);
    DumpFunction(f, nullptr, &D);
}

}  // namespace leaf

REIMPL_REPLACE(0x1407c1380, leaf::DumpHeader);
REIMPL_REPLACE(0x1407c1bc0, leaf::DumpString);
REIMPL_REPLACE(0x1407c1c50, leaf::DumpValue);
REIMPL_REPLACE(0x1407c1f40, leaf::DumpTable);
REIMPL_REPLACE(0x1407c14e0, leaf::DumpMetaTable);
REIMPL_REPLACE(0x1407c15c0, leaf::DumpMetaTables);
REIMPL_REPLACE(0x1407c20a0, leaf::DumpTables);
REIMPL_REPLACE(0x1407c0f70, leaf::DumpFunction);
REIMPL_REPLACE(0x1407c27a0, leaf::luaU_dump);
