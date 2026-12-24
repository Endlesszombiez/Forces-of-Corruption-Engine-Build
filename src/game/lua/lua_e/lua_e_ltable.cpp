#include "leaf_api_lua_e.hpp"
#include "lua_e_common.hpp"

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

using namespace lua50;

namespace leaf {
namespace {

// Node positions (ltable.c). The hash part has 1 << lsizenode nodes; a table with
// lsizenode 0 points at the shared G->dummynode.
int sizenode(const Table* t) {
    return 1 << (t->lsizenode & 0x1f);
}

Node* hashpow2(Table* t, lu_hash h) {
    return &t->node[h & static_cast<lu_hash>(sizenode(t) - 1)];
}

Node* hashmod(Table* t, lu_hash n) {
    return &t->node[n % (static_cast<lu_hash>(sizenode(t) - 1) | 1U)];
}

// hashnum: the hash of 1.0 + n is the sum of its two 32-bit halves.
Node* hashnum(Table* t, lua_Number n) {
    n += 1.0;
    const std::uint64_t bits = std::bit_cast<std::uint64_t>(n);
    const lu_hash hi = static_cast<lu_hash>(bits >> 32);
    const lu_hash lo = static_cast<lu_hash>(bits);
    return hashmod(t, hi + lo);
}

}  // namespace

// mainposition: the node a key hashes to. Booleans and strings use the power-of-two
// mask; numbers, light userdata and collectable objects use the modulo of the low 32 bits.
Node* mainposition(Table* t, const TObject* key) {
    switch (key->tt) {
    case LUA_TNUMBER:
        return hashnum(t, key->value.n);
    case LUA_TSTRING:
        return hashpow2(t, reinterpret_cast<TString*>(key->value.gc)->hash);
    case LUA_TBOOLEAN:
        return hashpow2(t, static_cast<lu_hash>(key->value.b));
    default:
        return hashmod(t, static_cast<lu_hash>(reinterpret_cast<std::uintptr_t>(key->value.p)));
    }
}

// luaH_free: releases the hash part (when it is not the dummy node), the array part
// and the table itself.
void luaH_free(lua_State* L, Table* t) {
    if (t->lsizenode != 0) {
        luaM_realloc(L, t->node, static_cast<lu_mem>(sizenode(t)) * 0x28, 0);
    }
    luaM_realloc(L, t->array, static_cast<lu_mem>(t->sizearray) << 4, 0);
    luaM_realloc(L, t, 0x40, 0);
}

// luaH_get: the slot holding the value of key, or luaO_nilobject when the key is absent.
const TObject* luaH_get(Table* t, const TObject* key) {
    switch (key->tt) {
    case LUA_TNIL:
        return nilobject();
    case LUA_TNUMBER: {
        const int k = static_cast<int>(key->value.n);
        if (static_cast<lua_Number>(k) == key->value.n) return luaH_getnum(t, k);
        break;
    }
    case LUA_TSTRING:
        return luaH_getstr(t, reinterpret_cast<TString*>(key->value.gc));
    default:
        break;
    }
    Node* n = mainposition(t, key);
    do {
        if (lua_e_detail::luaO_rawequalObj(reinterpret_cast<const TObject*>(n), key)) return &n->i_val;
        n = n->next;
    } while (n != nullptr);
    return nilobject();
}

// luaH_getnum: the slot for an integer key, from the array part or the hash part.
const TObject* luaH_getnum(Table* t, int key) {
    if (0 < key && key <= t->sizearray) return &t->array[key - 1];
    const lua_Number nk = static_cast<lua_Number>(key);
    Node* n = hashnum(t, nk);
    do {
        if (n->i_key.tt == LUA_TNUMBER && n->i_key.value.n == nk) return &n->i_val;
        n = n->next;
    } while (n != nullptr);
    return nilobject();
}

// luaH_getstr: the slot for an interned string key (compared by pointer).
const TObject* luaH_getstr(Table* t, TString* key) {
    Node* n = hashpow2(t, key->hash);
    do {
        if (n->i_key.tt == LUA_TSTRING && n->i_key.value.gc == reinterpret_cast<GCObject*>(key)) return &n->i_val;
        n = n->next;
    } while (n != nullptr);
    return nilobject();
}

// setnodevector: gives t a hash part of 1 << lsize nodes, all empty. lsize 0 uses the
// shared dummy node. The "table overflow" check is the stock one (lsize at most 24).
void setnodevector(lua_State* L, Table* t, int lsize) {
    const int size = 1 << (lsize & 0x1f);
    bool dummy = false;
    if (lsize < 0x19) {
        dummy = (lsize == 0);
    } else {
        lua_e_detail::luaG_runerror(L, "table overflow");  // "table overflow"
    }
    if (dummy) {
        t->node = &G(L)->dummynode[0];
    } else {
        t->node = reinterpret_cast<Node*>(luaM_realloc(L, nullptr, 0, static_cast<lu_mem>(size) * 0x28));
        for (int i = 0; i < size; ++i) {
            t->node[i].next = nullptr;
            t->node[i].i_key.tt = LUA_TNIL;
            t->node[i].i_val.tt = LUA_TNIL;
        }
    }
    t->lsizenode = static_cast<lu_byte>(lsize);
    t->firstfree = &t->node[size - 1];
}

// luaH_resizearray: resizes the array part to nasize; the new slots are nil.
void luaH_resizearray(lua_State* L, Table* t, int nasize) {
    const int oldasize = t->sizearray;
    t->array = reinterpret_cast<TObject*>(luaM_realloc(L, t->array, static_cast<lu_mem>(oldasize) << 4,
                                                       static_cast<lu_mem>(nasize) << 4));
    for (int i = oldasize; i < nasize; ++i) t->array[i].tt = LUA_TNIL;
    t->sizearray = nasize;
}

// luaH_new: a table with an array part of narray slots and a hash part of 1 << lsize nodes.
Table* luaH_new(lua_State* L, int narray, int lsize) {
    Table* t = reinterpret_cast<Table*>(luaM_realloc(L, nullptr, 0, 0x40));
    lua_e_detail::luaC_link(L, reinterpret_cast<GCObject*>(t), LUA_TTABLE);
    t->metatable = reinterpret_cast<Table*>(defaultmeta(L)->value.gc);
    t->flags = 0xff;
    t->lsizenode = 0;
    t->array = nullptr;
    t->node = nullptr;
    t->sizearray = 0;
    luaH_resizearray(L, t, narray);
    setnodevector(L, t, lsize);
    return t;
}

// newkey: inserts a key that is not in t and returns its value slot. A colliding node
// that is not in its main position is moved to the free node. When no free node is
// left, the table is counted and resized, and the key is looked up again with a nil
// value for the caller to fill.
TObject* newkey(lua_State* L, Table* t, const TObject* key) {
    // Failed full-table rehash leaves the last free key occupied. Recover
    // storage before another insertion can overwrite that occupied node.
    if (t->firstfree->i_key.tt != LUA_TNIL) {
        luaH_resize(L, t, t->sizearray, static_cast<int>(t->lsizenode) + 1);
    }
    Node* mp = mainposition(t, key);
    Node* n = mp;
    if (mp->i_val.tt != LUA_TNIL) {
        Node* othern = mainposition(t, reinterpret_cast<const TObject*>(&mp->i_key));
        Node* f = t->firstfree;
        if (othern == mp) {
            f->next = mp->next;
            mp->next = f;
            n = f;
        } else {
            Node* prev = othern;
            Node* cur = othern->next;
            while (cur != mp) {
                prev = cur;
                cur = cur->next;
            }
            prev->next = f;
            f->i_key = mp->i_key;
            f->i_val = mp->i_val;
            f->next = mp->next;
            mp->next = nullptr;
            mp->i_val.tt = LUA_TNIL;
            n = mp;
        }
    }
    n->i_key = *key;
    Node* ff = t->firstfree;
    if (ff->i_key.tt != LUA_TNIL) {
        do {
            if (ff == t->node) {
                // no free node left: the new key already counts (value is "true" for now)
                n->i_val.tt = LUA_TBOOLEAN;
                n->i_val.value.b = 0;
                int nasize = 0;
                int nhsize = 0;
                lua_e_detail::rehash_counts(t, &nasize, &nhsize);
                const int lsize = lua_e_detail::luaO_ceillog2(static_cast<std::uint32_t>(nhsize)) + 1;
                luaH_resize(L, t, nasize, lsize);
                TObject* slot = const_cast<TObject*>(luaH_get(t, key));
                slot->tt = LUA_TNIL;
                return slot;
            }
            --ff;
            t->firstfree = ff;
        } while (ff->i_key.tt != LUA_TNIL);
    }
    return &n->i_val;
}

// luaH_set: the value slot of key, creating the key first when it is absent (the caller
// stores the value). Nil and NaN keys are errors.
TObject* luaH_set(lua_State* L, Table* t, const TObject* key) {
    TObject* p = const_cast<TObject*>(luaH_get(t, key));
    t->flags = 0;
    if (p != nilobject()) return p;
    if (key->tt == LUA_TNIL) {
        lua_e_detail::luaG_runerror(L, "table index is nil");  // "table index is nil"
    } else if (key->tt == LUA_TNUMBER && std::isnan(key->value.n)) {
        lua_e_detail::luaG_runerror(L, "table index is NaN");  // "table index is NaN"
    }
    return newkey(L, t, key);
}

// luaH_setnum: the value slot of an integer key, creating it when absent.
TObject* luaH_setnum(lua_State* L, Table* t, int key) {
    TObject* p = const_cast<TObject*>(luaH_getnum(t, key));
    if (p == nilobject()) {
        TObject k;
        k.tt = LUA_TNUMBER;
        k.value.n = static_cast<lua_Number>(key);
        p = newkey(L, t, &k);
    }
    return p;
}

// luaH_resize (ltable.c): gives t a new array part of nasize slots and a hash part of
// 1 << lsize nodes, then reinserts the old contents (array slice that vanished first,
// then the old nodes from the last to the first).
void luaH_resize(lua_State* L, Table* t, int nasize, int lsize) {
    const int oldasize = t->sizearray;
    const int oldlsize = t->lsizenode;
    Node* oldnode = t->node;
    Node dummycopy{};
    if (oldlsize == 0) {
        // The old hash part is the shared dummy node: work on a copy and clear the dummy.
        dummycopy = *oldnode;
        G(L)->dummynode[0].i_key.tt = LUA_TNIL;
        G(L)->dummynode[0].i_val.tt = LUA_TNIL;
        oldnode = &dummycopy;
    }
    const int oldcount = 1 << (oldlsize & 0x1f);
    if (oldasize < nasize) {
        luaH_resizearray(L, t, nasize);
        setnodevector(L, t, lsize);
    } else {
        setnodevector(L, t, lsize);
        if (nasize < oldasize) {
            t->sizearray = nasize;
            for (int i = nasize; i < oldasize; ++i) {
                TObject* src = t->array + i;
                if (src->tt != LUA_TNIL) {
                    TObject* dst = const_cast<TObject*>(luaH_getnum(t, i + 1));
                    if (dst == nilobject()) {
                        TObject k;
                        k.tt = LUA_TNUMBER;
                        k.value.n = static_cast<lua_Number>(i + 1);
                        dst = newkey(L, t, &k);
                    }
                    dst->tt = src->tt;
                    dst->value = src->value;
                }
            }
            t->array = reinterpret_cast<TObject*>(luaM_realloc(L, t->array, static_cast<lu_mem>(oldasize) << 4,
                                                               static_cast<lu_mem>(nasize) << 4));
        }
    }
    for (int i = oldcount - 1; i >= 0; --i) {
        Node* old = &oldnode[i];
        if (old->i_val.tt == LUA_TNIL) continue;
        TObject* slot = const_cast<TObject*>(luaH_get(t, reinterpret_cast<const TObject*>(&old->i_key)));
        t->flags = 0;
        if (slot == nilobject()) {
            if (old->i_key.tt == LUA_TNIL) {
                lua_e_detail::luaG_runerror(L, "table index is nil");  // "table index is nil"
            } else if (old->i_key.tt == LUA_TNUMBER && std::isnan(old->i_key.value.n)) {
                lua_e_detail::luaG_runerror(L, "table index is NaN");  // "table index is NaN"
            }
            slot = newkey(L, t, reinterpret_cast<const TObject*>(&old->i_key));
        }
        slot->tt = old->i_val.tt;
        slot->value = old->i_val.value;
    }
    if (oldlsize != 0) {
        luaM_realloc(L, oldnode, static_cast<lu_mem>(oldcount) * 0x28, 0);
    }
}

// luaH_next: the entry after the key in kv[0]; the key and its value are written to
// kv[0] and kv[1]. Returns 0 when there are no more entries.
int luaH_next(lua_State* L, Table* t, TObject* kv) {
    const int asize = t->sizearray;
    unsigned int idx = 0xffffffffU;  // a nil key starts before the first slot
    if (kv[0].tt != LUA_TNIL) {
        bool arraykey = false;
        if (kv[0].tt == LUA_TNUMBER) {
            const int k = static_cast<int>(kv[0].value.n);
            if (static_cast<lua_Number>(k) == kv[0].value.n && k >= 1 &&
                ((static_cast<unsigned int>(k) - 1U) & 0xff000000U) == 0 && asize >= k) {
                idx = static_cast<unsigned int>(k) - 1U;
                arraykey = true;
            }
        }
        if (!arraykey) {
            const TObject* p = luaH_get(t, kv);
            if (p == nilobject()) lua_e_detail::luaG_runerror(L, "invalid key for `next'");  // "invalid key for `next'"
            const std::ptrdiff_t node_index =
                (reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(t->node) -
                 static_cast<std::ptrdiff_t>(offsetof(Node, i_val))) /
                static_cast<std::ptrdiff_t>(sizeof(Node));
            idx = static_cast<unsigned int>(node_index) + static_cast<unsigned int>(asize);
        }
    }
    int i = static_cast<int>(idx + 1U);
    if (i < asize) {
        for (int j = i; j < asize; ++j) {
            if (t->array[j].tt != LUA_TNIL) {
                kv[0].tt = LUA_TNUMBER;
                kv[0].value.n = static_cast<lua_Number>(j + 1);
                kv[1] = t->array[j];
                return 1;
            }
        }
        i = asize;
    }
    const int nsize = sizenode(t);
    for (int j = i - asize; j < nsize; ++j) {
        Node* n = &t->node[j];
        if (n->i_val.tt != LUA_TNIL) {
            kv[0] = n->i_key;
            kv[1] = n->i_val;
            return 1;
        }
    }
    return 0;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407bfd20, leaf::luaH_free);
REIMPL_REPLACE(0x1407bfd90, leaf::luaH_get);
REIMPL_REPLACE(0x1407bfed0, leaf::luaH_getnum);
REIMPL_REPLACE(0x1407bff60, leaf::luaH_getstr);
REIMPL_REPLACE(0x1407bffb0, leaf::mainposition);
REIMPL_REPLACE(0x1407c0090, leaf::luaH_new);
REIMPL_REPLACE(0x1407c0130, leaf::luaH_next);
REIMPL_REPLACE(0x1407c02e0, leaf::luaH_set);
REIMPL_REPLACE(0x1407c0360, leaf::luaH_setnum);
REIMPL_REPLACE(0x1407c04f0, leaf::newkey);
REIMPL_REPLACE(0x1407c0810, leaf::luaH_resize);
REIMPL_REPLACE(0x1407c0aa0, leaf::luaH_resizearray);
REIMPL_REPLACE(0x1407c0b20, leaf::setnodevector);
