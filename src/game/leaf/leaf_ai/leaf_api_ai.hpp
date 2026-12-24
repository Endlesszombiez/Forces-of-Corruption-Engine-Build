#pragma once
// Leaf routines in group leaf_ai that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ai.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Arms the timer state at +0x2e2 with `scale` (0.1 when zero). Returns false
// without writing when the state is already armed or busy, otherwise true.
bool Start_Scaled_Timer(void* self, float scale);  // 0x1404b7260

// True when `value` is one of the int32 entries of the array at +0x80 (count
// at +0x88).
bool Int_Array_Contains(void* self, std::int32_t value);  // 0x1405b0110

// Initializes the 0x40-byte object at self (a self-linked node is allocated
// and stored at +0x8). Returns self.
void* Init_Ring_Object(void* self);  // 0x140496730

// Frees every node of the list whose head pointer is at self->+0 and leaves
// the list empty (head self-linked, size at +8 zero).
void Clear_Node_List(void* self);  // 0x140285dc0

}  // namespace leaf
