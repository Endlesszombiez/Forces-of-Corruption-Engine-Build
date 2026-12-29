#pragma once
#include "game/foundation/memory.hpp"
#include <utility>

namespace engine::graphics {
// A spawn pass often reads many equal-sized DDS files in succession.
// Recycle only released allocations. No file contents, texture references,
// active read buffers or allocator changes survive the scope.
class Texture_Scratch final {
    static constexpr unsigned MiB = 1024 * 1024;
    struct Slot { void* data = nullptr; unsigned size = 0; };
    Slot small_block, large_block;
    inline static thread_local Texture_Scratch* current = nullptr;
    Texture_Scratch* previous = current;

    static Slot* Find(unsigned size) noexcept {
        if (!current || size < MiB || size > 24 * MiB) return nullptr;
        return size <= 8 * MiB ? &current->small_block : &current->large_block;
    }
public:
    Texture_Scratch() noexcept { current = this; }
    Texture_Scratch(const Texture_Scratch&) = delete;
    Texture_Scratch& operator=(const Texture_Scratch&) = delete;
    ~Texture_Scratch() {
        current = previous;
        foundation::Deallocate(small_block.data);
        foundation::Deallocate(large_block.data);
    }
    static void* Acquire(unsigned size) {
        if (auto* slot = Find(size); slot && slot->data && slot->size == size)
            return std::exchange(slot->data, nullptr);
        return foundation::Allocate(size);
    }
    static void Release(void* data, unsigned size) noexcept {
        if (!data) return;
        if (auto* slot = Find(size)) {
            // A nested read may already have returned a block to this slot.
            std::swap(data, slot->data);
            slot->size = size;
        }
        foundation::Deallocate(data);
    }
};
}
