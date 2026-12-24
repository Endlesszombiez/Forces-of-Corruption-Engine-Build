#include "game/crc32.hpp"
// CRC-32 (reflected 0xEDB88320) used for archive member lookup and name
// hashing. Logic recovered in Engine/src/crc32.cpp; addresses are FoC 64-bit.
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"

namespace game {
namespace {

struct Table {
    std::uint32_t values[256];
};

constexpr Table make_table() {
    Table result{};
    for (unsigned i = 0; i < 256; ++i) {
        auto word = static_cast<std::uint32_t>(i);
        for (unsigned bit = 0; bit < 8; ++bit) word = (word >> 1) ^ ((word & 1) ? 0xEDB88320u : 0);
        result.values[i] = word;
    }
    return result;
}

// Original0xa14d20 is writable; retain that property in shared native storage.
constinit auto kTable = make_table();

std::uint32_t step(std::uint32_t crc, unsigned byte) noexcept {
    return (crc >> 8) ^ kTable.values[(crc ^ byte) & 255];
}

}  // namespace

std::uint32_t* crc32_table() noexcept { return kTable.values; }

// The length is tested as signed; values with bit 31 set return the incoming
// CRC without touching data.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept {
    auto crc = ~previous;
    auto* data = static_cast<const unsigned char*>(source);
    if (static_cast<std::int32_t>(bytes) > 0)
        for (std::uint32_t i = 0; i < bytes; ++i) crc = step(crc, *data++);
    return ~crc;
}
REIMPL_REPLACE(0x140215a30, crc32_bytes);

// Processes positive signed word groups, then bytes & 3 (including that
// remainder for negative lengths).
std::uint32_t crc32_words(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept {
    auto crc = ~previous;
    auto* data = static_cast<const unsigned char*>(source);
    const auto groups = static_cast<std::int32_t>(bytes) / 4;
    for (std::int32_t i = 0; i < groups; ++i) {
        std::uint32_t word;
        std::memcpy(&word, data, 4);
        data += 4;
        crc = step(crc, word);
        crc = step(crc, word >> 8);
        crc = step(crc, word >> 16);
        crc = step(crc, word >> 24);
    }
    for (unsigned i = 0; i < (bytes & 3); ++i) crc = step(crc, *data++);
    return ~crc;
}
REIMPL_REPLACE(0x140215a70, crc32_words);

// qsort/bsearch comparator over archive member records: first u32 only.
int compare_archive_checksums(const void* left, const void* right) noexcept {
    std::uint32_t a, b;
    std::memcpy(&a, left, 4);
    std::memcpy(&b, right, 4);
    return a > b ? 1 : a < b ? -1 : 0;
}
REIMPL_REPLACE(0x140240540, compare_archive_checksums);

}  // namespace game
namespace leaf { std::uint32_t crc32_bytes_Entry(const void* source, std::uint32_t bytes, std::uint32_t previous) { return game::crc32_bytes(source, bytes, previous); } }  // 0x140215a30
