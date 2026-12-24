#include "game/lua/lua_v/saved_userdata_cache.hpp"
#include "leaf_api_lua_v.hpp"
#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_i/leaf_api_lua_i.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
// windows.h (pulled in by the statics header) defines LoadString as a macro; keep it out of this file.
#pragma push_macro("LoadString")
#undef LoadString
#include "game/statics/static_templates.hpp"
#pragma pop_macro("LoadString")
#include "game/lua/lua_e/leaf_api_lua_e.hpp"

#include <emmintrin.h>

#include <cstddef>
#include <cstdint>

namespace {

// The loader state the header entry builds on its stack. It is leaf::LoadState
// (lua_i) plus the 4-byte word at +0x24, which luaU_undump zeroes and which the
// shared struct does not name.
struct UndumpState {
    lua50::lua_State* L;             // +0x00
    lua50::ZIO* Z;                   // +0x08
    lua50::Mbuffer* b;               // +0x10
    std::uint8_t petroglyph_18[8];   // +0x18 (not written here)
    std::int32_t swap;               // +0x20 (set by LoadHeader)
    std::int32_t use_index;          // +0x24: nonzero reads the proto index from the stream (see LoadFunction)
    const char* name;                // +0x28
};
static_assert(offsetof(UndumpState, b) == 0x10 && offsetof(UndumpState, swap) == 0x20 &&
              offsetof(UndumpState, use_index) == 0x24 && offsetof(UndumpState, name) == 0x28 &&
              sizeof(UndumpState) == 0x30);

// lundump.c's checkSize: the byte the writer stored for the size of a C type must
// match this build's size. The error exit names the type and both sizes.
void CheckSize(leaf::LoadState* S, const char* type, int expected) {
    int read = leaf::LoadChar(S);
    if (read != expected) {
        leaf::luaG_runerror(S->L, "virtual machine mismatch in %s: size of %s is %d but read %d",  // "virtual machine mismatch in %s: size of %s is %d but read %d"
                            S->name, type, expected, read);
    }
}

}  // namespace

namespace leaf {

// lundump.c: LoadHeader. Checks the signature (LUA_SIGNATURE is "\x1bLup" in this
// build), the version byte (5.1, 0x51), sets S->swap from the endianness byte and
// checks the sizes of int, size_t, Instruction, the four instruction fields and
// lua_Number, then the number format (LUAC_NUM, 3.14159... times 1e7).
void LoadHeader(LoadState* S) {
    const char* p = "\033Lup";  // "\x1bLup"
    for (;;) {
        if (LoadChar(S) != static_cast<signed char>(*p)) {
            luaG_runerror(S->L, "bad signature in %s", S->name);  // "bad signature in %s"
            return;  // not reached: luaG_runerror does not return normally
        }
        ++p;
        if (*p == '\0') break;
    }

    int version = LoadChar(S);
    int minor = version & 0xf;
    int major = version >> 4;
    if (version > 0x51) {
        luaG_runerror(S->L, "%s too new: read version %d.%d; expected at most %d.%d", S->name, major, minor, 5, 1);  // "%s too new: ..."
    } else if (version < 0x51) {
        luaG_runerror(S->L, "%s too old: read version %d.%d; expected at least %d.%d", S->name, major, minor, 5, 1);  // "%s too old: ..."
    }

    S->swap = (LoadChar(S) != 1) ? 1 : 0;

    CheckSize(S, "int", 4);   // "int"
    CheckSize(S, "size_t", 8);   // "size_t"
    CheckSize(S, "Instruction", 4);   // "Instruction"
    CheckSize(S, "OP", 6);   // "OP"  (SIZE_OP)
    CheckSize(S, "A", 8);   // "A"   (SIZE_A)
    CheckSize(S, "B", 9);   // "B"   (SIZE_B)
    CheckSize(S, "C", 9);   // "C"   (SIZE_C)
    CheckSize(S, "number", 8);   // "number" (lua_Number)

    lua50::lua_Number x;
    LoadBlock(S, &x, 8);
    // cvttsd2si: the truncated value must be the writer's 31415926 (LUAC_NUM).
    if (_mm_cvttsd_si32(_mm_set_sd(x)) != 0x1df5e76) {
        luaG_runerror(S->L, "unknown number format in %s", S->name);  // "unknown number format in %s"
    }
}
REIMPL_REPLACE(0x1407c3f30, leaf::LoadHeader);

// lundump.c: luaU_undump. The chunk name comes from the reader (Z->name, offset 0x20):
// "@" and "=" prefixes are dropped, a chunk starting with ESC (the binary signature) is
// called "binary string". Then the header is checked (LoadHeader) and the main
// function is loaded with no enclosing source (LoadFunction(S, NULL)); that
// function's Proto is returned in rax.
lua50::Proto* luaU_undump(lua50::lua_State* L, lua50::ZIO* Z, lua50::Mbuffer* buff) {
    UndumpState S;
    const char* src = Z->name;
    char c = *src;
    if (c == '@' || c == '=') {
        S.name = src + 1;
    } else if (c == '\x1b') {
        S.name = "binary string";  // "binary string"
    } else {
        S.name = src;
    }
    S.L = L;
    S.Z = Z;
    S.b = buff;
    S.use_index = 0;  // top-level chunk: its proto gets no registry index
    auto* state = reinterpret_cast<LoadState*>(&S);
    LoadHeader(state);
    return LoadFunction(state, nullptr);
}
REIMPL_REPLACE(0x1407c4fb0, leaf::luaU_undump);


// Petroglyph addition, original name unknown: reads one tagged value written by the
// save-game writer (lua_q DumpValue). The tag is stored in the value first; then
// 0 = nil, 1 = boolean (one byte), 2 = light userdata and 3 = number (8 bytes each),
// 4 = string (LoadString), 5 = table (registry index in L->save_tables), 6 = function
// (a flag byte: nonzero is a C closure, zero a Lua closure; both read a proto or
// cclosure index and an upvalue count, C closures then read their upvalues through
// this function), 7 = userdata (registry index; index 0 makes the value nil), 8 =
// thread (index). Any other tag keeps only the stored tag.
void LoadObject(lua50::TObject* out, LoadState* S) {
    lua50::lua_State* L = S->L;
    int tag = LoadChar(S);
    out->tt = tag;
    switch (tag) {
    case lua50::LUA_TBOOLEAN:
        out->value.b = LoadChar(S);
        break;
    case lua50::LUA_TLIGHTUSERDATA:
        LoadBlock(S, &out->value.p, 8);
        break;
    case lua50::LUA_TNUMBER:
        LoadBlock(S, &out->value.n, 8);
        break;
    case lua50::LUA_TSTRING:
        out->value.gc = reinterpret_cast<lua50::GCObject*>(LoadString(S));
        break;
    case lua50::LUA_TTABLE: {
        std::int32_t index = LoadInt(S);
        out->value.gc = reinterpret_cast<lua50::GCObject*>(statics::One_Based_Element_Or_Null<0x38>(reinterpret_cast<const std::uint8_t*>(L), index));
        break;
    }
    case lua50::LUA_TFUNCTION: {
        if (LoadChar(S) != 0) {
            // C closure: cclosure index, upvalue count, then the upvalues.
            std::int32_t index = LoadInt(S);
            std::int32_t nups = LoadInt(S);
            lua50::CClosure* c = Petroglyph_CClosure_By_Index(L, index);
            for (std::int32_t i = 0; i < nups; ++i) {
                LoadObject(&c->upvalue[i], S);
            }
            out->value.gc = reinterpret_cast<lua50::GCObject*>(c);
        } else {
            // Lua closure: proto index, upvalue count; the environment is the state's _gt.
            std::int32_t index = LoadInt(S);
            std::int32_t nups = LoadInt(S);
            lua50::LClosure* cl = luaF_newLclosure(L, nups, &L->_gt);
            cl->p = Petroglyph_Proto_By_Index(L, index);
            out->value.gc = reinterpret_cast<lua50::GCObject*>(cl);
        }
        break;
    }
    case lua50::LUA_TUSERDATA: {
        std::int32_t index = LoadInt(S);
        if (index == 0) {
            out->tt = lua50::LUA_TNIL;  // registry index 0: a nil userdata
        } else {
            out->value.gc = reinterpret_cast<lua50::GCObject*>(statics::One_Based_Element_Or_Null<0x48>(reinterpret_cast<const std::uint8_t*>(L), index));
        }
        break;
    }
    case lua50::LUA_TTHREAD: {
        std::int32_t index = LoadInt(S);
        out->value.gc = reinterpret_cast<lua50::GCObject*>(thread_at_index(L, index));
        break;
    }
    default:
        break;
    }
}
REIMPL_REPLACE(0x1407c4520, leaf::LoadObject);

// Petroglyph addition, original name unknown: the loader for DumpTables (lua_q). For
// each table in L->save_tables, in order: a flag byte (nonzero: a metatable follows,
// as a registry index found in L->save_metatables), the (key, value) pairs read with
// LoadObject until a nil key (a pair whose value is nil is read but not stored), and
// the table's flags byte (the metamethod-absence cache).
void LoadTables(LoadState* S) {
    lua50::lua_State* L = S->L;
    for (int i = 0; i < L->save_tables.count; ++i) {
        if (LoadChar(S) != 0) {
            std::int32_t index = LoadInt(S);
            L->save_tables.array[i]->metatable =
                reinterpret_cast<lua50::Table*>(statics::One_Based_Element_Or_Null<0x28>(reinterpret_cast<const std::uint8_t*>(L), index));
        }
        lua50::TObject key;
        LoadObject(&key, S);
        while (key.tt != lua50::LUA_TNIL) {
            lua50::TObject val;
            LoadObject(&val, S);
            if (val.tt != lua50::LUA_TNIL) {
                lua50::TObject* slot = luaH_set(L, L->save_tables.array[i], &key);
                slot->tt = val.tt;
                slot->value = val.value;
            }
            LoadObject(&key, S);
        }
        L->save_tables.array[i]->flags = static_cast<lua50::lu_byte>(LoadChar(S));
    }
}
REIMPL_REPLACE(0x1407c4c90, leaf::LoadTables);


// lundump.c: the local-variable part of LoadDebug (after the line info, which
// LoadFunction reads itself). Count n, then n {varname, startpc, endpc}: the name is
// a LoadString, the two pcs are LoadInts. The array is allocated as n * 16 bytes.
void LoadLocVars(LoadState* S, lua50::Proto* f) {
    std::int32_t n = LoadInt(S);
    f->locvars = static_cast<lua50::LocVar*>(
        luaM_realloc(S->L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(n) << 4)));
    f->sizelocvars = n;
    for (std::int32_t i = 0; i < n; ++i) {
        f->locvars[i].varname = LoadString(S);
        f->locvars[i].startpc = LoadInt(S);
        f->locvars[i].endpc = LoadInt(S);
    }
}
REIMPL_REPLACE(0x1407c4260, leaf::LoadLocVars);


// lundump.c: LoadConstants. n constants, each a tag byte (0 nil, 3 number, 4 string;
// any other tag is an error, reported with the tag and the chunk name) and its value;
// then the child prototypes: a count and one LoadFunction per child, with the parent's
// source as the default source. Constants and children are allocated as n * 16 and
// n * 8 bytes.
void LoadConstants(LoadState* S, lua50::Proto* f) {
    lua50::lua_State* L = S->L;
    std::int32_t n = LoadInt(S);
    f->k = static_cast<lua50::TObject*>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(n) << 4)));
    f->sizek = n;
    for (std::int32_t i = 0; i < n; ++i) {
        lua50::TObject* o = &f->k[i];
        int t = LoadChar(S);
        switch (t) {
        case lua50::LUA_TNIL:
            o->tt = lua50::LUA_TNIL;
            break;
        case lua50::LUA_TNUMBER: {
            o->tt = lua50::LUA_TNUMBER;
            lua50::lua_Number d;
            LoadBlock(S, &d, 8);
            o->value.n = d;
            break;
        }
        case lua50::LUA_TSTRING:
            o->tt = lua50::LUA_TSTRING;
            o->value.gc = reinterpret_cast<lua50::GCObject*>(LoadString(S));
            break;
        default:
            luaG_runerror(L, "bad constant type (%d) in %s", t, S->name);  // "bad constant type (%d) in %s"
            break;
        }
    }

    std::int32_t np = LoadInt(S);
    f->p = static_cast<lua50::Proto**>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(np) << 3)));
    f->sizep = np;
    for (std::int32_t i = 0; i < np; ++i) {
        f->p[i] = LoadFunction(S, f->source);
    }
}
REIMPL_REPLACE(0x1407c3a50, leaf::LoadConstants);


// lundump.c: LoadFunction. Reads one prototype: source (null means the parent's source
// p), line defined, the registry index (-1 unless use_index is set), the four header
// bytes, the line info, the local variables, the upvalue names (the count must be 0 or
// equal nups), the constants and children, and the code, which must pass the bytecode
// check (luaG_checkcode, 0x1407babb0).
lua50::Proto* LoadFunction(LoadState* S, lua50::TString* p) {
    UndumpState* U = reinterpret_cast<UndumpState*>(S);
    lua50::lua_State* L = S->L;
    lua50::TString* source = LoadString(S);
    std::int32_t lineDefined = LoadInt(S);
    std::int32_t index = LoadInt(S);
    lua50::Proto* f = luaF_newproto(L, U->use_index == 0 ? -1 : index);
    f->source = source != nullptr ? source : p;
    f->lineDefined = lineDefined;
    f->nups = static_cast<lua50::lu_byte>(LoadChar(S));
    f->numparams = static_cast<lua50::lu_byte>(LoadChar(S));
    f->is_vararg = static_cast<lua50::lu_byte>(LoadChar(S));
    f->maxstacksize = static_cast<lua50::lu_byte>(LoadChar(S));

    std::int32_t nlines = LoadInt(S);
    f->lineinfo = static_cast<int*>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(nlines) << 2)));
    f->sizelineinfo = nlines;
    LoadVector(S, f->lineinfo, nlines, sizeof(int));

    LoadLocVars(S, f);

    std::int32_t nupvals = LoadInt(S);
    if (nupvals != 0 && nupvals != f->nups) {
        luaG_runerror(L, "bad nupvalues in %s: read %d; expected %d", S->name, nupvals, f->nups);  // "bad nupvalues in %s: read %d; expected %d"
    }
    f->upvalues = static_cast<lua50::TString**>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(nupvals) << 3)));
    f->sizeupvalues = nupvals;
    for (std::int32_t i = 0; i < nupvals; ++i) {
        f->upvalues[i] = LoadString(S);
    }

    LoadConstants(S, f);

    std::int32_t ncode = LoadInt(S);
    f->code = static_cast<lua50::Instruction*>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(ncode) << 2)));
    f->sizecode = ncode;
    LoadVector(S, f->code, ncode, sizeof(lua50::Instruction));
    if (Findsetreg_At_Proto_End(f) == 0) {
        luaG_runerror(L, "bad code in %s", S->name);  // "bad code in %s"
    }
    return f;
}
REIMPL_REPLACE(0x1407c3cb0, leaf::LoadFunction);


// Petroglyph globals of the save-game loader: a list of {userdata, key} records (16
// bytes each) that maps the key written for each userdata to the one created for it.
// The list is shared by every load, so a userdata seen in an earlier load is reused.
using SavedUdataRecord=engine::lua::Saved_Userdata_Record;
static_assert(sizeof(SavedUdataRecord) == 0x10);

// Petroglyph addition, original name unknown: the save-game loader's registry part
// (counterpart of the writer's registries). Reads the counts of metatables, tables and
// userdata into the lua_State registries (lua50.hpp), allocates each array rounded up
// to 16 entries plus 16, creates the metatables and tables as empty tables (the first
// table is the globals table), then reads each userdata as an 8-byte key and a 4-byte
// size, reusing the userdata already in the shared list for that key or creating one.
void LoadSaveRegistries(LoadState* S) {
    lua50::lua_State* L = S->L;
    L->save_metatables.count = LoadInt(S);
    L->save_tables.count = LoadInt(S);
    L->save_userdata.count = LoadInt(S);

    L->save_metatables.capacity = (L->save_metatables.count & static_cast<int>(0xfffffff0)) + 0x10;
    L->save_metatables.array = static_cast<lua50::Table**>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(L->save_metatables.capacity) << 3)));
    L->save_tables.capacity = (L->save_tables.count & static_cast<int>(0xfffffff0)) + 0x10;
    L->save_tables.array = static_cast<lua50::Table**>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(L->save_tables.capacity) << 3)));
    L->save_userdata.capacity = (L->save_userdata.count & static_cast<int>(0xfffffff0)) + 0x10;
    L->save_userdata.array = static_cast<void**>(
        luaM_realloc(L, nullptr, 0, static_cast<lua50::lu_mem>(static_cast<std::uint32_t>(L->save_userdata.capacity) << 3)));

    for (int i = 0; i < L->save_metatables.count; ++i) {
        L->save_metatables.array[i] = luaH_new(L, 0, 0);
    }
    L->save_tables.array[0] = reinterpret_cast<lua50::Table*>(L->_gt.value.gc);  // the globals table
    for (int i = 1; i < L->save_tables.count; ++i) {
        L->save_tables.array[i] = luaH_new(L, 0, 0);
    }

    SavedUdataRecord** list = &engine::lua::Load_Userdata_Cache().Data;
    int* list_capacity = &engine::lua::Load_Userdata_Cache().Capacity;
    int* list_count = &engine::lua::Load_Userdata_Cache().Count;
    for (int i = 0; i < L->save_userdata.count; ++i) {
        std::uint64_t key = 0;
        LoadBlock(S, &key, 8);
        std::int32_t size = LoadInt(S);

        if (*list == nullptr) {
            *list_capacity = 0x10;
            *list = static_cast<SavedUdataRecord*>(luaM_realloc(L, nullptr, 0, 0x100));
        } else if (*list_capacity < *list_count + 1) {
            *list = static_cast<SavedUdataRecord*>(luaM_growaux_(L, *list, list_capacity, 0x10, 0x7ffffffd,
                                                                 "uarray size overflow"));  // "uarray size overflow"
        }

        void* udata = nullptr;
        bool found = false;
        for (int j = 0; j < *list_count; ++j) {
            if ((*list)[j].key == key) {
                udata = (*list)[j].udata;
                found = true;
                break;
            }
        }
        if (!found) {
            SavedUdataRecord* slot = *list + *list_count;
            udata = luaS_newudata(L, static_cast<std::size_t>(static_cast<std::int64_t>(size)));
            *list_count = *list_count + 1;
            slot->udata = udata;
            slot->key = key;
        }
        L->save_userdata.array[i] = udata;
    }
}
REIMPL_REPLACE(0x1407c4820, leaf::LoadSaveRegistries);

}  // namespace leaf
