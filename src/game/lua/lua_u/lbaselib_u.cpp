#include "leaf_api_lua_u.hpp"
#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/lua_s/leaf_api_lua_s.hpp"
#include "game/leaf/leaf_api.hpp"

// Native base-library callbacks and LUA_PATH lookup. Require is recovered in
// lua_bm and uses these native Lua APIs and the native CRT environment.

namespace {

using lua50::lua_CFunction;
using lua50::lua_State;

// String constants of the image, read through reimpl::at as the original does.
const char* text(std::uintptr_t va) { return reimpl::at<const char>(va); }

// Type tags (lua.h) and pseudo-indices.
constexpr int kTypeNone = lua50::LUA_TNONE;
constexpr int kTypeNil = lua50::LUA_TNIL;
constexpr int kTypeBoolean = lua50::LUA_TBOOLEAN;
constexpr int kTypeTable = lua50::LUA_TTABLE;
constexpr int kTypeFunction = lua50::LUA_TFUNCTION;
constexpr int kRegistryIndex = lua50::LUA_REGISTRYINDEX;
constexpr int kGlobalsIndex = lua50::LUA_GLOBALSINDEX;

}  // namespace

namespace leaf {

// getfunc(L): the function argument of getfenv/setfenv. A function is pushed
// as it is; otherwise the argument (default 1.0) is a stack level, and the
// function running at that level is pushed through lua_getinfo "f". The
// level is tested for a nil function ("no function environment ...").
void getfunc(lua50::lua_State* L) {
    if (leaf::lua_type(L, 1) == kTypeFunction) {
        leaf::lua_pushvalue(L, 1);
        return;
    }
    const int level = static_cast<int>(leaf::luaL_optnumber(L, 1, 1.0));
    if (level < 0) leaf::luaL_argerror(L, 1, text(0x1408fdf50));  // "level must be non-negative"
    alignas(8) std::uint8_t ar[128];  // lua_Debug, opaque here
    if (leaf::Lua_Get_Stack_CU(L, level, ar) == 0) leaf::luaL_argerror(L, 1, text(0x1408fdf70));  // "invalid level"
    leaf::lua_getinfo(L, text(0x1408fdf80), ar);  // "f"
    if (leaf::lua_type(L, -1) == kTypeNil) {
        leaf::luaL_error(L, text(0x1408fdf88), level);  // "no function environment for tail call at level %d"
    }
}
REIMPL_REPLACE(0x1407d02e0, getfunc);

// getfenv([f]): the environment of the function. A string field "__fenv" in
// that environment (Petroglyph) takes precedence over the environment itself.
int luaB_getfenv(lua50::lua_State* L) {
    getfunc(L);
    leaf::lua_getfenv(L, -1);
    leaf::lua_pushlstring(L, text(0x1408fdfbc), 6);  // "__fenv"
    leaf::lua_rawget(L, -2);
    if (leaf::lua_type(L, -1) == kTypeNil) leaf::lua_settop(L, -2);
    return 1;
}
REIMPL_REPLACE(0x1407cf320, luaB_getfenv);

// setfenv(f, table): sets the environment of the function. A protected
// environment (a non-nil "__fenv" field) cannot be changed. The number 0 as
// the first argument replaces the globals of the running state instead.
int luaB_setfenv(lua50::lua_State* L) {
    leaf::luaL_checktype(L, 2, kTypeTable);
    getfunc(L);
    leaf::lua_getfenv(L, -1);
    leaf::lua_pushlstring(L, text(0x1408fdfbc), 6);  // "__fenv"
    leaf::lua_rawget(L, -2);
    if (leaf::lua_type(L, -1) != kTypeNil) {
        leaf::luaL_error(L, text(0x1408fdfc8));  // "`setfenv' cannot change a protected environment"
    } else {
        leaf::lua_settop(L, -3);
    }
    leaf::lua_pushvalue(L, 2);
    if (leaf::lua_isnumber(L, 1) != 0 && leaf::lua_tonumber(L, 1) == 0.0) {
        leaf::lua_replace(L, kGlobalsIndex);
        return 0;
    }
    if (leaf::lua_setfenv(L, -2) == 0) {
        leaf::luaL_error(L, text(0x1408fdff8));  // "`setfenv' cannot change environment of given function"
    }
    return 0;
}
REIMPL_REPLACE(0x1407cf390, luaB_setfenv);

// ipairs(t): the first call (no index argument, index 0) returns the iterator,
// which is the global "ipairs" itself, the table and 0. The iterator call
// (t, i) pushes t[i + 1] and returns 2 when it is not nil, 0 otherwise.
int luaB_ipairs(lua50::lua_State* L) {
    const double i = leaf::lua_tonumber(L, 2);
    leaf::luaL_checktype(L, 1, kTypeTable);
    if (i == 0.0 && leaf::lua_type(L, 2) == kTypeNone) {
        leaf::lua_pushstring(L, "ipairs");
        leaf::lua_rawget(L, kGlobalsIndex);
        leaf::lua_pushvalue(L, 1);
        leaf::lua_pushnumber(L, 0.0);
        return 3;
    }
    leaf::lua_pushnumber(L, i + 1.0);
    leaf::lua_rawgeti(L, 1, static_cast<int>(i + 1.0));
    return (leaf::lua_type(L, -1) != kTypeNil) ? 2 : 0;
}
REIMPL_REPLACE(0x1407cf6e0, luaB_ipairs);

// loadstring(s [, chunkname]): compiles the string with the chunk name (the
// string itself by default). Returns the function, or nil and the message.
int luaB_loadstring(lua50::lua_State* L) {
    std::size_t len = 0;
    const char* s = leaf::luaL_checklstring(L, 1, &len);
    const char* chunkname = leaf::luaL_optlstring(L, 2, s, nullptr);
    const int status = static_cast<int>(leaf::luaL_loadbuffer(L, s, len, chunkname));
    if (status == 0) return 1;
    leaf::lua_pushnil(L);
    leaf::lua_insert(L, -2);
    return 2;
}
REIMPL_REPLACE(0x1407cf7d0, luaB_loadstring);

// loadfile([filename]): compiles a file; nil and the message on failure.
int luaB_loadfile(lua50::lua_State* L) {
    const char* fname = leaf::luaL_optlstring(L, 1, nullptr, nullptr);
    if (static_cast<int>(leaf::luaL_loadfile(L, fname)) == 0) return 1;
    leaf::lua_pushnil(L);
    leaf::lua_insert(L, -2);
    return 2;
}
REIMPL_REPLACE(0x1407cf850, luaB_loadfile);

// dofile([filename]): loads the file and calls it with no arguments; all of
// its results are returned. A load error is raised with lua_error.
int luaB_dofile(lua50::lua_State* L) {
    const char* fname = leaf::luaL_optlstring(L, 1, nullptr, nullptr);
    const int n = leaf::lua_gettop(L);
    if (static_cast<int>(leaf::luaL_loadfile(L, fname)) != 0) leaf::lua_error(L);
    leaf::lua_call(L, 0, -1);
    return leaf::lua_gettop(L) - n;
}
REIMPL_REPLACE(0x1407cf8b0, luaB_dofile);

// pcall(f, ...): calls f in protected mode; returns the status and the results.
int luaB_pcall(lua50::lua_State* L) {
    leaf::luaL_checkany(L, 1);
    const int status = leaf::lua_pcall(L, leaf::lua_gettop(L) - 1, -1, 0);
    leaf::lua_pushboolean(L, status == 0);
    leaf::lua_insert(L, 1);
    return leaf::lua_gettop(L);
}
REIMPL_REPLACE(0x1407cfa10, luaB_pcall);

// xpcall(f, msgh): as pcall, with the message handler msgh.
int luaB_xpcall(lua50::lua_State* L) {
    leaf::luaL_checkany(L, 2);
    leaf::lua_settop(L, 2);
    leaf::lua_insert(L, 1);
    const int status = leaf::lua_pcall(L, 0, -1, 1);
    leaf::lua_pushboolean(L, status == 0);
    leaf::lua_replace(L, 1);
    return leaf::lua_gettop(L);
}
REIMPL_REPLACE(0x1407cfa70, luaB_xpcall);

// LUA_PATH lookup used by require: the global "LUA_PATH" when it is a string,
// else the environment variable LUA_PATH, else the default "?;?.lua".
// Original name unknown (Petroglyph addition).
const char* getLuaPathSetting(lua50::lua_State* L) {
    leaf::lua_pushstring(L, "LUA_PATH");  // "LUA_PATH"
    leaf::lua_gettable(L, kGlobalsIndex);
    const char* path = leaf::lua_tostring(L, -1);
    leaf::lua_settop(L, -2);
    if (path != nullptr) return path;
    path = std::getenv("LUA_PATH");  // getenv("LUA_PATH")
    if (path == nullptr) path = "?;?.lua";  // "?;?.lua"
    return path;
}
REIMPL_REPLACE(0x1407d03b0, getLuaPathSetting);

// newproxy([x]): a new userdata. With true, a new metatable is created and
// registered in the registry as a proxy metatable; with a proxy (userdata
// whose metatable is registered) the userdata gets that metatable.
int luaB_newproxy(lua50::lua_State* L) {
    leaf::lua_settop(L, 1);
    leaf::lua_newuserdata(L, 0);
    if (leaf::lua_toboolean(L, 1) == 0) return 1;
    if (leaf::lua_type(L, 1) == kTypeBoolean) {
        leaf::lua_newtable(L);
        leaf::lua_pushvalue(L, -1);
        leaf::lua_pushboolean(L, 1);
        leaf::lua_rawset(L, lua50::LUA_GLOBALSINDEX - 1);
    } else {
        if (leaf::lua_getmetatable(L, 1) == 0) {
            leaf::luaL_argerror(L, 1, text(0x1408fe4c0));  // "boolean or proxy expected"
        } else {
            leaf::lua_rawget(L, lua50::LUA_GLOBALSINDEX - 1);
            const int proxy = leaf::lua_toboolean(L, -1);
            leaf::lua_settop(L, -2);
            if (proxy == 0) leaf::luaL_argerror(L, 1, text(0x1408fe4c0));  // "boolean or proxy expected"
        }
        leaf::lua_getmetatable(L, 1);
    }
    leaf::lua_setmetatable(L, 2);
    return 1;
}
REIMPL_REPLACE(0x1407d04c0, luaB_newproxy);

// luaopen_base(L): the base library in the globals, _G, _VERSION, newproxy
// and the coroutine table, and the _LOADED entry.
int luaopen_base(lua50::lua_State* L) {
    struct Entry { const char* Name; lua_CFunction Function; };
    static const Entry base_library[] = {
        {"error", luaB_error},
        {"getmetatable", luaB_getmetatable},
        {"setmetatable", luaB_setmetatable},
        {"getfenv", luaB_getfenv},
        {"setfenv", luaB_setfenv},
        {"next", luaB_next},
        {"ipairs", luaB_ipairs},
        {"pairs", luaB_pairs},
        {"print", luaB_print},
        {"tonumber", luaB_tonumber},
        {"tostring", luaB_tostring},
        {"type", luaB_type},
        {"assert", luaB_assert},
        {"unpack", luaB_unpack},
        {"rawequal", luaB_rawequal},
        {"rawget", luaB_rawget},
        {"rawset", luaB_rawset},
        {"pcall", luaB_pcall},
        {"xpcall", luaB_xpcall},
        {"collectgarbage", luaB_collectgarbage},
        {"gcinfo", luaB_gcinfo},
        {"loadfile", luaB_loadfile},
        {"dofile", luaB_dofile},
        {"loadstring", luaB_loadstring},
        {"require", luaB_require},
        {nullptr, nullptr}
    };
    static const Entry coroutine_library[] = {
        {"create", luaB_cocreate},
        {"wrap", luaB_cowrap},
        {"resume", luaB_coresume},
        {"yield", luaB_yield},
        {"status", luaB_costatus},
        {nullptr, nullptr}
    };
    leaf::lua_pushlstring(L, "_G", 2);  // "_G"
    leaf::lua_pushvalue(L, kGlobalsIndex);
    leaf::luaL_openlib(L, nullptr, base_library, 0);
    leaf::lua_pushlstring(L, "_VERSION", 8);  // "_VERSION"
    leaf::lua_pushlstring(L, "Lua 5.0.2", 9);  // "Lua 5.0.2"
    leaf::lua_rawset(L, -3);
    leaf::lua_pushlstring(L, "newproxy", 8);  // "newproxy"
    leaf::lua_newtable(L);
    leaf::lua_pushvalue(L, -1);
    leaf::lua_setmetatable(L, -2);  // the proxy table is its own metatable
    leaf::lua_pushlstring(L, "__mode", 6);  // "__mode"
    leaf::lua_pushlstring(L, "k", 1);  // "k"
    leaf::lua_rawset(L, -3);
    leaf::lua_pushcclosure(L, luaB_newproxy, 1);
    leaf::lua_rawset(L, -3);
    leaf::lua_rawset(L, -1);  // _G._G = _G
    leaf::luaL_openlib(L, "coroutine", coroutine_library, 0);  // "coroutine"
    leaf::lua_newtable(L);
    leaf::lua_pushstring(L, "_LOADED");  // "_LOADED"
    leaf::lua_insert(L, -2);
    leaf::lua_settable(L, kGlobalsIndex);
    return 0;
}
REIMPL_REPLACE(0x1407d05c0, luaopen_base);

}  // namespace leaf
