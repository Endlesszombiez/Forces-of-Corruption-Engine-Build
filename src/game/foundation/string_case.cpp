#include "string_case.hpp"
#include "core/hook.hpp"
#include <string.h>
#include <stdlib.h>
#include <cerrno>
#include <climits>
#include <ctype.h>
#include <wchar.h>

namespace foundation {
std::int32_t Compare_Case_Insensitive(const char* left, const char* right) {
    return ::_stricmp(left, right);
}

std::int32_t Compare_Case_Insensitive_Bounded(
    const char* left, const char* right, std::size_t count) {
    // The original validates pointers and this limit even when count is zero.
    // Keep validation independent of the host CRT version.
    if (!left || !right || count > INT_MAX) {
        errno = EINVAL;
        ::_invalid_parameter_noinfo();
        return INT_MAX;
    }
    return ::_strnicmp(left, right, count);
}

char* Uppercase(char* text) {
    return ::_strupr(text);
}
char* Lowercase(char* text) {
    return ::_strlwr(text);
}
std::int32_t Lowercase_Character(std::int32_t value) {
    return (::tolower)(value);
}
char* Find_Substring(const char* text, const char* pattern) {
    return const_cast<char*>(::strstr(text, pattern));
}
}  // namespace foundation

REIMPL_REPLACE(0x140775fec, foundation::Compare_Case_Insensitive);
REIMPL_REPLACE(0x140780aac, foundation::Compare_Case_Insensitive_Bounded);
REIMPL_REPLACE(0x14077fe18, foundation::Uppercase);
REIMPL_REPLACE(0x14078231c, foundation::Lowercase);
REIMPL_REPLACE(0x140785d98, foundation::Lowercase_Character);
REIMPL_REPLACE(0x14076c698, foundation::Find_Substring);

namespace foundation {wchar_t* Uppercase_Wide(wchar_t* text){return ::_wcsupr(text);}}
REIMPL_REPLACE(0x140781c2c, foundation::Uppercase_Wide);
