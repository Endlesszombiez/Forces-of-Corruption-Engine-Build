#pragma once
// Leaf routines in group leaf_ao that other recovered code calls directly.
// The object parameter is untyped; the definition casts it to its own partial
// layout struct (EntryListOwner in leaf_ao.cpp). Original name unknown.
#include <cstdint>

namespace leaf {

// True when the entry for key in the list of self exists, its flag at +0xe0 is
// zero, and its float at +0x138 compares equal to 1.0 (NaN also counts).
bool Entry_Float_Is_One(void* self, std::int32_t key);  // 0x1401c1e40

std::uint64_t Forward_Nine_To_1401cb500(std::uintptr_t a1, void* a2, std::uint32_t a3, void* a4, void* a5, std::uint32_t a6, std::uint8_t a7, std::uint8_t a8, std::uintptr_t a9); // 0x1401cb4e0

}  // namespace leaf
