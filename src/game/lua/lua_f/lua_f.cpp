#include "leaf_api_lua_f.hpp"
#include <cstdio>
#include "core/hook.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"

#include "game/lua/lua_api.hpp"

// lauxlib.c of Lua 5.0.2 as linked into StarWarsG.exe. Functions that reach
// the Petroglyph file-hook table (G(L) + 0xa0 .. 0xd8) or the Petroglyph
// weak-table helpers are left to the original; see REPORT.txt.

namespace {

using lua50::lua_CFunction;
using lua50::lua_State;

constexpr int kBufferSize = 0x200;  // LUAL_BUFFERSIZE: the buffer ends at B + 0x218
constexpr int kAdjustLimit = 10;    // adjuststack's LIMIT
constexpr int kLuaTNumber = 3;
constexpr int kLuaTString = 4;
constexpr int kLuaTNone = -1;
constexpr int kLuaGlobalsIndex = -10001;

// luaL_Buffer: char *p; int lvl; lua_State *L; char buffer[LUAL_BUFFERSIZE].
struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[kBufferSize];
};
static_assert(offsetof(luaL_Buffer, lvl) == 8 && offsetof(luaL_Buffer, L) == 0x10 && offsetof(luaL_Buffer, buffer) == 0x18 &&
              sizeof(luaL_Buffer) == 0x218);

// lua_Debug as the 5.0.2 headers lay it out.
struct LuaDebug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int linedefined;
    char short_src[60];
    int i_ci;
};
static_assert(offsetof(LuaDebug, name) == 8 && offsetof(LuaDebug, namewhat) == 0x10 && offsetof(LuaDebug, currentline) == 0x28 &&
              offsetof(LuaDebug, short_src) == 0x34 && offsetof(LuaDebug, i_ci) == 0x70 && sizeof(LuaDebug) == 0x78);

// Struct of luaL_loadbuffer's reader (getS) and of the file reader's LoadF.
struct LoadS {
    const char* s;
    std::size_t size;
};
struct LoadF {
    void* f;  // FILE*
    char buff[0x200];
};
static_assert(offsetof(LoadF, buff) == 8 && sizeof(LoadF) == 0x208);

// The lua_* functions of this build, called at their original addresses. The
// macros of lua.h are expanded here exactly as the original calls them.
namespace api {

int gettop(lua_State* L) { return leaf::lua_gettop(L); }
void settop(lua_State* L, int idx) { leaf::lua_settop(L, idx); }
int type(lua_State* L, int idx) { return leaf::lua_type(L, idx); }
const char* type_name(lua_State* L, int t) { return leaf::lua_typename(L, t); }
const char* tostring(lua_State* L, int idx) { return leaf::lua_tostring(L, idx); }
double tonumber(lua_State* L, int idx) { return leaf::lua_tonumber(L, idx); }
int isnumber(lua_State* L, int idx) { return leaf::lua_isnumber(L, idx); }
std::size_t objlen(lua_State* L, int idx) { return leaf::lua_strlen(L, idx); }
void pushstring(lua_State* L, const char* s) { leaf::lua_pushstring(L, s); }
void pushlstring(lua_State* L, const char* s, std::size_t len) { leaf::lua_pushlstring(L, s, len); }
void pushvalue(lua_State* L, int idx) { leaf::lua_pushvalue(L, idx); }
void pushcclosure(lua_State* L, lua_CFunction f, int n) { leaf::lua_pushcclosure(L, f, n); }
void newtable(lua_State* L) { leaf::lua_newtable(L); }
void gettable(lua_State* L, int idx) { leaf::lua_gettable(L, idx); }
void settable(lua_State* L, int idx) { leaf::lua_settable(L, idx); }
void rawget(lua_State* L, int idx) { leaf::lua_rawget(L, idx); }
int getmetatable(lua_State* L, int idx) { return leaf::lua_getmetatable(L, idx); }
void remove(lua_State* L, int idx) { leaf::lua_remove(L, idx); }
void insert(lua_State* L, int idx) { leaf::lua_insert(L, idx); }
void call(lua_State* L, int nargs, int nresults) { leaf::lua_call(L, nargs, nresults); }
void concat(lua_State* L, int n) { leaf::lua_concat(L, n); }
int checkstack(lua_State* L, int space) { return leaf::lua_checkstack(L, space); }
int error(lua_State* L) { return static_cast<int>(leaf::lua_error(L)); }
const char* pushvfstring(lua_State* L, const char* fmt, va_list argp) { return leaf::lua_pushvfstring(L, fmt, argp); }

// lua_getstack is recovered by leaf_cu; lua_getinfo is still original.
std::uint32_t getstack(lua_State* L, int level, LuaDebug* ar) { return leaf::Lua_Get_Stack_CU(L, level, ar); }
std::uint32_t getinfo(lua_State* L, const char* what, LuaDebug* ar) { return static_cast<std::uint32_t>(leaf::lua_getinfo(L, what, ar)); }

}  // namespace api

// lua_pop(L, n) is lua_settop(L, -(n)-1) in lua.h.
void pop(lua_State* L, int n) { api::settop(L, -n - 1); }

// Constants in the image: format strings and the empty string slot.
const char* str_n() { return "n"; }
const char* str_method() { return "method"; }
const char* str_unknown_name() { return "?"; }  // "?"
const char* str_snl() { return "Snl"; }
const char* str_where_fmt() { return "%s:%d: "; }  // "%s:%d: "
const char* str_expected_got() { return "%s expected, got %s"; }  // "%s expected, got %s"
const char* str_stack_overflow() { return "stack overflow (%s)"; }  // "stack overflow (%s)"
const char* str_value_expected() { return "value expected"; }  // "value expected"
const char* str_calling_bad_self() { return "calling `%s' on bad self (%s)"; }
const char* str_bad_argument() { return "bad argument #%d to `%s' (%s)"; }
const char* str_empty() { return ""; }  // zero-length push source

}  // namespace

namespace leaf {

// Lua 5.0.2 lauxlib.c. The functions below take luaL_Buffer as void*; it is
// cast to the local layout above.

// Keeps at most LIMIT pieces of the buffer on the stack, concatenating the
// upper ones (static adjuststack in lauxlib.c).
void adjuststack(void* Bv) {
    auto* B = static_cast<luaL_Buffer*>(Bv);
    if (B->lvl > 1) {
        lua_State* L = B->L;
        int toget = 1;  // number of levels to concatenate
        std::size_t toplen = api::objlen(L, -1);
        do {
            std::size_t l = api::objlen(L, ~toget);
            if (B->lvl - toget + 1 >= kAdjustLimit || toplen > l) {
                toplen += l;
                ++toget;
            } else {
                break;
            }
        } while (toget < B->lvl);
        api::concat(L, toget);
        B->lvl = B->lvl + (1 - toget);
    }
}
REIMPL_REPLACE(0x1407cda70, adjuststack);

// Reader for luaL_loadbuffer: hands out the whole string once.
const char* getS(lua_State*, void* ud, std::size_t* size) {
    auto* ls = static_cast<LoadS*>(ud);
    if (ls->size == 0) return nullptr;
    *size = ls->size;
    ls->size = 0;
    return ls->s;
}
REIMPL_REPLACE(0x1407cdd40, getS);

// Reader for luaL_loadfile: reads up to 512 bytes per call from the FILE*.
const char* getF(lua_State*, void* ud, std::size_t* size) {
    auto* lf = static_cast<LoadF*>(ud);
    if (std::feof(static_cast<FILE*>(lf->f)) != 0) return nullptr;  // feof
    *size = std::fread(lf->buff, 1, 0x200, static_cast<FILE*>(lf->f));  // fread
    return *size == 0 ? nullptr : lf->buff;
}
REIMPL_REPLACE(0x1407cee50, getF);

// Peeks one byte of the file: fgetc then ungetc of the same byte.
int Lua_File_Peek_Char(lua_State*, void* ud) {
    auto* lf = static_cast<LoadF*>(ud);
    int c = std::fgetc(static_cast<FILE*>(lf->f));  // fgetc
    return std::ungetc(c, static_cast<FILE*>(lf->f));  // ungetc
}
REIMPL_REPLACE(0x1407cee30, Lua_File_Peek_Char);

// luaL_addlstring: appends s[0..l) through the buffer, flushing when full.
void luaL_addlstring(void* Bv, const char* s, std::size_t l) {
    auto* B = static_cast<luaL_Buffer*>(Bv);
    if (l == 0) return;
    do {
        if (B->p >= B->buffer + kBufferSize && B->p != B->buffer) {
            api::pushlstring(B->L, B->buffer, static_cast<std::size_t>(B->p - B->buffer));
            ++B->lvl;
            B->p = B->buffer;
            adjuststack(B);
        }
        *B->p++ = *s++;
        --l;
    } while (l != 0);
}
REIMPL_REPLACE(0x1407cde20, luaL_addlstring);

// luaL_addvalue: appends the string on top of the stack and pops it.
void luaL_addvalue(void* Bv) {
    auto* B = static_cast<luaL_Buffer*>(Bv);
    lua_State* L = B->L;
    std::size_t len = api::objlen(L, -1);
    const char* s = api::tostring(L, -1);
    if (len <= static_cast<std::size_t>((B->buffer + kBufferSize) - B->p)) {
        std::memcpy(B->p, s, len);
        B->p += len;
        pop(L, 1);
    } else {
        std::size_t pending = static_cast<std::size_t>(B->p - B->buffer);
        if (pending != 0) {
            api::pushlstring(L, B->buffer, pending);
            ++B->lvl;
            B->p = B->buffer;
            api::insert(L, -2);
        }
        ++B->lvl;
        adjuststack(B);
    }
}
REIMPL_REPLACE(0x1407cdec0, luaL_addvalue);

// Error at argument narg: "bad argument #narg to 'name' (extramsg)", or
// "calling 'name' on bad self" for a method call.
int luaL_error(lua_State* L, const char* fmt, ...);

int luaL_argerror(lua_State* L, int narg, const char* extramsg) {
    LuaDebug ar{};
    api::getstack(L, 0, &ar);
    api::getinfo(L, str_n(), &ar);
    if (std::strcmp(ar.namewhat, str_method()) == 0) {
        narg = narg - 1;
        if (narg == 0) return luaL_error(L, str_calling_bad_self(), ar.name, extramsg);
    }
    const char* name = ar.name != nullptr ? ar.name : str_unknown_name();
    return luaL_error(L, str_bad_argument(), narg, name, extramsg);
}
REIMPL_REPLACE(0x1407cdf80, luaL_argerror);

void luaL_buffinit(lua_State* L, void* Bv) {
    auto* B = static_cast<luaL_Buffer*>(Bv);
    B->p = B->buffer;
    B->lvl = 0;
    B->L = L;
}
REIMPL_REPLACE(0x1407ce050, luaL_buffinit);

// Returns the field `event` of the metatable of obj (or nothing: 0).
int luaL_getmetafield(lua_State* L, int obj, const char* event) {
    if (api::getmetatable(L, obj) == 0) return 0;
    api::pushstring(L, event);
    api::rawget(L, -2);
    if (api::type(L, -1) == 0) {  // nil
        pop(L, 2);
        return 0;
    }
    api::remove(L, -2);
    return 1;
}
REIMPL_REPLACE(0x1407ce3c0, luaL_getmetafield);

// Calls the metamethod `event` of obj on obj; returns 1 if it was there.
int luaL_callmeta(lua_State* L, int obj, const char* event) {
    if (obj > -10000 && obj <= 0) obj = api::gettop(L) + obj + 1;  // lua_abs
    if (luaL_getmetafield(L, obj, event) == 0) return 0;
    api::pushvalue(L, obj);
    api::call(L, 1, 1);
    return 1;
}
REIMPL_REPLACE(0x1407ce070, luaL_callmeta);

void luaL_checkany(lua_State* L, int narg) {
    if (api::type(L, narg) == kLuaTNone) luaL_argerror(L, narg, str_value_expected());
}
REIMPL_REPLACE(0x1407ce130, luaL_checkany);

// "<tname> expected, got <type of narg>"; tag is the expected type number.
int tag_error(lua_State* L, int narg, int tag) {
    const char* expected = api::type_name(L, tag);
    const char* got = api::type_name(L, api::type(L, narg));
    const char* msg = leaf::lua_pushfstring(L, str_expected_got(), expected, got);
    return luaL_argerror(L, narg, msg);
}
REIMPL_REPLACE(0x1407ceec0, tag_error);

int luaL_typerror(lua_State* L, int narg, const char* tname) {
    const char* got = api::type_name(L, api::type(L, narg));
    const char* msg = leaf::lua_pushfstring(L, str_expected_got(), tname, got);
    return luaL_argerror(L, narg, msg);
}
REIMPL_REPLACE(0x1407cecb0, luaL_typerror);

const char* luaL_checklstring(lua_State* L, int narg, std::size_t* len) {
    const char* s = api::tostring(L, narg);
    if (s == nullptr) {
        const char* expected = api::type_name(L, kLuaTString);
        const char* got = api::type_name(L, api::type(L, narg));
        const char* msg = leaf::lua_pushfstring(L, str_expected_got(), expected, got);
        luaL_argerror(L, narg, msg);
    }
    if (len != nullptr) *len = api::objlen(L, narg);
    return s;
}
REIMPL_REPLACE(0x1407ce170, luaL_checklstring);

double luaL_checknumber(lua_State* L, int narg) {
    double d = api::tonumber(L, narg);
    if (d == 0.0 && api::isnumber(L, narg) == 0) tag_error(L, narg, kLuaTNumber);
    return d;
}
REIMPL_REPLACE(0x1407ce220, luaL_checknumber);

void luaL_checkstack(lua_State* L, int space, const char* msg) {
    if (api::checkstack(L, space) == 0) luaL_error(L, str_stack_overflow(), msg);
}
REIMPL_REPLACE(0x1407ce280, luaL_checkstack);

void luaL_checktype(lua_State* L, int narg, int t) {
    if (api::type(L, narg) != t) tag_error(L, narg, t);
}
REIMPL_REPLACE(0x1407ce2c0, luaL_checktype);

const char* luaL_optlstring(lua_State* L, int narg, const char* def, std::size_t* len) {
    if (api::type(L, narg) < 1) {  // none or nil
        if (len != nullptr) *len = def != nullptr ? std::strlen(def) : 0;
        return def;
    }
    return luaL_checklstring(L, narg, len);
}
REIMPL_REPLACE(0x1407ce8c0, luaL_optlstring);

double luaL_optnumber(lua_State* L, int narg, double def) {
    if (api::type(L, narg) > 0) {
        def = api::tonumber(L, narg);
        if (def == 0.0 && api::isnumber(L, narg) == 0) tag_error(L, narg, kLuaTNumber);
    }
    return def;
}
REIMPL_REPLACE(0x1407ce9b0, luaL_optnumber);

// luaL_Reg: { const char *name; lua_CFunction func; }, terminated by name == NULL.
struct luaL_Reg {
    const char* name;
    lua_CFunction func;
};

void luaL_openlib(lua_State* L, const char* libname, const void* reg, int nup) {
    auto* l = static_cast<const luaL_Reg*>(reg);
    if (libname != nullptr) {
        api::pushstring(L, libname);
        api::gettable(L, kLuaGlobalsIndex);
        if (api::type(L, -1) == 0) {  // no table yet
            pop(L, 1);
            api::newtable(L);
            api::pushstring(L, libname);
            api::pushvalue(L, -2);
            api::settable(L, kLuaGlobalsIndex);
        }
        api::insert(L, -nup - 1);  // move the library table below the upvalues
    }
    for (; l->name != nullptr; ++l) {
        api::pushstring(L, l->name);
        for (int i = 0; i < nup; ++i) api::pushvalue(L, -nup - 1);  // copy upvalues to the top
        api::pushcclosure(L, l->func, nup);
        api::settable(L, -nup - 3);
    }
    pop(L, nup);  // remove upvalues
}
REIMPL_REPLACE(0x1407ce7a0, luaL_openlib);

// Returns the buffer after flushing any pending text onto the stack.
char* luaL_prepbuffer(void* Bv) {
    auto* B = static_cast<luaL_Buffer*>(Bv);
    if (B->p != B->buffer) {
        api::pushlstring(B->L, B->buffer, static_cast<std::size_t>(B->p - B->buffer));
        ++B->lvl;
        B->p = B->buffer;
        adjuststack(B);
    }
    return B->buffer;
}
REIMPL_REPLACE(0x1407cea20, luaL_prepbuffer);

// Pushes the final string: concatenates everything left on the stack.
void luaL_pushresult(void* Bv) {
    auto* B = static_cast<luaL_Buffer*>(Bv);
    int n;
    if (B->p != B->buffer) {
        api::pushlstring(B->L, B->buffer, static_cast<std::size_t>(B->p - B->buffer));
        ++B->lvl;
        n = B->lvl;
        B->p = B->buffer;
    } else {
        n = B->lvl;
    }
    api::concat(B->L, n);
    B->lvl = 1;
}
REIMPL_REPLACE(0x1407cea70, luaL_pushresult);

// Adds "file:line: " of the function at `level` (or nothing, as "").
void luaL_where(lua_State* L, int level) {
    LuaDebug ar{};
    if (api::getstack(L, level, &ar) != 0) {
        api::getinfo(L, str_snl(), &ar);
        if (ar.currentline > 0) {
            leaf::lua_pushfstring(L, str_where_fmt(), ar.short_src, ar.currentline);
            return;
        }
    }
    api::pushlstring(L, str_empty(), 0);
}
REIMPL_REPLACE(0x1407ced10, luaL_where);

// Raises a runtime error with the location of the running Lua function.
int luaL_error(lua_State* L, const char* fmt, ...) {
    luaL_where(L, 1);
    va_list argp;
    va_start(argp, fmt);
    api::pushvfstring(L, fmt, argp);
    va_end(argp);
    api::concat(L, 2);
    return api::error(L);
}
REIMPL_REPLACE(0x1407ce300, luaL_error);

}  // namespace leaf
