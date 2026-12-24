#include "game/anim/animation_bits.hpp"

#include <cstring>
#include <new>

#include "core/hook.hpp"

namespace {

// Allocates a zeroed block of `bytes` (positive) bytes, as the original does
// with operator new followed by a memset.
std::uint8_t* allocate_zeroed(std::int32_t bytes) {
    auto* block = static_cast<std::uint8_t*>(::operator new(static_cast<std::size_t>(bytes)));
    std::memset(block, 0, static_cast<std::size_t>(bytes));
    return block;
}

}  // namespace

AnimationBits* construct_animation_bits(AnimationBits* self, std::int32_t bit_count) {
    // The previous backing is dropped without being released, as in the original.
    self->BitCount = 0;
    self->Data = nullptr;
    std::uint8_t* block = nullptr;
    const std::int32_t bytes = animation_bits_byte_count(bit_count);
    if (bytes > 0) block = allocate_zeroed(bytes);
    self->Data = block;
    self->BitCount = bit_count;
    return self;
}
REIMPL_REPLACE(0x14020b740, construct_animation_bits);

AnimationBits* copy_construct_animation_bits(AnimationBits* self, const AnimationBits* source) {
    const std::int32_t bytes = animation_bits_byte_count(source->BitCount);
    std::uint8_t* block = nullptr;
    if (bytes > 0) block = allocate_zeroed(bytes);
    self->BitCount = source->BitCount;
    self->Data = block;
    // The original copies the byte count even when it is zero, which is a no-op.
    if (bytes > 0) std::memcpy(block, source->Data, static_cast<std::size_t>(bytes));
    return self;
}
REIMPL_REPLACE(0x14020b7f0, copy_construct_animation_bits);

AnimationBits* resize_animation_bits(AnimationBits* self, std::int32_t bit_count) {
    const std::int32_t new_bytes = animation_bits_byte_count(bit_count);
    std::uint8_t* block = nullptr;
    if (new_bytes > 0) block = allocate_zeroed(new_bytes);
    if (self->Data != nullptr) {
        // Copies the smaller of the old and new byte counts, then releases the old block.
        std::int32_t copy = animation_bits_byte_count(self->BitCount);
        if (copy > new_bytes) copy = new_bytes;
        if (copy > 0) std::memcpy(block, self->Data, static_cast<std::size_t>(copy));
        ::operator delete(self->Data);
    }
    self->Data = block;
    self->BitCount = bit_count;
    return self;
}
REIMPL_REPLACE(0x14020b930, resize_animation_bits);

AnimationBits* assign_animation_bits(AnimationBits* self, const AnimationBits* source) {
    resize_animation_bits(self, source->BitCount);
    const std::int32_t bytes = animation_bits_byte_count(self->BitCount);
    if (bytes > 0) std::memcpy(self->Data, source->Data, static_cast<std::size_t>(bytes));
    return self;
}
REIMPL_REPLACE(0x14020b8e0, assign_animation_bits);

void clear_animation_auxiliary_storage(AnimationBits* self) {
    // The bit count stays; only the block is released.
    if (self->Data != nullptr) {
        ::operator delete(self->Data);
        self->Data = nullptr;
    }
}
REIMPL_REPLACE(0x14020b8b0, clear_animation_auxiliary_storage);

void* animation_bits_data(const AnimationBits* self) { return self->Data; }
REIMPL_REPLACE(0x14020ba90, animation_bits_data);

std::int32_t animation_bits_bytes(const AnimationBits* self) {
    return animation_bits_byte_count(self->BitCount);
}
REIMPL_REPLACE(0x14020baa0, animation_bits_bytes);
