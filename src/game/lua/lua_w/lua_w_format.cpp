#include <cctype>
#include <cstring>
// lstrlib.c str_format (0x1407d3370). The format items are copied to a small
// C format ("%" + flags, width, precision and conversion) and handed to the
// game's sprintf (0x140048ec0). This build's str_format has no "no value"
// argument check, and %q quotes a string with \n, \", \\ and "\000" escapes.

#include "leaf_api_lua_w.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "lua_w_match.hpp"

#include "game/lua/lua50.hpp"
#include "game/lua/lua_api.hpp"

#include <cstddef>
#include <cstdint>

namespace {

using lua_w::Image_String;
using lua_w::LuaLBuffer;

// luaL_addchar on a luaL_Buffer (see lua_w_gsub.cpp).
void Add_Char(LuaLBuffer* b, char c) {
    if (b->p >= b->buffer + 0x200) leaf::luaL_prepbuffer(b);
    *b->p++ = c;
}

}  // namespace

namespace leaf {

int str_format(lua50::lua_State* L) {
    int arg = 1;
    std::size_t sfl = 0;
    const char* strfrmt = luaL_checklstring(L, arg, &sfl);
    const char* const strfrmt_end = strfrmt + sfl;
    LuaLBuffer b;
    luaL_buffinit(L, &b);
    while (strfrmt < strfrmt_end) {
        const unsigned char c = static_cast<unsigned char>(*strfrmt);
        if (c != '%') {
            Add_Char(&b, static_cast<char>(c));
            strfrmt += 1;
            continue;
        }
        const char* spec = strfrmt + 1;  // first character after '%'
        if (strfrmt[1] == '%') {  // "%%" gives one '%'
            Add_Char(&b, '%');
            strfrmt = spec + 1;
            continue;
        }
        if (std::isdigit(static_cast<int>(static_cast<unsigned char>(strfrmt[1]))) != 0 &&
            strfrmt[2] == '$') {  // isdigit: the Lua 4 "%1$" form is refused
            return luaL_error(L, "obsolete option (d$) to `format'");  // obsolete option (d$) to `format'
        }
        ++arg;
        // Flags: the original skips characters that strchr finds in "-+ #0".
        // strchr also reports the terminating NUL, so the loop runs on past it.
        const char* cur = spec;
        while (std::strchr("-+ #0", static_cast<int>(*cur)) != nullptr) {
            ++cur;
        }
        // Width: at most two digits.
        if (std::isdigit(static_cast<int>(static_cast<unsigned char>(*cur))) != 0) ++cur;
        if (std::isdigit(static_cast<int>(static_cast<unsigned char>(*cur))) != 0) ++cur;
        // Precision: '.' followed by at most two digits.
        bool hasPrecision = false;
        if (*cur == '.') {
            hasPrecision = true;
            const char* t = cur + 1;
            if (std::isdigit(static_cast<int>(static_cast<unsigned char>(cur[1]))) != 0) t = cur + 2;
            cur = t;
            if (std::isdigit(static_cast<int>(static_cast<unsigned char>(*cur))) != 0) ++cur;
        }
        if (std::isdigit(static_cast<int>(static_cast<unsigned char>(*cur))) != 0) {
            luaL_error(L, "invalid format (width or precision too long)");  // invalid format (width or precision too long)
        }
        if (static_cast<std::ptrdiff_t>(cur - spec) + 2 > 0x14) {
            luaL_error(L, "invalid format (too long)");  // invalid format (too long)
        }
        // form = '%' + the spec characters + the conversion character + NUL.
        char form[0x20];
        form[0] = '%';
        std::strncpy(form + 1, spec, static_cast<std::size_t>(cur - spec + 1));  // strncpy
        const unsigned char conv = static_cast<unsigned char>(*cur);
        form[cur - spec + 2] = '\0';
        char buff[512];  // the formatted item
        switch (conv) {
            case 'E':
            case 'G':
            case 'e':
            case 'f':
            case 'g': {
                const double v = luaL_checknumber(L, arg);
                leaf::Format_Narrow_Unbounded_Flagged_IY(buff, form, v);
                break;
            }
            default:
                return luaL_error(L, "invalid option to `format'");  // invalid option to `format'
            case 'X':
            case 'o':
            case 'u':
            case 'x': {
                const double v = luaL_checknumber(L, arg);
                leaf::Format_Narrow_Unbounded_Flagged_IY(buff, form, static_cast<long long>(v));
                break;
            }
            case 'c':
            case 'd':
            case 'i': {
                const double v = luaL_checknumber(L, arg);
                leaf::Format_Narrow_Unbounded_Flagged_IY(buff, form, static_cast<int>(v));
                break;
            }
            case 'q': {
                // %q: a quoted string, with NUL written as \000, and \n, " and \ escaped.
                std::size_t qlen = 0;
                const char* qs = luaL_checklstring(L, arg, &qlen);
                Add_Char(&b, '"');
                while (qlen != 0) {
                    --qlen;
                    const unsigned char ch = static_cast<unsigned char>(*qs);
                    if (ch == 0) {
                        luaL_addlstring(&b, "\\000", 4);  // "\000"
                    } else if (ch == '\n' || ch == '"' || ch == '\\') {
                        Add_Char(&b, '\\');
                        Add_Char(&b, static_cast<char>(ch));
                    } else {
                        Add_Char(&b, static_cast<char>(ch));
                    }
                    ++qs;
                }
                Add_Char(&b, '"');
                strfrmt = cur + 1;
                continue;
            }
            case 's': {
                std::size_t slen = 0;
                const char* sv = luaL_checklstring(L, arg, &slen);
                if (hasPrecision || slen < 100) {
                    leaf::Format_Narrow_Unbounded_Flagged_IY(buff, form, sv);
                    break;
                }
                // Long strings without a precision are appended whole.
                lua_pushvalue(L, arg);
                luaL_addvalue(&b);
                strfrmt = cur + 1;
                continue;
            }
        }
        std::size_t len = 0;  // strlen(buff), by the original's inline loop
        while (buff[len] != '\0') ++len;
        luaL_addlstring(&b, buff, len);
        strfrmt = cur + 1;
    }
    luaL_pushresult(&b);
    return 1;
}
REIMPL_REPLACE(0x1407d3370, str_format);

}  // namespace leaf
