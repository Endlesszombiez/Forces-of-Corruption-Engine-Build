#pragma once
#include <cstddef>
#include <cstdint>
namespace foundation {
// These use this engine's native CRT locale and invalid-parameter services.
std::int32_t Compare_Case_Insensitive(const char* left,const char* right);
std::int32_t Compare_Case_Insensitive_Bounded(const char* left,const char* right,std::size_t count);
char* Uppercase(char* text);
char* Lowercase(char* text);
// Byte-exact first substring match; original CRT returns a mutable pointer.
char* Find_Substring(const char* text,const char* pattern);
// Preserve the signed int argument and native CRT locale/EOF semantics.
std::int32_t Lowercase_Character(std::int32_t value);
}

namespace foundation {wchar_t* Uppercase_Wide(wchar_t* text);}
