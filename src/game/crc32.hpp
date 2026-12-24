#pragma once
#include <cstdint>
namespace game {
// One writable native copy of the original256-word reflected CRC table.
// Raw checksum steps and complemented block updates share this same storage.
std::uint32_t* crc32_table() noexcept;
std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;
std::uint32_t crc32_words(const void*,std::uint32_t,std::uint32_t) noexcept;
}
