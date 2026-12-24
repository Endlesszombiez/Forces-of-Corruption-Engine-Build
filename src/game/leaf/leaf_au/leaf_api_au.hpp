#pragma once
// Leaf routines in group leaf_au that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_au.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {
void* Construct_Planet_Perceptual_Evaluator(void*,void*);

void* Construct_Tactical_Perception_Grid(void* self); // 0x140653340


// Holder points to a pointer to a table of 24-byte rows. Returns the entry at
// `index` of the row selected by the int at +0xf8 of `object`, or null when
// either index is out of range.
void* Get_Indexed_Entry(void* holder_pointer, void* object, std::int32_t index);  // 0x1406887c0

}  // namespace leaf
