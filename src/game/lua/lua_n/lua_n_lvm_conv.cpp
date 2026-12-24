// lvm.c of Lua 5.0.2: number and string conversion (luaV_tonumber,
// luaV_tostring) and concatenation (luaV_concat).

#include "leaf_api_lua_n.hpp"
#include "lua_n_common.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"

using namespace lua_n;

namespace leaf {

// lvm.c luaV_tonumber: a number is returned as it is; a string that converts
// (luaO_str2d) is stored as a number in n and n is returned; otherwise NULL.
const TObject* luaV_tonumber(const TObject* obj, TObject* n) {
    if (obj->tt == LUA_TNUMBER) return obj;
    if (obj->tt == LUA_TSTRING) {
        lua_Number d = 0;
        if (luaO_str2d(svalue(obj), &d) != 0) {
            setnvalue(n, d);
            return n;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1407c8360, luaV_tonumber);

// lvm.c luaV_tostring: a number is converted in place to a string ("%.14g",
// lua_number2str). Returns 1 when it converted, 0 for other values.
int luaV_tostring(lua_State* L, StkId obj) {
    if (obj->tt != LUA_TNUMBER) return 0;
    char buff[32];
    leaf::Format_Narrow_Unbounded_Flagged_IY(buff, "%.14g", nvalue(obj));
    // Commit the tag only after allocation: failure must leave a valid number.
    TString* ts = luaS_newlstr(L, buff, std::strlen(buff));
    obj->value.gc = reinterpret_cast<GCObject*>(ts);
    obj->tt = LUA_TSTRING;
    return 1;
}
REIMPL_REPLACE(0x1407c83c0, luaV_tostring);

// lvm.c luaV_concat (Lua 5.0.2): concatenates the `total` values at
// L->base + last down to the value at the base of the concatenation. Each pass
// joins as many strings (with numbers converted) as it can from the top, and
// a pair that is not strings goes to the __concat tag method. Stops when one
// value is left.
void luaV_concat(lua_State* L, int total, int last) {
    do {
        StkId top = L->base + last + 1;
        int n = 2;  // number of values handled in this pass (at least 2)
        bool use_tm = false;
        if (top[-2].tt != LUA_TSTRING) {
            if (top[-2].tt == LUA_TNUMBER) {
                luaV_tostring(L, top - 2);
            } else {
                use_tm = true;
            }
        }
        if (!use_tm && top[-1].tt != LUA_TSTRING) {
            if (top[-1].tt == LUA_TNUMBER) {
                luaV_tostring(L, top - 1);
            } else {
                use_tm = true;
            }
        }
        if (use_tm) {
            // Not strings: the __concat tag method of the first operand, or of the second.
            const TObject* tm = luaT_gettmbyobj(L, top - 2, TM_CONCAT);
            if (tm->tt == LUA_TNIL) tm = luaT_gettmbyobj(L, top - 1, TM_CONCAT);
            if (tm->tt == LUA_TFUNCTION) {
                // The stack may move during the call: the result slot is kept as an offset.
                const std::ptrdiff_t top_offset = reinterpret_cast<char*>(top) - reinterpret_cast<char*>(L->stack);
                callTM(L, tm, top - 2, top - 1);
                StkId dst = reinterpret_cast<StkId>(reinterpret_cast<char*>(L->stack) + top_offset) - 2;
                setobj(dst, L->top);
            } else {
                luaG_concaterror(L, top - 2, top - 1);
            }
        } else if (tsvalue(top - 1)->len == 0) {
            // The second operand is empty: the first (already a string) is the result.
        } else {
            // At least two non-empty string values; collect as many as possible.
            std::uint32_t tl = static_cast<std::uint32_t>(tsvalue(top - 2)->len) +
                               static_cast<std::uint32_t>(tsvalue(top - 1)->len);
            while (n < total) {
                TObject* elem = top - n - 1;
                if (elem->tt != LUA_TSTRING) {
                    if (elem->tt != LUA_TNUMBER) break;
                    luaV_tostring(L, elem);
                }
                tl += static_cast<std::uint32_t>(tsvalue(elem)->len);
                ++n;
            }
            char* buffer = luaZ_openspace(L, &G(L)->buff, tl);
            std::uint32_t copied = 0;
            for (int k = 0; k < n; ++k) {  // from top - n up to top - 1
                const TString* s = tsvalue(top - n + k);
                const std::size_t len = s->len;
                std::memcpy(buffer + copied, reinterpret_cast<const char*>(s + 1), len);
                copied += static_cast<std::uint32_t>(len);
            }
            StkId res = top - n;
            res->tt = LUA_TSTRING;
            res->value.gc = reinterpret_cast<GCObject*>(luaS_newlstr(L, buffer, copied));
        }
        total -= n - 1;  // n values became one
        last -= n - 1;
    } while (total > 1);
}
REIMPL_REPLACE(0x1407c63c0, luaV_concat);

}  // namespace leaf
