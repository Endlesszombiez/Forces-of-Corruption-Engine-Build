#include "leaf_api_lua_r.hpp"
#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"

// ltablib.c of Lua 5.0.2 as linked into StarWarsG.exe. Lua API and lauxlib
// calls go to the recovered leaf:: entry points. luaL_getn (0x1407ce440) and
// luaL_setn (0x1407ceb90) are not recovered; they are forwarded to their
// original code. The sort routines follow the disassembly, which keeps the
// stack discipline of 5.0.2's auxsort.

namespace leaf {

namespace tablib_detail {

// lua_pop(L, n) is lua_settop(L, -(n)-1).
inline void aux_pop(lua50::lua_State* L, int n) { leaf::lua_settop(L, -n - 1); }

// luaL_getn (lauxlib, 0x1407ce440): the table's border.
inline int aux_getn(lua50::lua_State* L, int idx) { return static_cast<int>(leaf::luaL_getn(L, idx)); }

// luaL_setn (lauxlib, 0x1407ceb90): sets the table's "n" field.
inline void aux_setn(lua50::lua_State* L, int idx, int n) { leaf::luaL_setn(L, idx, n); }

// set2 in ltablib.c: rawseti into i, then into j (the top value goes to i).
inline void set2(lua50::lua_State* L, int i, int j) {
    leaf::lua_rawseti(L, 1, i);
    leaf::lua_rawseti(L, 1, j);
}

inline const char* empty_string() { return ""; }

}  // namespace tablib_detail

using tablib_detail::aux_getn;
using tablib_detail::aux_pop;
using tablib_detail::aux_setn;
using tablib_detail::set2;

// foreachi (0x1407d0730): calls f(i, t[i]) for i = 1..#t until it returns non-nil.
int foreachi(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    const int n = aux_getn(L, 1);
    leaf::luaL_checktype(L, 2, lua50::LUA_TFUNCTION);
    for (int i = 1; i <= n; ++i) {
        leaf::lua_pushvalue(L, 2);   // function
        leaf::lua_pushnumber(L, i);  // 1st argument
        leaf::lua_rawgeti(L, 1, i);  // 2nd argument
        leaf::lua_call(L, 2, 1);
        if (leaf::lua_type(L, -1) != lua50::LUA_TNIL) return 1;
        aux_pop(L, 1);  // remove nil result
    }
    return 0;
}
REIMPL_REPLACE(0x1407d0730, foreachi);

// foreach (0x1407d0810): calls f(k, v) for every pair until it returns non-nil.
int foreach(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    leaf::luaL_checktype(L, 2, lua50::LUA_TFUNCTION);
    leaf::lua_pushnil(L);  // first key
    while (leaf::lua_next(L, 1)) {
        leaf::lua_pushvalue(L, 2);   // function
        leaf::lua_pushvalue(L, -3);  // key
        leaf::lua_pushvalue(L, -3);  // value
        leaf::lua_call(L, 2, 1);
        if (leaf::lua_type(L, -1) != lua50::LUA_TNIL) return 1;
        aux_pop(L, 2);  // remove value and result
    }
    return 0;
}
REIMPL_REPLACE(0x1407d0810, foreach);

// getn (0x1407d08d0): table.getn(t).
int getn(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    leaf::lua_pushnumber(L, aux_getn(L, 1));
    return 1;
}
REIMPL_REPLACE(0x1407d08d0, getn);

// setn (0x1407d0910): table.setn(t, n); the binary converts the double with (int).
int setn(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    const double n = leaf::luaL_checknumber(L, 2);
    aux_setn(L, 1, static_cast<int>(n));
    return 0;
}
REIMPL_REPLACE(0x1407d0910, setn);

// tinsert (0x1407d0950): table.insert(t, [pos,] v). The binary calls luaL_setn
// before it shifts the elements up.
int tinsert(lua50::lua_State* L) {
    const int top = leaf::lua_gettop(L);
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    int e = aux_getn(L, 1) + 1;  // first empty element
    int pos;
    int value_index;
    if (top == 2) {  // called with only 2 arguments
        pos = e;
        value_index = 2;
    } else {
        pos = static_cast<int>(leaf::luaL_checknumber(L, 2));  // 2nd argument is the position
        value_index = 3;
        if (pos > e) e = pos;  // grow the array if necessary
    }
    aux_setn(L, 1, e);
    for (int i = e; pos <= i - 1; --i) {  // move up elements
        leaf::lua_rawgeti(L, 1, i - 1);
        leaf::lua_rawseti(L, 1, i);  // t[i] = t[i-1]
    }
    leaf::lua_pushvalue(L, value_index);
    leaf::lua_rawseti(L, 1, pos);  // t[pos] = v
    return 0;
}
REIMPL_REPLACE(0x1407d0950, tinsert);

// tremove (0x1407d0a30): table.remove(t [, pos]). Only e <= 0 is rejected; the
// binary does not range-check pos.
int tremove(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    const int e = aux_getn(L, 1);
    int pos = static_cast<int>(leaf::luaL_optnumber(L, 2, static_cast<double>(e)));
    if (e <= 0) return 0;  // nothing to remove
    aux_setn(L, 1, e - 1);
    leaf::lua_rawgeti(L, 1, pos);  // result = t[pos]
    for (; pos < e; ++pos) {
        leaf::lua_rawgeti(L, 1, pos + 1);
        leaf::lua_rawseti(L, 1, pos);  // t[pos] = t[pos+1]
    }
    leaf::lua_pushnil(L);
    leaf::lua_rawseti(L, 1, e);  // t[e] = nil
    return 1;
}
REIMPL_REPLACE(0x1407d0a30, tremove);

// tconcat (0x1407d0b20): table.concat(t [, sep [, i [, j]]]).
int tconcat(lua50::lua_State* L) {
    std::size_t lsep = 0;
    const char* sep = leaf::luaL_optlstring(L, 2, tablib_detail::empty_string(), &lsep);
    int i = static_cast<int>(leaf::luaL_optnumber(L, 3, 1.0));
    int last = static_cast<int>(leaf::luaL_optnumber(L, 4, 0.0));
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    if (last == 0) last = aux_getn(L, 1);
    alignas(16) std::uint8_t b[0x220];  // luaL_Buffer (LUAL_BUFFERSIZE 0x200)
    leaf::luaL_buffinit(L, b);
    for (; i <= last; ++i) {
        leaf::lua_rawgeti(L, 1, i);
        if (leaf::lua_isstring(L, -1) == 0) {
            leaf::luaL_argerror(L, 1, "table contains non-strings");  // "table contains non-strings"
        }
        leaf::luaL_addvalue(b);
        if (i != last) leaf::luaL_addlstring(b, sep, lsep);
    }
    leaf::luaL_pushresult(b);
    return 1;
}
REIMPL_REPLACE(0x1407d0b20, tconcat);

// sort_comp (0x1407d1140): a < b for stack indices a and b, or the result of
// f(a, b) when a comparison function is given at index 2.
int sort_comp(lua50::lua_State* L, int a, int b) {
    if (leaf::lua_type(L, 2) == lua50::LUA_TNIL) {
        // No comparison function: lua_lessthan (0x1407b9060).
        return leaf::lua_lessthan(L, a, b);
    }
    leaf::lua_pushvalue(L, 2);
    leaf::lua_pushvalue(L, a - 1);  // -1 to compensate the function
    leaf::lua_pushvalue(L, b - 2);  // -2 to compensate the function and a
    leaf::lua_call(L, 2, 1);
    const int res = leaf::lua_toboolean(L, -1);
    aux_pop(L, 1);
    return res;
}
REIMPL_REPLACE(0x1407d1140, sort_comp);

// auxsort (0x1407d0ce0): quicksort of t[l..u] with the pivot kept on the stack.
// The binary recurses on the smaller half and loops on the larger one.
void auxsort(lua50::lua_State* L, int l, int u) {
    while (l < u) {
        int i;
        int j;
        // sort elements a[l], a[(l+u)/2] and a[u]
        leaf::lua_rawgeti(L, 1, l);
        leaf::lua_rawgeti(L, 1, u);
        if (sort_comp(L, -1, -2)) {  // a[u] < a[l]?
            set2(L, l, u);
        } else {
            aux_pop(L, 2);
        }
        if (u - l == 1) break;  // only 2 elements
        i = (l + u) / 2;
        leaf::lua_rawgeti(L, 1, i);
        leaf::lua_rawgeti(L, 1, l);
        if (sort_comp(L, -2, -1)) {  // a[i] < a[l]?
            set2(L, i, l);
        } else {
            aux_pop(L, 1);  // remove a[l]
            leaf::lua_rawgeti(L, 1, u);
            if (sort_comp(L, -1, -2)) {  // a[u] < a[i]?
                set2(L, i, u);
            } else {
                aux_pop(L, 2);
            }
        }
        if (u - l == 2) break;       // only 3 elements
        leaf::lua_rawgeti(L, 1, i);  // pivot P
        leaf::lua_pushvalue(L, -1);
        leaf::lua_rawgeti(L, 1, u - 1);
        set2(L, i, u - 1);
        // a[l] <= P == a[u-1] <= a[u]: only sort from l+1 to u-2
        i = l;
        j = u - 1;
        for (;;) {  // invariant: a[l..i] <= P <= a[j..u]
            // repeat ++i while a[i] < P
            for (;;) {
                ++i;
                leaf::lua_rawgeti(L, 1, i);
                if (!sort_comp(L, -1, -2)) break;
                if (i > u) leaf::luaL_error(L, "invalid order function for sorting");  // invalid order function for sorting
                aux_pop(L, 1);  // remove a[i]
            }
            // repeat --j while P < a[j]
            for (;;) {
                --j;
                leaf::lua_rawgeti(L, 1, j);
                if (!sort_comp(L, -3, -1)) break;
                if (j < l) leaf::luaL_error(L, "invalid order function for sorting");  // invalid order function for sorting
                aux_pop(L, 1);  // remove a[j]
            }
            if (j < i) {
                aux_pop(L, 3);  // pop pivot, a[i], a[j]
                break;
            }
            set2(L, i, j);
        }
        // swap pivot (a[u-1]) with a[i]
        leaf::lua_rawgeti(L, 1, u - 1);
        leaf::lua_rawgeti(L, 1, i);
        set2(L, u - 1, i);
        // recurse into the smaller part, loop over the larger one
        if (i - l < u - i) {
            auxsort(L, l, i - 1);
            l = i + 1;
        } else {
            auxsort(L, i + 1, u);
            u = i - 1;
        }
    }
}
REIMPL_REPLACE(0x1407d0ce0, auxsort);

// sort (0x1407d0c50): table.sort(t [, comp]).
int sort(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 1, lua50::LUA_TTABLE);
    const int n = aux_getn(L, 1);
    leaf::luaL_checkstack(L, 40, tablib_detail::empty_string());  // assume the array is smaller than 2^40
    if (leaf::lua_type(L, 2) > 0) {  // is there a 2nd argument that is not nil?
        leaf::luaL_checktype(L, 2, lua50::LUA_TFUNCTION);
    }
    leaf::lua_settop(L, 2);  // make sure there are two arguments
    auxsort(L, 1, n);
    return 0;
}
REIMPL_REPLACE(0x1407d0c50, sort);

}  // namespace leaf
