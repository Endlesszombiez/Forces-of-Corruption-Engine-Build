#include "game/foundation/string_helpers.hpp"

#include <algorithm>

#include "core/hook.hpp"

namespace foundation {
namespace {

// Entry layout: the std::wstring key sits at +0x08.
const std::wstring& KeyOf(const void* entry) {
    return *reinterpret_cast<const std::wstring*>(static_cast<const unsigned char*>(entry) + 8);
}

}  // namespace

std::uint32_t string16_less(const std::wstring& left, const std::wstring& right) {
    const std::size_t count = std::min(left.size(), right.size());
    for (std::size_t i = 0; i < count; ++i) {
        if (left[i] != right[i]) return left[i] < right[i] ? 1u : 0u;
    }
    return left.size() < right.size() ? 1u : 0u;
}
REIMPL_REPLACE(0x140086460, foundation::string16_less);

std::uint32_t string16_entry_less(const void* left, const void* right) {
    return string16_less(KeyOf(left), KeyOf(right));
}
REIMPL_REPLACE(0x14010c050, foundation::string16_entry_less);

std::uint32_t string16_entry_greater(const void* left, const void* right) {
    return string16_less(KeyOf(right), KeyOf(left));
}
REIMPL_REPLACE(0x14010c1d0, foundation::string16_entry_greater);

void uppercase_string8(std::string& text) {
    // The original calls the CRT toupper (0x140785dc4) per byte and stores the low byte.
    for (char& c : text) {
        c = static_cast<char>(reimpl::call<int>(0x140785dc4, static_cast<int>(c)));
    }
}
REIMPL_REPLACE(0x140200ba0, foundation::uppercase_string8);

}  // namespace foundation
