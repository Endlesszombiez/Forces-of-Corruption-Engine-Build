#pragma once
// AnimationBits: 16-byte bit set used as the auxiliary storage of animation
// records (quantized +0x68/+0x78, raw +0x70/+0x80). Layout: signed bit count,
// an upper opaque dword the owners never touch, then a heap byte block of
// (bit_count + 7) / 8 bytes allocated with operator new.
#include <cstddef>
#include <cstdint>

struct AnimationBits {
    std::int32_t BitCount;      // +0x00
    std::uint32_t Reserved04;   // +0x04 preserved by every routine here
    std::uint8_t* Data;         // +0x08 operator new block, or null
};

static_assert(sizeof(AnimationBits) == 0x10);
static_assert(offsetof(AnimationBits, Data) == 0x08);

// Byte count for a bit count, with the original's signed rounding (bit_count + 7) >> 3.
inline std::int32_t animation_bits_byte_count(std::int32_t bit_count) noexcept {
    return (bit_count + 7) >> 3;
}

// 14020b740. Zeroes the byte block for
// `bit_count` bits and forgets any previous backing without releasing it.
AnimationBits* construct_animation_bits(AnimationBits* self, std::int32_t bit_count);

// 14020b7f0. Allocates a new block of the source's size and copies its bytes.
AnimationBits* copy_construct_animation_bits(AnimationBits* self, const AnimationBits* source);

// 14020b930. Reallocates to `bit_count` bits, zeroing the new block and
// copying the smaller of the old and new byte counts, then releases the old block.
AnimationBits* resize_animation_bits(AnimationBits* self, std::int32_t bit_count);

// 14020b8e0. Resizes to the source's bit count and copies the bytes.
AnimationBits* assign_animation_bits(AnimationBits* self, const AnimationBits* source);

// 14020b8b0. Releases the byte block (operator delete, unsized) and nulls the
// pointer. The bit count is kept, as in the original.
void clear_animation_auxiliary_storage(AnimationBits* self);

// 14020ba90. The byte block pointer.
void* animation_bits_data(const AnimationBits* self);

// 14020baa0. (bit_count + 7) >> 3.
std::int32_t animation_bits_bytes(const AnimationBits* self);
