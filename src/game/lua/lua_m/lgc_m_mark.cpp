// lgc.c of Lua 5.0.2: the mark phase (reallymarkobject and the traversal of
// closures, stacks and tables). The gray lists are the GCMarkState heads.

#include "leaf_api_lua_m.hpp"
#include "lua_m_common.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"

#include <cstring>

using namespace lua_m;

namespace {

// lgc.h markobject: an object that is not white (marked or fixed) is skipped.
void markobject(GCMarkState* gray, GCObject* o) {
    if ((o->gch.marked & kMarkedOrFixed) == 0) leaf::reallymarkobject(gray, o);
}

}  // namespace

namespace leaf {

// lgc.c reallymarkobject: marks o and pushes it onto the gray list it belongs to
// (tables, closures, threads and protos have a gclist field). Userdata are never
// gray: their metatable is marked at once, and the loop continues with it.
void reallymarkobject(GCMarkState* gray, GCObject* o) {
    for (;;) {
        o->gch.marked = static_cast<lu_byte>(o->gch.marked | 1);
        const int tt = o->gch.tt;
        if (tt == lua50::LUA_TTABLE) {
            Table* h = reinterpret_cast<Table*>(o);
            h->gclist = gray->gray;
            gray->gray = o;
            return;
        }
        if (tt == lua50::LUA_TFUNCTION) {
            lua50::Closure* cl = reinterpret_cast<lua50::Closure*>(o);
            cl->c.gclist = gray->gray;
            gray->gray = o;
            return;
        }
        if (tt != lua50::LUA_TUSERDATA) break;
        // Udata: a marked metatable (or one that is fixed) ends the walk.
        GCObject* mt = obj2gco(reinterpret_cast<lua50::Udata*>(o)->metatable);
        if ((mt->gch.marked & kMarkedOrFixed) != 0) return;
        o = mt;
    }
    if (o->gch.tt == lua50::LUA_TTHREAD) {
        lua50::lua_State* th = reinterpret_cast<lua50::lua_State*>(o);
        th->gclist = gray->gray;
        gray->gray = o;
    } else if (o->gch.tt == lua50::LUA_TPROTO) {
        lua50::Proto* p = reinterpret_cast<lua50::Proto*>(o);
        p->gclist = gray->gray;
        gray->gray = o;
    }
    // Strings, upvalues and anything else are marked and have no children.
}
REIMPL_REPLACE(0x1407bd6d0, reallymarkobject);

// lgc.c traverseclosure: marks the environment table and the prototype (Lua
// closures) or the upvalue values (C closures; a Lua upvalue is marked once and
// its value followed).
void traverseclosure(GCMarkState* gray, lua50::Closure* cl) {
    if (cl->c.isC == 0) {
        lua50::LClosure* l = &cl->l;
        markobject(gray, l->g.value.gc);
        markobject(gray, obj2gco(l->p));
        for (int i = 0; i < static_cast<int>(static_cast<lu_byte>(l->nupvalues)); ++i) {
            lua50::UpVal* uv = l->upvals[i];
            if (uv->marked == 0) {
                if (iscollectable(&uv->value)) markobject(gray, uv->value.value.gc);
                uv->marked = 1;
            }
        }
    } else {
        for (int i = 0; i < static_cast<int>(static_cast<lu_byte>(cl->c.nupvalues)); ++i) {
            const TObject* o = &cl->c.upvalue[i];
            if (iscollectable(o)) markobject(gray, o->value.gc);
        }
    }
}
REIMPL_REPLACE(0x1407bd850, traverseclosure);

// lgc.c traversestack: marks the globals table of the thread and the live
// stack slots, clears the dead slots up to the highest live top and shrinks
// the CallInfo array and the stack when they are mostly unused.
void traversestack(GCMarkState* gray, lua50::lua_State* L) {
    if (iscollectable(&L->_gt)) markobject(gray, L->_gt.value.gc);
    lua50::StkId lastlive = L->top;
    for (lua50::CallInfo* ci = L->base_ci; ci <= L->ci; ++ci) {
        if (lastlive < ci->top) lastlive = ci->top;
    }
    lua50::StkId o = L->stack;
    for (; o < L->top; ++o) {
        if (iscollectable(o)) markobject(gray, o->value.gc);
    }
    for (; o <= lastlive; ++o) o->tt = lua50::LUA_TNIL;  // only the tag is cleared

    const int ci_used = static_cast<int>(L->ci - L->base_ci);
    const int size_ci = static_cast<int>(L->size_ci);
    if (ci_used * 4 < size_ci && size_ci > 0x10) leaf::luaD_reallocCI(L, size_ci >> 1);

    const int stacksize = L->stacksize;
    if (static_cast<int>(lastlive - L->stack) * 4 < stacksize && stacksize > 0x5a) {
        leaf::luaD_reallocstack(L, stacksize / 2);
    }
}
REIMPL_REPLACE(0x1407bd9d0, traversestack);

// lgc.c traversetable: marks the metatable, reads the __mode tag method and
// keeps weak tables on the gray lists for clearing later. The original reads
// h->metatable without a null test; luaH_new always sets it (defaultmeta).
void traversetable(GCMarkState* gray, Table* h) {
    Table* mt = h->metatable;
    markobject(gray, obj2gco(mt));

    bool weakkey = false;
    bool weakvalue = false;
    if ((mt->flags & kNoModeFlag) == 0) {
        const lua50::TObject* mode = leaf::luaT_gettm(mt, TM_MODE, gray->g->tmname[TM_MODE]);
        if (mode != nullptr && mode->tt == lua50::LUA_TSTRING) {
            const char* s = lua50::getstr(reinterpret_cast<lua50::TString*>(mode->value.gc));
            weakkey = std::strchr(s, 'k') != nullptr;
            weakvalue = std::strchr(s, 'v') != nullptr;
        }
    }
    if (weakkey || weakvalue) {
        h->marked = static_cast<lu_byte>((h->marked & ~(kWeakKeyBit | kWeakValueBit)) |
                                         (weakvalue ? kWeakValueBit : 0) | (weakkey ? kWeakKeyBit : 0));
        GCObject** list;
        if (weakkey) {
            list = weakvalue ? &gray->allweak : &gray->weakkeys;
        } else {
            list = &gray->weakvalues;
        }
        h->gclist = *list;
        *list = obj2gco(h);
    }
    if (!weakvalue) {
        // Array part, last slot first (values only; the key is the index).
        for (int i = h->sizearray - 1; i >= 0; --i) {
            if (iscollectable(&h->array[i])) markobject(gray, h->array[i].value.gc);
        }
    }
    // Hash part, last node first. Weak keys and weak values are not marked.
    const int nodes = 1 << (h->lsizenode & 0x1f);
    for (int i = nodes - 1; i >= 0; --i) {
        lua50::Node* n = &h->node[i];
        if (n->i_val.tt == lua50::LUA_TNIL) continue;
        if (iscollectable(&n->i_key) && !weakkey) markobject(gray, n->i_key.value.gc);
        if (iscollectable(&n->i_val) && !weakvalue) markobject(gray, n->i_val.value.gc);
    }
}
REIMPL_REPLACE(0x1407bdb50, traversetable);

}  // namespace leaf
