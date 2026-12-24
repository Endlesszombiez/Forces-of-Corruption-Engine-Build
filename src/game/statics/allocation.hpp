#pragma once
#include "game/statics/msvc_stl.hpp"

namespace statics {

// std::allocator<T>::allocate (sizeof(T) == ElementSize): too many elements
// throws bad_array_new_length (0x1400225f0); blocks of 4 KiB or more are
// over-allocated by 0x27 bytes, aligned to 32 and keep the real block
// pointer just before the returned pointer.
template <std::size_t ElementSize>
void* Allocate(void* /*allocator*/, std::uint64_t count) {
    if (count > ~std::uint64_t{0} / ElementSize) throw std::bad_array_new_length();
    return game_stl::Allocate_Bytes(count * ElementSize);
}

}  // namespace statics
