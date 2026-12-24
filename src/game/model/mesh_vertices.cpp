// General vertex record helpers. The general record is 0x90 bytes; the first
// 0x50 bytes are position and normal data, followed by floats that default to 1.0.
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"

namespace model {
namespace {

void set_dword(void* base, std::size_t offset, std::uint32_t value) noexcept {
    std::memcpy(static_cast<unsigned char*>(base) + offset, &value, sizeof(value));
}

std::uint32_t get_dword(const void* base, std::size_t offset) noexcept {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, sizeof(value));
    return value;
}

constexpr std::uint32_t kOne = 0x3f800000;  // 1.0f

}  // namespace

// 1401abd30: zeroes the general record and sets the 1.0 defaults. Only the
// layout is recovered; the fields keep the original byte offsets.
void initialize_general_vertex(void* general) noexcept {
    for (std::size_t offset = 0; offset < 0x50; offset += 4) set_dword(general, offset, 0);
    for (std::size_t offset = 0x50; offset <= 0x68; offset += 4) set_dword(general, offset, kOne);
    set_dword(general, 0x6c, kOne);
    set_dword(general, 0x70, 0);
    set_dword(general, 0x74, 0);
    set_dword(general, 0x78, 0);
    set_dword(general, 0x7c, 0);
    set_dword(general, 0x80, kOne);
    set_dword(general, 0x84, 0);
    set_dword(general, 0x88, 0);
    set_dword(general, 0x8c, 0);
}
REIMPL_REPLACE(0x1401abd30, model::initialize_general_vertex);

// 1401abdc0: converts a 0x80-byte legacy vertex into a general record. The
// legacy record's dwords 0x18..0x1f become general dwords 0x1c..0x23. The
// original's copy also writes the 1.0 defaults at 0x50..0x6f.
void upgrade_legacy_vertex(void* general, const void* legacy) noexcept {
    for (std::size_t offset = 0; offset < 0x50; offset += 4)
        set_dword(general, offset, get_dword(legacy, offset));
    for (std::size_t offset = 0x50; offset < 0x70; offset += 4) set_dword(general, offset, kOne);
    for (std::size_t offset = 0; offset < 0x20; offset += 4)
        set_dword(general, 0x70 + offset, get_dword(legacy, 0x60 + offset));
}
REIMPL_REPLACE(0x1401abdc0, model::upgrade_legacy_vertex);

}  // namespace model
