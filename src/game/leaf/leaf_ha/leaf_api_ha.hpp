#pragma once
#include <cstdint>

// Leaf routines from group ha that other groups call directly.
namespace leaf {
void Clear_String_Node_List_48(void* self); // 0x1402613f0: clears a list of 0x48-byte nodes owned by self (head at +0).
}  // namespace leaf
