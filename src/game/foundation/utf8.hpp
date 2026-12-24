#pragma once
#include <windows.h>
#include <string>
#include <string_view>

namespace foundation {
// Recovered200870 conversion: CP_UTF8,flags0,explicit byte length,no terminator.
inline std::wstring UTF8_To_Wide(std::string_view source) {
    if (source.empty()) return {};
    const int bytes=static_cast<int>(source.size());
    const int count=MultiByteToWideChar(CP_UTF8,0,source.data(),bytes,nullptr,0);
    if (!count) return {};
    std::wstring wide(static_cast<std::size_t>(count),L'\0');
    MultiByteToWideChar(CP_UTF8,0,source.data(),bytes,wide.data(),count);
    return wide;
}
}  // namespace foundation
