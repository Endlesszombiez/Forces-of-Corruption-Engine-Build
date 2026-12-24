#include "game/lua/lua_api.hpp"
#include "core/hook.hpp"

namespace leaf {
namespace {
struct Entry { const char* Name; lua50::lua_CFunction Function; };
}
int luaopen_string(lua50::lua_State* L) {
    static const Entry entries[] = {
        {"len", str_len},
        {"sub", str_sub},
        {"lower", str_lower},
        {"upper", str_upper},
        {"char", str_char},
        {"rep", str_rep},
        {"byte", str_byte},
        {"format", str_format},
        {"dump", str_dump},
        {"find", str_find},
        {"gfind", str_gmatch},
        {"gsub", str_gsub},
        {nullptr, nullptr}
    };
    luaL_openlib(L, "string", entries, 0);
    return 1;
}
REIMPL_REPLACE(0x1407d3c30, luaopen_string);

int luaopen_table(lua50::lua_State* L) {
    static const Entry entries[] = {
        {"concat", tconcat},
        {"foreach", foreach},
        {"foreachi", foreachi},
        {"getn", getn},
        {"setn", setn},
        {"sort", sort},
        {"insert", tinsert},
        {"remove", tremove},
        {nullptr, nullptr}
    };
    luaL_openlib(L, "table", entries, 0);
    return 1;
}
REIMPL_REPLACE(0x1407d1110, luaopen_table);

int luaopen_security(lua50::lua_State* L) {
    static const Entry entries[] = {
        {"crcstate", security_state_checksum},
        {"crc", security_value_checksum},
        {"dumpstrtable", Dump_String_Table},
        {"md5", security_md5},
        {nullptr, nullptr}
    };
    luaL_openlib(L, "security", entries, 0);
    return 1;
}
REIMPL_REPLACE(0x1407d2110, luaopen_security);

}
