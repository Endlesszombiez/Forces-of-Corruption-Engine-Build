#pragma once
#include <cstdint>
// Leaf entry points of group fc. The definitions in leaf_fc_misc.cpp cast the
// untyped object parameter to their own layout structs. Original names are
// unknown; the names describe what each routine does.

namespace leaf {

// Under the thread guard, when the pointer at +0x470 is set, calls
// 0x14013e5c0 with the handle at +0xb8 and clears +0x470.
void Release_Pending_Handle_470(void* self);  // 0x140268ea0

}  // namespace leaf

namespace leaf_fc {
// Forward to the existing minimap render/vector-end cleanup implementation.
void Clear_Nonempty_Vector_Ends_Entry(void* self);  // 0x140268e30

// Owned entry points for scene-environment pointer and raw store operations.
void Store_Environment_Dwords_10_Entry(void* self, const std::uint32_t* values);
void Store_Environment_Dwords_28_Entry(void* self, std::int32_t index, const std::uint32_t* values);
void Store_Environment_Float_1c_Entry(void* self, std::int32_t index, float value);
void Store_Environment_Dwords_4c_Entry(void* self, const std::uint32_t* values);
void Read_Record_Dword_Pair_Entry(void* self, std::int32_t p2, std::uint32_t* out1, std::uint32_t* out2, std::int32_t index);
void* Record_Entry_Pointer_Entry(void* self, std::int32_t p2, std::int32_t index);
}  // namespace leaf_fc

namespace leaf_fc { void Set_Clamped_Fraction_A0_Entry(void* self, float value); } // 0x14026b000
