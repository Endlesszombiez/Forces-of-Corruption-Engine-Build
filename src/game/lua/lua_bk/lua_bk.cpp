// Lua 5.0.2 lgc.c mark phase and the Petroglyph string-table dump.
#include "leaf_api_lua_bk.hpp"
#include "game/lua/temporary_roots.hpp"

#include "game/lua/lua_api.hpp"
#include "game/lua/lua_m/lua_m_common.hpp"

namespace {

using namespace lua50;
using lua_m::GCMarkState;

// These are the inline markobject/reallymarkobject expansions in mark().
// Only the userdata-metatable case calls the out-of-line reallymarkobject.
void reallymarkobject_inline(GCMarkState* st, GCObject* o) {
    o->gch.marked = static_cast<lu_byte>(o->gch.marked | 1);
    switch (o->gch.tt) {
        case LUA_TTABLE:
            reinterpret_cast<Table*>(o)->gclist = st->gray;
            st->gray = o;
            break;
        case LUA_TFUNCTION:
            reinterpret_cast<Closure*>(o)->c.gclist = st->gray;
            st->gray = o;
            break;
        case LUA_TUSERDATA: {
            auto* mt = lua_m::obj2gco(reinterpret_cast<Udata*>(o)->metatable);
            if ((mt->gch.marked & 0x11) == 0) leaf::reallymarkobject(st, mt);
            break;
        }
        case LUA_TTHREAD:
            reinterpret_cast<lua_State*>(o)->gclist = st->gray;
            st->gray = o;
            break;
        case LUA_TPROTO:
            reinterpret_cast<Proto*>(o)->gclist = st->gray;
            st->gray = o;
            break;
        default:
            break;
    }
}

void markobject(GCMarkState* st, GCObject* o) {
    if ((o->gch.marked & 0x11) == 0) reallymarkobject_inline(st, o);
}

void markvalue(GCMarkState* st, const TObject* o) {
    if (o->tt >= LUA_TSTRING) markobject(st, o->value.gc);
}

void markstring(TString* s) {
    s->marked = static_cast<lu_byte>(s->marked | 1);
}

void traverseproto(GCMarkState* st, Proto* p) {
    // Source, upvalue names and local names are dereferenced without null tests.
    markstring(p->source);
    for (int i = 0; i < p->sizek; ++i) {
        if (p->k[i].tt == LUA_TSTRING) {
            markstring(reinterpret_cast<TString*>(p->k[i].value.gc));
        }
    }
    for (int i = 0; i < p->sizeupvalues; ++i) markstring(p->upvalues[i]);
    for (int i = 0; i < p->sizep; ++i) markobject(st, lua_m::obj2gco(p->p[i]));
    for (int i = 0; i < p->sizelocvars; ++i) markstring(p->locvars[i].varname);
}

void propagatemarks(GCMarkState* st) {
    while (st->gray != nullptr) {
        GCObject* o = st->gray;
        switch (o->gch.tt) {
            case LUA_TTABLE: {
                auto* h = reinterpret_cast<Table*>(o);
                st->gray = h->gclist;
                leaf::traversetable(st, h);
                break;
            }
            case LUA_TFUNCTION: {
                auto* cl = reinterpret_cast<Closure*>(o);
                st->gray = cl->c.gclist;
                leaf::traverseclosure(st, cl);
                break;
            }
            case LUA_TTHREAD: {
                auto* thread = reinterpret_cast<lua_State*>(o);
                st->gray = thread->gclist;
                leaf::traversestack(st, thread);
                break;
            }
            case LUA_TPROTO: {
                auto* p = reinterpret_cast<Proto*>(o);
                st->gray = p->gclist;
                traverseproto(st, p);
                break;
            }
            default:
                // The binary leaves the gray head unchanged on this path.
                break;
        }
    }
}

// Strings in weak slots survive; other collectable values use only bit 0,
// including when the object's fixed bit (0x10) is set.
bool iscleared(const TObject* o) {
    if (o->tt == LUA_TSTRING) markstring(reinterpret_cast<TString*>(o->value.gc));
    return o->tt >= LUA_TSTRING && (o->value.gc->gch.marked & 1) == 0;
}

std::ptrdiff_t sizenode(const Table* h) {
    return static_cast<std::int32_t>(std::uint32_t{1} << (h->lsizenode & 31));
}

void clearvalues(GCObject* list) {
    for (; list != nullptr; list = reinterpret_cast<Table*>(list)->gclist) {
        auto* h = reinterpret_cast<Table*>(list);
        // The original sign-extends the counts and walks backwards to zero.
        std::ptrdiff_t remaining = h->sizearray;
        while (remaining != 0) {
            TObject* value = &h->array[--remaining];
            if (iscleared(value)) value->tt = LUA_TNIL;
        }
        remaining = sizenode(h);
        while (remaining != 0) {
            Node* n = &h->node[--remaining];
            if (iscleared(&n->i_val)) {
                n->i_val.tt = LUA_TNIL;
                if (n->i_key.tt >= LUA_TSTRING) n->i_key.tt = LUA_TNONE;
            }
        }
    }
}

void clearkeys(GCObject* list) {
    for (; list != nullptr; list = reinterpret_cast<Table*>(list)->gclist) {
        auto* h = reinterpret_cast<Table*>(list);
        std::ptrdiff_t remaining = sizenode(h);
        while (remaining != 0) {
            Node* n = &h->node[--remaining];
            if (iscleared(&n->i_key)) {
                n->i_val.tt = LUA_TNIL;
                if (n->i_key.tt >= LUA_TSTRING) n->i_key.tt = LUA_TNONE;
            }
        }
    }
}

}  // namespace

namespace leaf {

// Protected-call adapter used by lua_close. Rule 15: the destination is
// void; its residual rax is the stack pointer value also stored to L->top.
void callallgcTM(lua50::lua_State* L) {
    leaf::luaC_callGCTM(L);
}
REIMPL_REPLACE(0x1407b8340, leaf::callallgcTM);

// Petroglyph addition, original name unknown. No known callers.
int Dump_String_Table(lua50::lua_State* L) {
    lua50::global_State* g = lua50::G(L);
    for (int bucket = 0; bucket < g->strt.size; ++bucket) {
        lua50::GCObject* s = g->strt.hash[bucket];
        if (s != nullptr) {
            do {
                // ASSIGNMENT RULING: retain the narrow pointers despite the
                // recovered Wide_Printf_To_Stdout format type. No header
                // declares that private function, so use its exact ABI here.
                reimpl::original<std::int32_t (*)(const wchar_t*, ...)>(0x1401be8c0)(
                    reinterpret_cast<const wchar_t*>(reimpl::at<const char>(0x1408fe648)),
                    reinterpret_cast<const wchar_t*>(lua50::getstr(reinterpret_cast<lua50::TString*>(s))));
                s = s->gch.next;
            } while (s != nullptr);
            g = lua50::G(L);
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1407d13e0, leaf::Dump_String_Table);

// lgc.c mark: trace roots, clear weak values, retain finalizable userdata,
// trace their dependencies, then clear weak keys and newly found weak values.
// The accumulator and return are 64-bit (add r12, rax; mov rax, r12).
std::size_t mark(lua50::lua_State* L) {
    lua50::global_State* g = lua50::G(L);
    GCMarkState st{};
    st.g = g;
    markvalue(&st, &g->_defaultmeta);
    markvalue(&st, &lua50::G(L)->_registry);
    leaf::traversestack(&st, g->mainthread);
    if (L != g->mainthread) markobject(&st, lua_m::obj2gco(L));
    engine::lua::Visit_Temporary_Roots(g,&st,+[](void* context,lua50::GCObject* object){markobject(static_cast<GCMarkState*>(context),object);});
    propagatemarks(&st);

    clearvalues(st.allweak);
    clearvalues(st.weakvalues);
    lua50::GCObject* oldallweak = st.allweak;
    st.allweak = nullptr;
    st.weakvalues = nullptr;

    // Preserve root-list order when moving white, separated userdata with __gc
    // to the front of tmudata. Weak-key tables remain on their original list.
    lua50::GCObject* pending = nullptr;
    lua50::GCObject** tail = &pending;
    lua50::GCObject** link = &lua50::G(L)->rootudata;
    lua50::GCObject* o = *link;
    std::size_t deadmem = 0;
    while (o != nullptr) {
        if ((o->gch.marked & 0x11) == 0 && (o->gch.marked & 2) != 0) {
            auto* u = reinterpret_cast<lua50::Udata*>(o);
            if ((u->metatable->flags & 4) == 0 &&
                leaf::luaT_gettm(u->metatable, 2, lua50::G(L)->tmname[2]) != nullptr) {
                deadmem += u->len + sizeof(lua50::Udata);
                *link = o->gch.next;
                o->gch.next = nullptr;
                *tail = o;
                tail = &o->gch.next;
            } else {
                o->gch.marked = static_cast<lua50::lu_byte>(o->gch.marked & ~2);
                link = &o->gch.next;
            }
        } else {
            link = &o->gch.next;
        }
        o = *link;
    }
    *tail = lua50::G(L)->tmudata;
    lua50::G(L)->tmudata = pending;

    for (o = g->tmudata; o != nullptr; o = o->gch.next) reallymarkobject_inline(&st, o);
    propagatemarks(&st);
    clearkeys(oldallweak);
    clearkeys(st.weakkeys);
    clearvalues(st.weakvalues);
    clearkeys(st.allweak);
    clearvalues(st.allweak);
    return deadmem;
}
REIMPL_REPLACE(0x1407bcbb0, leaf::mark);

}  // namespace leaf
