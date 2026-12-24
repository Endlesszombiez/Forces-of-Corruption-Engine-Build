// Differential self-test of the Lua 5.0 compiler (llex, lparser, lcode).
// reimpl.ini "selftest=lua_compile" compiles every script listed in
// reimpl_selftest_lua\list.txt beside the executable (extracted from the
// game's archives by tools/extract_lua_scripts.py) in a fresh lua_State and
// writes each resulting function prototype to reimpl_selftest_lua_compile.txt.
// Run it once with the replacements and once with every src/game/lua
// registration disabled; the two files must be identical.
//
// lua_open, luaL_loadbuffer and lua_close are called at their original
// addresses, so the disable= lines decide which compiler runs.
#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

namespace {

using lua50::Proto;
using lua50::TObject;
using lua50::TString;

void dump_string(FILE* out, TString* ts) {
    if (ts == nullptr) {
        std::fprintf(out, "<null>");
        return;
    }
    const char* s = lua50::getstr(ts);
    std::fputc('"', out);
    for (std::size_t i = 0; i < ts->len; ++i) {
        const auto c = static_cast<unsigned char>(s[i]);
        if (c < 0x20 || c >= 0x7f || c == '"' || c == '\\')
            std::fprintf(out, "\\x%02x", c);
        else
            std::fputc(c, out);
    }
    std::fputc('"', out);
}

void dump_proto(FILE* out, Proto* f, const std::string& path) {
    std::fprintf(out, "proto %s line %d params %u vararg %u stack %u nups %u\n", path.c_str(), f->lineDefined,
                 f->numparams, f->is_vararg, f->maxstacksize, f->nups);
    std::fprintf(out, " code %d:", f->sizecode);
    for (int i = 0; i < f->sizecode; ++i) std::fprintf(out, " %08x", f->code[i]);
    std::fprintf(out, "\n k %d:", f->sizek);
    for (int i = 0; i < f->sizek; ++i) {
        const TObject& o = f->k[i];
        std::fputc(' ', out);
        if (o.tt == lua50::LUA_TNUMBER)
            std::fprintf(out, "%a", o.value.n);
        else if (o.tt == lua50::LUA_TSTRING)
            dump_string(out, reinterpret_cast<TString*>(o.value.gc));
        else
            std::fprintf(out, "t%d", o.tt);
    }
    std::fprintf(out, "\n lines %d:", f->sizelineinfo);
    for (int i = 0; i < f->sizelineinfo; ++i) std::fprintf(out, " %d", f->lineinfo[i]);
    std::fprintf(out, "\n locals %d:", f->sizelocvars);
    for (int i = 0; i < f->sizelocvars; ++i) {
        std::fputc(' ', out);
        dump_string(out, f->locvars[i].varname);
        std::fprintf(out, "@%d-%d", f->locvars[i].startpc, f->locvars[i].endpc);
    }
    std::fprintf(out, "\n upvalues %d:", f->sizeupvalues);
    for (int i = 0; i < f->sizeupvalues; ++i) {
        std::fputc(' ', out);
        dump_string(out, f->upvalues[i]);
    }
    std::fprintf(out, "\n");
    for (int i = 0; i < f->sizep; ++i) dump_proto(out, f->p[i], path + "." + std::to_string(i));
}

std::vector<char> read_file(const std::wstring& path) {
    std::vector<char> data;
    FILE* f = _wfopen(path.c_str(), L"rb");
    if (f == nullptr) return data;
    char buffer[0x4000];
    std::size_t n;
    while ((n = std::fread(buffer, 1, sizeof buffer, f)) != 0) data.insert(data.end(), buffer, buffer + n);
    std::fclose(f);
    return data;
}

void run_lua_compile_selftest() {
    FILE* out = _wfopen(reimpl::game_path(L"reimpl_selftest_lua_compile.txt").c_str(), L"w");
    if (out == nullptr) return;
    FILE* list = _wfopen(reimpl::game_path(L"reimpl_selftest_lua\\list.txt").c_str(), L"r");
    if (list == nullptr) {
        std::fprintf(out, "# missing reimpl_selftest_lua\\list.txt\n");
        std::fclose(out);
        return;
    }
    using Open = lua50::lua_State* (*)();
    using Close = void (*)(lua50::lua_State*);
    using Load = int (*)(lua50::lua_State*, const char*, std::size_t, const char*);
    const auto open = reimpl::original<Open>(0x1407b8930);
    const auto close = reimpl::original<Close>(0x1407b8890);
    const auto load = reimpl::original<Load>(0x1407ce5b0);
    char line[0x200];
    while (std::fgets(line, sizeof line, list) != nullptr) {
        std::string entry(line);
        while (!entry.empty() && (entry.back() == '\n' || entry.back() == '\r')) entry.pop_back();
        const auto tab = entry.find('\t');
        if (tab == std::string::npos) continue;
        const std::string file = entry.substr(0, tab);
        const std::string name = entry.substr(tab + 1);
        const auto data = read_file(reimpl::game_path((L"reimpl_selftest_lua\\" + std::wstring(file.begin(), file.end())).c_str()));
        lua50::lua_State* L = open();
        const std::string chunk = "@" + name;
        const int status = load(L, data.data(), data.size(), chunk.c_str());
        std::fprintf(out, "script %s status %d\n", name.c_str(), status);
        const TObject* top = L->top - 1;
        if (status == 0) {
            auto* closure = reinterpret_cast<lua50::LClosure*>(top->value.gc);
            dump_proto(out, closure->p, "f");
        } else if (top->tt == lua50::LUA_TSTRING) {
            std::fprintf(out, " error ");
            dump_string(out, reinterpret_cast<TString*>(top->value.gc));
            std::fprintf(out, "\n");
        }
        close(L);
        std::fflush(out);
    }
    std::fclose(list);
    std::fclose(out);
}

}  // namespace

REIMPL_SELFTEST("lua_compile", run_lua_compile_selftest);

// Replacement-only behavior checks for the owned text/table/callback migration.
// Unlike lua_compile, this deliberately calls recovered APIs by name; do not
// interpret a disable_all run as an original-only differential control.
#include "game/lua/lua_api.hpp"
#include <cstring>

namespace {
void run_lua_owned_runtime_selftest() {
    FILE* out = _wfopen(reimpl::game_path(L"reimpl_selftest_lua_owned_runtime.txt").c_str(), L"w");
    if (!out) return;
    auto* L = leaf::lua_open();
    if (!L) {
        std::fputs("FAIL: lua_open\n", out);
        std::fclose(out);
        return;
    }
    leaf::luaopen_base(L);
    leaf::lua_settop(L, 0);
    const auto bind = [L](const char* name, lua50::lua_CFunction fn) {
        leaf::lua_pushstring(L, name);
        leaf::lua_pushcclosure(L, fn, 0);
        leaf::lua_settable(L, lua50::LUA_GLOBALSINDEX);
    };
    bind("owned_gmatch", &leaf::str_gmatch);
    bind("owned_dump", &leaf::str_dump);
    bind("owned_sub", &leaf::str_sub);
    constexpr char script[] = R"lua(
local a,b = 2,3
assert(a < b and a <= a and b > a and b >= b and a ~= b and a == a)
assert(tostring(12.5) == "12.5" and tonumber("ff",16) == 255)
local mt = {__index=function(t,k) return k end,
            __tostring=function(t) return "owned-object" end,
            __add=function(x,y) return 42 end,
            __eq=function(x,y) return true end}
local x,y = setmetatable({},mt),setmetatable({},mt)
assert(getmetatable({}) == nil, "empty metatable")
assert(getmetatable(x) == mt, "getmetatable identity")
assert(x.missing == "missing", "__index")
assert(tostring(x) == "owned-object", "__tostring")
local protected = setmetatable({}, {__metatable="locked"})
assert(getmetatable(protected) == "locked", "protected metatable")
assert(not pcall(function() setmetatable(protected,{}) end), "metatable protection")
assert(x+y == 42 and x == y)
local wrapped = coroutine.wrap(function() coroutine.yield(11); return 13 end)
assert(wrapped() == 11 and wrapped() == 13)
local it = owned_gmatch("ab12cd34","(%a+)(%d+)")
local s,n = it()
assert(s == "ab" and n == "12")
s,n = it()
assert(s == "cd" and n == "34" and it() == nil)
local binary = owned_dump(function(v) return v+2 end)
assert(owned_sub(binary,1,4) == "\27Lup")
local loaded = assert(loadstring(binary))
assert(loaded(40) == 42)
local ok,err = pcall(function() return tonumber({},2) end)
assert(not ok and type(err) == "string")
return "owned-runtime-ok"
)lua";
    int status = leaf::luaL_loadbuffer(L, script, sizeof(script)-1, "@owned-runtime");
    if (!status) status = leaf::lua_pcall(L, 0, 1, 0);
    const char* result = leaf::lua_tostring(L, -1);
    const bool pass = status == 0 && result && std::strcmp(result, "owned-runtime-ok") == 0;
    std::fprintf(out, "%s: status=%d result=%s\n", pass ? "PASS" : "FAIL", status, result ? result : "<non-string>");
    leaf::lua_close(L);
    std::fclose(out);
}
}  // namespace
REIMPL_SELFTEST("lua_owned_runtime", run_lua_owned_runtime_selftest);
