#include "leaf_api_lua_t.hpp"
#include "core/hook.hpp"
#include "game/lua/script/chunk_cache.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_f/leaf_api_lua_f.hpp"

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cerrno>
#include "game/lua/lua_api.hpp"

// lua.c's dochunk, lauxlib.c's load helpers and the Petroglyph file-hook
// functions of Lua 5.0.2 as linked into StarWarsG.exe. The hooks live in
// global_State::filehooks (G(L)+0xa0); the loaders reach stdio through them.
// The CRT helpers are called at the addresses the original calls.

namespace {

using lua50::lua_State;

// LoadF of lua_f (the hook file state): FILE* f, then the 512-byte buffer.
// The open hook allocates 0x208 bytes for it.
struct LoadF {
    void* f;
    char buff[0x200];
};
static_assert(sizeof(LoadF) == 0x208);

// LoadS of luaL_loadbuffer: the string and its length (read by getS in lua_f).
struct LoadS {
    const char* s;
    std::size_t size;
};

// Data block of luaL_loadfile's reader: the hook file state and the state
// whose global_State holds the hooks.
struct FileReadState {
    void* ud;
    lua_State* L;
};
static_assert(offsetof(FileReadState, L) == 8 && sizeof(FileReadState) == 0x10);

static_assert(offsetof(lua50::global_State, filehooks) == 0xa0);

// Hook slots. The table itself is passed as the first argument of each.
using OpenHook = void* (*)(lua50::LuaFileHooks*, const char*, const char*);
using CloseHook = int (*)(lua50::LuaFileHooks*, void*);
using ReaderHook = const char* (*)(lua50::LuaFileHooks*, void*, std::size_t*);
using PeekHook = int (*)(lua50::LuaFileHooks*, void*);
using MessageHook = const char* (*)(lua50::LuaFileHooks*, void*);

lua50::LuaFileHooks* hooks_of(lua_State* L) { return &lua50::G(L)->filehooks; }
void* hook_open(lua50::LuaFileHooks* h, const char* name, const char* mode) {
    return reinterpret_cast<OpenHook>(h->open)(h, name, mode);
}
int hook_close(lua50::LuaFileHooks* h, void* ud) { return reinterpret_cast<CloseHook>(h->close)(h, ud); }
int hook_peek(lua50::LuaFileHooks* h, void* ud) { return reinterpret_cast<PeekHook>(h->peek)(h, ud); }
const char* hook_message(lua50::LuaFileHooks* h, void* ud) { return reinterpret_cast<MessageHook>(h->message)(h, ud); }

const char* str_n() { return "n"; }           // "n"
const char* str_mode_r() { return "r"; }     // "r"
const char* str_mode_rb() { return "rb"; }    // "rb"

}  // namespace

namespace leaf {

// lua.c dochunk: after a successful load (status 0) runs the chunk with
// lua_pcall(L, 0, LUA_MULTRET, 0), then reports a failure. The report is done
// inline here: the message goes to the _ALERT global when it is a function
// (the message is inserted below it and called), otherwise to stderr through
// the wide-format printf helper 0x1400e9400; that helper's format string is
// the narrow bytes "%s\n" read as wchar_t, and the original passes it as is.
// Returns the status. The original name of the report step is not confirmed.
int dochunk(lua_State* L, int status) {
    if (status == 0) {
        status = lua_pcall(L, 0, -1, 0);
        if (status == 0) return 0;
    }
    lua_pushstring(L, "_ALERT");  // "_ALERT"
    lua_gettable(L, lua50::LUA_GLOBALSINDEX);
    if (lua_type(L, -1) == lua50::LUA_TFUNCTION) {
        lua_insert(L, -2);
        lua_call(L, 1, 0);
    } else {
        const char* msg = lua_tostring(L, -2);
        void* stderr_stream = reimpl::call<void*>(0x140784a34, 2);  // __acrt_iob_func(2)
        reimpl::original<std::int32_t (*)(void*, const wchar_t*, ...)>(0x1400e9400)(stderr_stream, reimpl::at<const wchar_t>(0x140816db4), msg);
        lua_settop(L, -3);
    }
    return status;
}
REIMPL_REPLACE(0x1407cdb10, dochunk);

// Petroglyph file hook close(hooks, LoadF*): fclose unless the file is stdin,
// then frees the LoadF through the hooks' allocator state (the main thread).
int Lua_File_Close(lua50::LuaFileHooks* hooks, void* ud) {
    auto* lf = static_cast<LoadF*>(ud);
    int result = 0;
    if (lf->f != stdin) {  // __acrt_iob_func(0) is stdin
        result = std::fclose(static_cast<FILE*>(lf->f));  // fclose
    }
    luaM_realloc(hooks->alloc_state, lf, 0x208, 0);
    return result;
}
REIMPL_REPLACE(0x1407cdbe0, Lua_File_Close);

// lauxlib errfile with the Petroglyph message hook: pushes
// "cannot read <name>: <message>", where the name is the stack value at
// fnameindex without its first character ('@' or '='), removes that value
// and returns LUA_ERRFILE. The hook gets ud (a LoadF, or NULL for errno).
int errfile(lua_State* L, int fnameindex, void* ud) {
    const char* filename = lua_tostring(L, fnameindex) + 1;
    const char* serr = hook_message(hooks_of(L), ud);
    lua_pushfstring(L, "cannot read %s: %s", filename, serr);  // "cannot read %s: %s"
    lua_remove(L, fnameindex);
    return lua50::LUA_ERRFILE;
}
REIMPL_REPLACE(0x1407cdc50, errfile);

// Petroglyph file hook message(hooks, LoadF*): the error text for the file.
// With no file, strerror(errno). With a file whose ferror flag is clear, NULL.
// Otherwise strerror(errno) when it returns a string (NULL is returned), and
// the empty string when strerror gives NULL. Each errno read goes through
// 0x140780a40, which yields a pointer to the errno word.
const char* Lua_File_Message(lua50::LuaFileHooks*, void* ud) {
    if (ud == nullptr) return std::strerror(errno);
    auto* lf = static_cast<LoadF*>(ud);
    if (std::ferror(static_cast<FILE*>(lf->f)) == 0) return nullptr;  // ferror
    if (std::strerror(errno) != nullptr) return nullptr;
    return "";  // ""
}
REIMPL_REPLACE(0x1407cdcd0, Lua_File_Message);

// Reader for luaL_loadfile (passed to lua_load): data is a FileReadState. It
// forwards to the file hook's reader slot with the hook table as the first
// argument; the lua_State argument of the reader is not used by the original.
const char* Lua_File_Reader_Dispatch(lua_State*, void* data, std::size_t* size) {
    auto* rd = static_cast<FileReadState*>(data);
    lua50::LuaFileHooks* hooks = hooks_of(rd->L);
    return reinterpret_cast<ReaderHook>(hooks->reader)(hooks, rd->ud, size);
}
REIMPL_REPLACE(0x1407cdd20, Lua_File_Reader_Dispatch);

// Petroglyph addition, original name unknown. Pushes the weak-keyed table kept
// in registry[2]: when that slot is nil, a new table is created, made its own
// metatable with __mode = "k" and stored in registry[2]. Either way one value
// is left on the stack. The original returns lua_type of a non-nil slot on the
// first path and whatever lua_rawseti leaves in eax on the other; no caller
// reads that value, so it is declared void.
void Lua_Push_Weak_Registry_Table(lua_State* L) {
    lua_rawgeti(L, lua50::LUA_REGISTRYINDEX, 2);
    if (lua_type(L, -1) != 0) return;  // not nil: keep the value
    lua_settop(L, -2);
    lua_newtable(L);
    lua_pushvalue(L, -1);
    lua_setmetatable(L, -2);
    lua_pushlstring(L, "__mode", 6);  // "__mode"
    lua_pushlstring(L, "k", 1);  // "k"
    lua_rawset(L, -3);
    lua_pushvalue(L, -1);
    lua_rawseti(L, lua50::LUA_REGISTRYINDEX, 2);
}
REIMPL_REPLACE(0x1407cdd60, Lua_Push_Weak_Registry_Table);

// Returns the file-hook table of the state (G(L) + 0xa0).
lua50::LuaFileHooks* Lua_Get_File_Hooks(lua_State* L) { return hooks_of(L); }
REIMPL_REPLACE(0x1407ce3b0, Lua_Get_File_Hooks);

// lauxlib luaL_getn: the table's border. A numeric "n" field is returned when
// it is non-negative; otherwise the weak registry table is consulted for the
// same key, and failing that the border is found by scanning t[1], t[2], ...
// until a nil value. A negative index is made absolute first.
int luaL_getn(lua_State* L, int t) {
    if (t > lua50::LUA_REGISTRYINDEX && t <= 0) t = lua_gettop(L) + t + 1;
    lua_pushlstring(L, str_n(), 1);
    lua_rawget(L, t);
    const int n = static_cast<int>(lua_tonumber(L, -1));
    if (n != 0 || lua_isnumber(L, -1) != 0) {
        lua_settop(L, -2);
        if (n >= 0) return n;
    } else {
        lua_settop(L, -2);
    }
    Lua_Push_Weak_Registry_Table(L);
    lua_pushvalue(L, t);
    lua_rawget(L, -2);
    const int n2 = static_cast<int>(lua_tonumber(L, -1));
    if (n2 != 0 || lua_isnumber(L, -1) != 0) {
        lua_settop(L, -3);
        if (n2 >= 0) return n2;
    } else {
        lua_settop(L, -3);
    }
    int i = 1;
    lua_rawgeti(L, t, i);
    while (lua_type(L, -1) != 0) {
        lua_settop(L, -2);
        ++i;
        lua_rawgeti(L, t, i);
    }
    lua_settop(L, -2);
    return i - 1;
}
REIMPL_REPLACE(0x1407ce440, luaL_getn);

// lauxlib luaL_loadbuffer: the name is the fourth argument, which the original
// passes through from its caller's r9 without touching it.
int luaL_loadbuffer(lua_State* L, const char* buff, std::size_t size, const char* name) {
    LoadS ls{buff, size};
    return lua_load(L, leaf::getS, &ls, name);
}
REIMPL_REPLACE(0x1407ce5b0, luaL_loadbuffer);

// lauxlib luaL_loadfile through the file hooks. A file whose first byte is
// neither a space nor printable (checked with isspace/isprint on the peeked
// byte) is closed and reopened in "rb" mode. Note the original passes the
// freed LoadF to errfile when the read failed; that is kept.
int luaL_loadfile(lua_State* L, const char* filename) {
    const int fnameindex = lua_gettop(L) + 1;  // index of the file name on the stack
    lua50::LuaFileHooks* hooks = hooks_of(L);
    const bool fromStdin = filename == nullptr;
    void* lf;
    if (fromStdin) {
        lua_pushlstring(L, "=stdin", 6);
        lf = hook_open(hooks, nullptr, str_mode_r());
    } else {
        lua_pushfstring(L, "@%s", filename);  // "@%s"
        lf = hook_open(hooks, filename, str_mode_r());
    }
    if (lf == nullptr) return errfile(L, fnameindex, nullptr);

    // The peeked byte is sign-extended from its low 8 bits (movsx in the original).
    const int c = static_cast<std::int8_t>(hook_peek(hooks, lf));
    if (std::isspace(c) == 0 && std::isprint(c) == 0 && !fromStdin) {
        hook_close(hooks, lf);
        lf = hook_open(hooks, filename, str_mode_rb());
        if (lf == nullptr) return errfile(L, fnameindex, nullptr);
    }

    const char* name = lua_tostring(L, -1);
    FileReadState state{lf, L};
    const auto cached = !fromStdin && c != 0x1b
        ? engine::lua::ScriptChunkScope::Try_Load(L, lf, name) : std::nullopt;
    const int status = cached ? *cached : lua_load(L, Lua_File_Reader_Dispatch, &state, name);
    const char* readstatus = hook_message(hooks, lf);
    hook_close(hooks, lf);
    if (readstatus == nullptr) {
        lua_remove(L, fnameindex);
        return status;
    }
    lua_settop(L, fnameindex);
    return errfile(L, fnameindex, lf);
}
REIMPL_REPLACE(0x1407ce5e0, luaL_loadfile);

// Petroglyph file-hook installer: a non-NULL table is copied into
// G(L)->filehooks; NULL installs the default hooks (the functions above and
// the reader luaL_loadfile uses). The main thread is then stored as the hooks'
// allocator state. Returns 1.
int Lua_Install_File_Hooks(lua_State* L, const lua50::LuaFileHooks* hooks) {
    lua50::global_State* g = lua50::G(L);
    if (hooks != nullptr) {
        g->filehooks = *hooks;
    } else {
        g->filehooks.open = reinterpret_cast<void*>(&Lua_File_Open);
        g->filehooks.close = reinterpret_cast<void*>(&Lua_File_Close);
        g->filehooks.reader = reinterpret_cast<void*>(+[](lua50::LuaFileHooks*, void* data, std::size_t* size) { return getF(nullptr, data, size); });
        g->filehooks.reserved_18 = nullptr;
        g->filehooks.peek = reinterpret_cast<void*>(+[](lua50::LuaFileHooks*, void* data) { return Lua_File_Peek_Char(nullptr, data); });
        g->filehooks.message = reinterpret_cast<void*>(&Lua_File_Message);
        g->filehooks.reserved_38 = nullptr;
    }
    g->filehooks.alloc_state = g->mainthread;
    return 1;
}
REIMPL_REPLACE(0x1407cead0, Lua_Install_File_Hooks);

// lauxlib luaL_setn: stores n in the table's "n" field. If the field is missing
// (not a number) or negative, the value goes into the weak registry table
// keyed by the table instead.
void luaL_setn(lua_State* L, int t, int n) {
    if (t > lua50::LUA_REGISTRYINDEX && t <= 0) t = lua_gettop(L) + t + 1;
    lua_pushlstring(L, str_n(), 1);
    lua_rawget(L, t);
    const int old = static_cast<int>(lua_tonumber(L, -1));
    const bool missing = old == 0 && lua_isnumber(L, -1) == 0;
    lua_settop(L, -2);
    if (!missing && old >= 0) {
        lua_pushlstring(L, str_n(), 1);
        lua_pushnumber(L, static_cast<lua50::lua_Number>(n));
        lua_rawset(L, t);
        return;
    }
    Lua_Push_Weak_Registry_Table(L);
    lua_pushvalue(L, t);
    lua_pushnumber(L, static_cast<lua50::lua_Number>(n));
    lua_rawset(L, -3);
    lua_settop(L, -2);
}
REIMPL_REPLACE(0x1407ceb90, luaL_setn);

// Loads the string s as a chunk (name s) and runs it through dochunk.
// Original name unknown (stock luaL_loadstring plus the dochunk step).
int dostring(lua_State* L, const char* s) {
    return dochunk(L, luaL_loadbuffer(L, s, std::strlen(s), s));
}
REIMPL_REPLACE(0x1407ced80, dostring);

// Petroglyph file hook open(hooks, filename, mode): stdin for a NULL name,
// else fopen. The LoadF is allocated through the hooks' allocator state and
// holds the FILE*. Returns NULL (and allocates nothing) when the open fails.
void* Lua_File_Open(lua50::LuaFileHooks* hooks, const char* filename, const char* mode) {
    void* f = filename == nullptr ? stdin : std::fopen(filename, mode);
    if (f == nullptr) return nullptr;
    LoadF* lf = nullptr;
    // A failed Lua allocation returns through longjmp, so reclaim the opened
    // file inside a nested recovery point before propagating the same status.
    const int status = luaD_rawrunprotected(hooks->alloc_state,
        +[](lua_State* L, void* result) {
            *static_cast<LoadF**>(result) = static_cast<LoadF*>(luaM_realloc(L, nullptr, 0, 0x208));
        }, &lf);
    if (status != 0) {
        if (f != stdin) std::fclose(static_cast<FILE*>(f));
        luaD_throw(hooks->alloc_state, status);
    }
    lf->f = f;
    return lf;
}
REIMPL_REPLACE(0x1407cedd0, Lua_File_Open);

}  // namespace leaf
