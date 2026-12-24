#pragma once
// Leaf group fw: entry points for the recovered routines. Object parameters are
// untyped void*; each definition casts them to the struct it touches.
#include <cstdint>

namespace leaf {
// 0x14027cf90: snaps a value to the step at +0xc, bounded by +0x2c / +0x30.
std::int32_t Snap_Value_To_Step(void* self, std::int32_t value);
// 0x14027d020: resets the object (0x14027d570) and sets the grid dimensions from the mode.
void Set_Grid_Dims_From_Mode(void* self);
// 0x14027d730: same as Set_Grid_Dims_From_Mode, and stores value at +0.
void Set_Grid_Dims_From_Mode_Value(void* self, std::uint32_t value);
// 0x14027f710: appends the pointer to the set at +0x1d8 unless it is present (data must be set).
void Add_Unique_Pointer_1d8(void* self, void* value);
// 0x14027f900: appends the pointer to the set at +0x290 unless it is present.
void Add_Unique_Pointer_290(void* self, void* value);
// 0x140291ee0: calls 0x1404b0dc0(sub-object at +0x360, value) for each eligible child.
void Forward_Value_To_Child_Objects(void* self, std::int32_t value);
// 0x140294840: delay loop of the count at +0x28.
std::uint32_t Crc_Enabled_Item_Values(void* self, std::uint32_t crc);
// 0x1402b5a30: calls 0x1403a51e0 for each node of the list at +0x48 and each global item.
void Notify_Global_Items_For_Nodes(void* self);
// 0x1402d1fe0: stores index into the int array at +0x88 where the entry matches.
void Set_Index_Of_Matching_Entries(void* self, void* entry, std::int32_t index);
}  // namespace leaf
