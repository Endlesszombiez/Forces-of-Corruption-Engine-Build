#pragma once
#include <cstdint>
#include <string_view>

namespace engine::updates {
inline constexpr wchar_t Release_Base[] =
    L"https://github.com/Endlesszombiez/Forces-of-Corruption-Engine-Build/releases/tag/";

// Match the three unsigned 16-bit Windows version fields. Zero is reserved
// for untagged builds and invalid network responses.
constexpr std::uint64_t Version(std::wstring_view tag) noexcept {
    if (!tag.starts_with(L'v')) return 0;
    tag.remove_prefix(1);
    std::uint64_t result = 0;
    for (int field = 0; field < 3; ++field) {
        if (field && !tag.starts_with(L'.')) return 0;
        if (field) tag.remove_prefix(1);
        const auto start = tag.size();
        unsigned value = 0;
        while (!tag.empty() && tag.front() >= L'0' && tag.front() <= L'9') {
            if (tag.size() != start && value == 0) return 0;
            value = value * 10 + (tag.front() - L'0');
            if (value > 65535) return 0;
            tag.remove_prefix(1);
        }
        if (tag.size() == start) return 0;
        result = (result << 16) | value;
    }
    return tag.empty() ? result : 0;
}

constexpr std::uint64_t Newer_Release(std::wstring_view location, std::uint64_t current) noexcept {
    if (!location.starts_with(Release_Base)) return 0;
    const auto remote = Version(location.substr(std::wstring_view(Release_Base).size()));
    return remote > current ? remote : 0;
}
}
