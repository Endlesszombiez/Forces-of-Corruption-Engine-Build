#include "leaf_api_lua_j.hpp"
#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/lua/lua_u/leaf_api_lua_u.hpp"
#include "game/lua/lua_t/leaf_api_lua_t.hpp"
#include "game/lua/lua_s/leaf_api_lua_s.hpp"
#include "game/lua/lua_f/leaf_api_lua_f.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_bn/leaf_api_lua_bn.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"

// lbaselib.c (base library and coroutine library) of the Lua 5.0.2 build.
// Lua API and lauxlib functions are not recovered here; they are called at
// their original addresses (identified by the behaviour of their disassembly).
// Original names of the API are used in the comments below.

namespace {

using lua50::lua_CFunction;
using lua50::lua_State;

// lapi.c
int lua_gettop(lua_State* L) { return static_cast<int>(leaf::lua_gettop(L)); }
void lua_gettable(lua_State* L, int idx) { leaf::lua_gettable(L, idx); }
void lua_pushstring(lua_State* L, const char* s) { leaf::lua_pushstring(L, s); }
void lua_pushlstring(lua_State* L, const char* s, std::size_t len) { leaf::lua_pushlstring(L, s, len); }
void lua_pushvalue(lua_State* L, int idx) { leaf::lua_pushvalue(L, idx); }
void lua_pushnil(lua_State* L) { leaf::lua_pushnil(L); }
void lua_pushnumber(lua_State* L, double n) { leaf::lua_pushnumber(L, n); }
void lua_pushboolean(lua_State* L, int b) { leaf::lua_pushboolean(L, b); }
void lua_pushcclosure(lua_State* L, lua_CFunction f, int n) { leaf::lua_pushcclosure(L, f, n); }
void lua_settop(lua_State* L, int idx) { leaf::lua_settop(L, idx); }
void lua_insert(lua_State* L, int idx) { leaf::lua_insert(L, idx); }
void lua_concat(lua_State* L, int n) { leaf::lua_concat(L, n); }
void lua_call(lua_State* L, int nargs, int nresults) { leaf::lua_call(L, nargs, nresults); }
int lua_error(lua_State* L) { return static_cast<int>(leaf::lua_error(L)); }
const char* lua_tostring(lua_State* L, int idx) { return static_cast<const char*>(leaf::lua_tostring(L, idx)); }
double lua_tonumber(lua_State* L, int idx) { return static_cast<double>(leaf::lua_tonumber(L, idx)); }
int lua_isnumber(lua_State* L, int idx) { return static_cast<int>(leaf::lua_isnumber(L, idx)); }
int lua_isstring(lua_State* L, int idx) { return static_cast<int>(leaf::lua_isstring(L, idx)); }
int lua_toboolean(lua_State* L, int idx) { return static_cast<int>(leaf::lua_toboolean(L, idx)); }
const void* lua_topointer(lua_State* L, int idx) { return static_cast<const void*>(leaf::lua_topointer(L, idx)); }
void* lua_touserdata(lua_State* L, int idx) { return static_cast<void*>(leaf::lua_touserdata(L, idx)); }
lua_State* lua_tothread(lua_State* L, int idx) { return static_cast<lua_State*>(leaf::lua_tothread(L, idx)); }
int lua_type(lua_State* L, int idx) { return static_cast<int>(leaf::lua_type(L, idx)); }
const char* lua_typename(lua_State* L, int t) { return static_cast<const char*>(leaf::lua_typename(L, t)); }
int lua_getmetatable(lua_State* L, int idx) { return static_cast<int>(leaf::lua_getmetatable(L, idx)); }
void lua_setmetatable(lua_State* L, int idx) { leaf::lua_setmetatable(L, idx); }
void lua_rawget(lua_State* L, int idx) { leaf::lua_rawget(L, idx); }
void lua_rawset(lua_State* L, int idx) { leaf::lua_rawset(L, idx); }
int lua_rawequal(lua_State* L, int idx1, int idx2) { return static_cast<int>(leaf::lua_rawequal(L, idx1, idx2)); }
void lua_rawgeti(lua_State* L, int idx, int n) { leaf::lua_rawgeti(L, idx, n); }
int lua_next(lua_State* L, int idx) { return static_cast<int>(leaf::lua_next(L, idx)); }
std::uint32_t lua_getgccount(lua_State* L) { return static_cast<std::uint32_t>(leaf::lua_getgccount(L)); }
std::uint32_t lua_getgcthreshold(lua_State* L) { return static_cast<std::uint32_t>(leaf::lua_getgcthreshold(L)); }
void lua_setgcthreshold(lua_State* L, std::uint32_t limit) { leaf::lua_setgcthreshold(L, limit); }
int lua_checkstack(lua_State* L, int n) { return static_cast<int>(leaf::lua_checkstack(L, n)); }
lua_State* lua_newthread(lua_State* L) { return static_cast<lua_State*>(leaf::lua_newthread(L)); }
int lua_iscfunction(lua_State* L, int idx) { return static_cast<int>(leaf::lua_iscfunction(L, idx)); }
void lua_xmove(lua_State* from, lua_State* to, int n) { leaf::lua_xmove(from, to, n); }
int lua_resume(lua_State* L, int nargs) { return static_cast<int>(leaf::lua_resume(L, nargs)); }
int lua_yield(lua_State* L, int nresults) { return static_cast<int>(leaf::lua_yield(L, nresults)); }
// lua_getstack and lua_getinfo style: the debug record is opaque here (128 bytes).
std::uint32_t lua_getstack(lua_State* L, int level, void* ar) { return static_cast<std::uint32_t>(leaf::Lua_Get_Stack_CU(L, level, ar)); }

// lauxlib.c
void luaL_checkany(lua_State* L, int arg) { leaf::luaL_checkany(L, arg); }
void luaL_checktype(lua_State* L, int arg, int t) { leaf::luaL_checktype(L, arg, t); }
const char* luaL_checklstring(lua_State* L, int arg, std::size_t* len) {
    return static_cast<const char*>(leaf::luaL_checklstring(L, arg, len));
}
double luaL_optnumber(lua_State* L, int arg, double def) { return static_cast<double>(leaf::luaL_optnumber(L, arg, def)); }
const char* luaL_optlstring(lua_State* L, int arg, const char* def, std::size_t* len) {
    return static_cast<const char*>(leaf::luaL_optlstring(L, arg, def, len));
}
int luaL_getmetafield(lua_State* L, int obj, const char* event) {
    return static_cast<int>(leaf::luaL_getmetafield(L, obj, event));
}
int luaL_callmeta(lua_State* L, int obj, const char* event) { return static_cast<int>(leaf::luaL_callmeta(L, obj, event)); }
int luaL_argerror(lua_State* L, int arg, const char* msg) { return static_cast<int>(leaf::luaL_argerror(L, arg, msg)); }
void luaL_where(lua_State* L, int level) { leaf::luaL_where(L, level); }
int luaL_getn(lua_State* L, int idx) { return static_cast<int>(leaf::luaL_getn(L, idx)); }
void luaL_checkstack(lua_State* L, int n, const char* msg) { leaf::luaL_checkstack(L, n, msg); }
// luaL_error is variadic; every use here passes pointers only.
int luaL_error(lua_State* L, const char* fmt, const char* arg) {
    return static_cast<int>(leaf::luaL_error(L, fmt, arg));
}
int luaL_error(lua_State* L, const char* fmt) { return static_cast<int>(leaf::luaL_error(L, fmt)); }

// C runtime (the game's copies).
void* stdio_stdout() { return reimpl::call<void*>(0x140784a34, 1); }
int c_fputs(const char* s, void* file) { return reimpl::call<int>(0x1407dde98, s, file); }
int c_sprintf(char* buf, const char* fmt, const void* p) { return static_cast<int>(leaf::Format_Narrow_Unbounded_Flagged_IY(buf, fmt, p)); }
unsigned long c_strtoul(const char* s, char** end, int base) {
    return reimpl::call<unsigned long>(0x1407857f8, s, end, base);
}
int c_isspace(int c) { return reimpl::call<int>(0x140781130, c); }

// Source-owned text is formatted or interned by content, without address keys.

// Type tags (lua.h).
constexpr int kTypeNil = lua50::LUA_TNIL;
constexpr int kTypeBoolean = lua50::LUA_TBOOLEAN;
constexpr int kTypeUserdata = lua50::LUA_TUSERDATA;
constexpr int kTypeNumber = lua50::LUA_TNUMBER;
constexpr int kTypeString = lua50::LUA_TSTRING;
constexpr int kTypeTable = lua50::LUA_TTABLE;
constexpr int kTypeFunction = lua50::LUA_TFUNCTION;
constexpr int kTypeThread = lua50::LUA_TTHREAD;
constexpr int kTypeLightUserdata = lua50::LUA_TLIGHTUSERDATA;

// Upvalue index 1 of the running C closure (lua.h: LUA_GLOBALSINDEX - 1).
constexpr int kUpvalueIndex1 = lua50::LUA_GLOBALSINDEX - 1;

}  // namespace

namespace leaf {

// print(...): calls the global tostring on each argument and writes the
// results to stdout separated by tabs.
int luaB_print(lua_State* L) {
    const int n = lua_gettop(L);
    lua_pushstring(L, "tostring");  // "tostring"
    lua_gettable(L, lua50::LUA_GLOBALSINDEX);
    for (int i = 1; i <= n; i++) {
        lua_pushvalue(L, -1);  // function to be called
        lua_pushvalue(L, i);  // value to print
        lua_call(L, 1, 1);
        const char* s = lua_tostring(L, -1);  // result
        if (s == nullptr) return luaL_error(L, "`tostring' must return a string to `print'");
        if (i > 1) c_fputs("\t", stdio_stdout());
        c_fputs(s, stdio_stdout());
        lua_settop(L, -2);  // pop result
    }
    c_fputs("\n", stdio_stdout());
    return 0;
}
REIMPL_REPLACE(0x1407cef30, luaB_print);

// tonumber(e [, base]). Base 10 uses the value's own conversion; any other
// base parses the string with strtoul and needs the whole string consumed.
int luaB_tonumber(lua_State* L) {
    const int base = static_cast<int>(luaL_optnumber(L, 2, 10.0));
    if (base == 10) {
        luaL_checkany(L, 1);
        if (lua_isnumber(L, 1)) {
            lua_pushnumber(L, lua_tonumber(L, 1));
            return 1;
        }
    } else {
        const char* s = luaL_checklstring(L, 1, nullptr);
        // base - 2 as unsigned must be at most 34 (bases 2..36).
        if (static_cast<unsigned>(base - 2) > 34U) luaL_argerror(L, 2, "base out of range");  // "base out of range"
        char* end = nullptr;
        const unsigned long value = c_strtoul(s, &end, base);
        if (s != end) {
            while (c_isspace(static_cast<unsigned char>(*end)) != 0) end++;
            if (*end == '\0') {
                lua_pushnumber(L, static_cast<double>(value));
                return 1;
            }
        }
    }
    lua_pushnil(L);
    return 1;
}
REIMPL_REPLACE(0x1407cf050, luaB_tonumber);

// error(message [, level]). Adds position information when the message is
// a string and level is not zero (the binary tests for nonzero, not > 0).
int luaB_error(lua_State* L) {
    const double level = luaL_optnumber(L, 2, 1.0);
    luaL_checkany(L, 1);
    if (lua_isstring(L, 1) != 0 && static_cast<int>(level) != 0) {
        luaL_where(L, static_cast<int>(level));
        lua_pushvalue(L, 1);
        lua_concat(L, 2);
    } else {
        lua_pushvalue(L, 1);
    }
    return lua_error(L);
}
REIMPL_REPLACE(0x1407cf180, luaB_error);

// getmetatable(object): nil without a metatable, else the __metatable field
// if present, else the metatable.
int luaB_getmetatable(lua_State* L) {
    luaL_checkany(L, 1);
    if (lua_getmetatable(L, 1) == 0) {
        lua_pushnil(L);
        return 1;
    }
    luaL_getmetafield(L, 1, "__metatable");  // "__metatable"
    return 1;
}
REIMPL_REPLACE(0x1407cf220, luaB_getmetatable);

// setmetatable(table, metatable): refuses a protected table and checks that
// the metatable is nil or a table. Returns the table.
int luaB_setmetatable(lua_State* L) {
    const int t = lua_type(L, 2);
    luaL_checktype(L, 1, kTypeTable);
    if (t != kTypeNil && t != kTypeTable) luaL_argerror(L, 2, "nil or table expected");  // "nil or table expected"
    if (luaL_getmetafield(L, 1, "__metatable") != 0) {  // "__metatable"
        luaL_error(L, "cannot change a protected metatable");  // "cannot change a protected metatable"
    }
    lua_settop(L, 2);
    lua_setmetatable(L, 1);
    return 1;
}
REIMPL_REPLACE(0x1407cf280, luaB_setmetatable);

int luaB_rawequal(lua_State* L) {
    luaL_checkany(L, 1);
    luaL_checkany(L, 2);
    lua_pushboolean(L, lua_rawequal(L, 1, 2));
    return 1;
}
REIMPL_REPLACE(0x1407cf480, luaB_rawequal);

int luaB_rawget(lua_State* L) {
    luaL_checktype(L, 1, kTypeTable);
    luaL_checkany(L, 2);
    lua_rawget(L, 1);
    return 1;
}
REIMPL_REPLACE(0x1407cf4d0, luaB_rawget);

int luaB_rawset(lua_State* L) {
    luaL_checktype(L, 1, kTypeTable);
    luaL_checkany(L, 2);
    luaL_checkany(L, 3);
    lua_rawset(L, 1);
    return 1;
}
REIMPL_REPLACE(0x1407cf510, luaB_rawset);

// gcinfo(): the allocation count and the collector threshold, in kilobytes.
int luaB_gcinfo(lua_State* L) {
    lua_pushnumber(L, static_cast<double>(lua_getgccount(L)));
    lua_pushnumber(L, static_cast<double>(lua_getgcthreshold(L)));
    return 2;
}
REIMPL_REPLACE(0x1407cf560, luaB_gcinfo);

// collectgarbage([limit]): sets the collector threshold (no full collection).
int luaB_collectgarbage(lua_State* L) {
    const double limit = luaL_optnumber(L, 1, 0.0);
    lua_setgcthreshold(L, static_cast<std::uint32_t>(static_cast<int>(limit)));
    return 0;
}
REIMPL_REPLACE(0x1407cf5b0, luaB_collectgarbage);

int luaB_type(lua_State* L) {
    luaL_checkany(L, 1);
    lua_pushstring(L, lua_typename(L, lua_type(L, 1)));
    return 1;
}
REIMPL_REPLACE(0x1407cf5e0, luaB_type);

// next(table [, index])
int luaB_next(lua_State* L) {
    luaL_checktype(L, 1, kTypeTable);
    lua_settop(L, 2);  // create a 2nd argument if there isn't one
    if (lua_next(L, 1) != 0) return 2;
    lua_pushnil(L);
    return 1;
}
REIMPL_REPLACE(0x1407cf620, luaB_next);

// pairs(table): returns the global next, the table and nil.
int luaB_pairs(lua_State* L) {
    luaL_checktype(L, 1, kTypeTable);
    lua_pushlstring(L, "next", 4);  // "next"
    lua_rawget(L, lua50::LUA_GLOBALSINDEX);
    lua_pushvalue(L, 1);
    lua_pushnil(L);
    return 3;
}
REIMPL_REPLACE(0x1407cf680, luaB_pairs);

// assert(v [, message]): raises the message when v is false; otherwise
// returns v (the stack is cut to its first argument).
int luaB_assert(lua_State* L) {
    luaL_checkany(L, 1);
    if (lua_toboolean(L, 1) == 0) {
        const char* msg = luaL_optlstring(L, 2, "assertion failed!", nullptr);  // "assertion failed!"
        return luaL_error(L, "%s", msg);  // "%s"
    }
    lua_settop(L, 1);
    return 1;
}
REIMPL_REPLACE(0x1407cf920, luaB_assert);

// unpack(table): pushes t[1] .. t[n] with n = #t.
int luaB_unpack(lua_State* L) {
    luaL_checktype(L, 1, kTypeTable);
    const int n = luaL_getn(L, 1);
    luaL_checkstack(L, n, "table too big to unpack");  // "table too big to unpack"
    for (int i = 1; i <= n; i++) lua_rawgeti(L, 1, i);
    return n;
}
REIMPL_REPLACE(0x1407cf990, luaB_unpack);

// tostring(v): uses the __tostring metafield when present, else the basic
// text of the value. Tables, functions, userdata and threads print their
// address with the C library's %p.
int luaB_tostring(lua_State* L) {
    luaL_checkany(L, 1);
    if (luaL_callmeta(L, 1, "__tostring") != 0) return 1;  // "__tostring"
    const char* s = nullptr;
    char buf[128] = {};
    switch (lua_type(L, 1)) {
        case kTypeNil:
            lua_pushlstring(L, "nil", 3);  // "nil"
            return 1;
        case kTypeBoolean:
            s = lua_toboolean(L, 1) != 0 ? "true" : "false";  // "true" / "false"
            break;
        case kTypeLightUserdata:
        case kTypeUserdata:
            c_sprintf(buf, "userdata: %p", lua_touserdata(L, 1));  // "userdata: %p"
            s = buf;
            break;
        case kTypeNumber:
            s = lua_tostring(L, 1);
            break;
        case kTypeString:
            lua_pushvalue(L, 1);
            return 1;
        case kTypeTable:
            c_sprintf(buf, "table: %p", lua_topointer(L, 1));  // "table: %p"
            s = buf;
            break;
        case kTypeFunction:
            c_sprintf(buf, "function: %p", lua_topointer(L, 1));  // "function: %p"
            s = buf;
            break;
        case kTypeThread:
            c_sprintf(buf, "thread: %p", lua_tothread(L, 1));  // "thread: %p"
            s = buf;
            break;
        default:
            // Not reachable: luaL_checkany rejects "no value", and no other tag is a Lua value.
            break;
    }
    lua_pushstring(L, s != nullptr ? s : buf);
    return 1;
}
REIMPL_REPLACE(0x1407cfae0, luaB_tostring);

// Resumes co with narg values moved from L. Returns the number of results
// (moved onto L), or -1 with the error message moved onto L.
int auxresume(lua_State* L, lua_State* co, int narg) {
    if (lua_checkstack(co, narg) == 0) luaL_error(L, "too many arguments to resume");  // "too many arguments to resume"
    lua_xmove(L, co, narg);
    const int status = lua_resume(co, narg);
    if (status == 0) {
        const int nres = lua_gettop(co);
        if (lua_checkstack(L, nres) == 0) luaL_error(L, "too many results to resume");  // "too many results to resume"
        lua_xmove(co, L, nres);  // move yielded values
        return nres;
    }
    lua_xmove(co, L, 1);  // move error message
    return -1;  // error flag
}
REIMPL_REPLACE(0x1407d0220, auxresume);

// coroutine.resume(co, ...)
int luaB_coresume(lua_State* L) {
    lua_State* co = lua_tothread(L, 1);
    if (co == nullptr) luaL_argerror(L, 1, "coroutine expected");  // "coroutine expected"
    const int r = auxresume(L, co, lua_gettop(L) - 1);
    if (r < 0) {
        lua_pushboolean(L, 0);
        lua_insert(L, -2);
        return 2;
    }
    lua_pushboolean(L, 1);
    lua_insert(L, -(r + 1));
    return r + 1;
}
REIMPL_REPLACE(0x1407cffb0, luaB_coresume);

// coroutine.create(f)
int luaB_cocreate(lua_State* L) {
    lua_State* NL = lua_newthread(L);
    if (!(lua_type(L, 1) == kTypeFunction && lua_iscfunction(L, 1) == 0)) {
        luaL_argerror(L, 1, "Lua function expected");  // "Lua function expected"
    }
    lua_pushvalue(L, 1);
    lua_xmove(L, NL, 1);
    return 1;
}
REIMPL_REPLACE(0x1407d0050, luaB_cocreate);

// coroutine.wrap(f): a C closure that resumes the new coroutine (upvalue 1).
int luaB_cowrap(lua_State* L) {
    lua_State* NL = lua_newthread(L);
    if (!(lua_type(L, 1) == kTypeFunction && lua_iscfunction(L, 1) == 0)) {
        luaL_argerror(L, 1, "Lua function expected");  // "Lua function expected"
    }
    lua_pushvalue(L, 1);
    lua_xmove(L, NL, 1);
    lua_pushcclosure(L, &auxwrap, 1);
    return 1;
}
REIMPL_REPLACE(0x1407d00d0, luaB_cowrap);

// The C closure made by coroutine.wrap.
int auxwrap(lua_State* L) {
    lua_State* co = lua_tothread(L, kUpvalueIndex1);
    const int r = auxresume(L, co, lua_gettop(L));
    if (r < 0) {
        if (lua_isstring(L, -1) != 0) {
            luaL_where(L, 1);
            lua_insert(L, -2);
            lua_concat(L, 2);
        }
        lua_error(L);
    }
    return r;
}
REIMPL_REPLACE(0x1407d0430, auxwrap);

// coroutine.yield(...)
int luaB_yield(lua_State* L) { return lua_yield(L, lua_gettop(L)); }
REIMPL_REPLACE(0x1407d0160, luaB_yield);

// coroutine.status(co): "running", "dead" or "suspended".
int luaB_costatus(lua_State* L) {
    lua_State* co = lua_tothread(L, 1);
    if (co == nullptr) luaL_argerror(L, 1, "coroutine expected");  // "coroutine expected"
    const char* status;
    int len;
    if (L == co) {
        status = "running";  // "running"
        len = 7;
    } else {
        alignas(8) std::uint8_t ar[128];  // lua_Debug (not needed beyond the call)
        if (lua_getstack(co, 0, ar) == 0 && lua_gettop(co) == 0) {
            status = "dead";  // "dead"
            len = 4;
        } else {
            status = "suspended";  // "suspended"
            len = 9;
        }
    }
    lua_pushlstring(L, status, static_cast<std::size_t>(len));
    return 1;
}
REIMPL_REPLACE(0x1407d0180, luaB_costatus);

}  // namespace leaf
