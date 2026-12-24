#pragma once
// String helpers over the game's MSVC std::string / std::wstring layout.
#include <cstdint>
#include <string>

namespace foundation {

// Lexicographic UTF-16 unit comparison: true when `left` sorts before `right`.
// Returns a 32-bit 0/1 (the original leaves a 32-bit value in eax).
std::uint32_t string16_less(const std::wstring& left, const std::wstring& right);

// Entries carry a std::wstring key at +0x08. Compare two entries by key.
std::uint32_t string16_entry_less(const void* left, const void* right);
std::uint32_t string16_entry_greater(const void* left, const void* right);

// Converts each byte with the CRT toupper (through the original routine).
void uppercase_string8(std::string& text);

}  // namespace foundation

namespace foundation {std::int32_t find_text_match(void*,void*,std::uint8_t,std::uint8_t);}
