#pragma once
// Leaf routines in group leaf_w that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_w.cpp). Original names are unknown unless noted.
#include <cstdint>

namespace leaf {

bool Owner_Entity_Field_Check(void* self, void* owner, void* entity);  // 0x14048e070

// Returns the pointer at +0x58 of the record at owner->+0x28->+0x110, or null
// when that record is missing (the owner's +0x28 object is not null-checked).
void* Owner_Ext110_Ptr_58_Or_Null(void* self);  // 0x140404be0

// Sets the ability recharge countdown for `index` (1..76) to
// (int)((float)global_int * seconds) in both countdown arrays, then logs the
// original debug line (a no-op in retail builds). Returns without effect for
// an out-of-range index, a negative `seconds`, or a missing sub-object.
void Set_Ability_Recharge_Countdown(void* self, std::int32_t index, float seconds);  // 0x14042fae0

// Applies a pending scaled duration to the timer at self: stores `value`
// (divided by a global scale, or scaled by a virtual speed query) into +0x14
// and +0x18 and clears the pending flag at +0x20.
void Timer_Apply_Pending_Scaled_Value(void* self, float value);  // 0x14044b6f0

// Public facade for the existing owned 0x1404ad9a0 lookup predicate.
bool Global_Lookup_Flag_And_Positive_Entry(void* self, std::uint64_t key);

bool Entry_Absent_Or_Sub_Flag_Set_W(void* self); // 0x1404ada70

}  // namespace leaf

namespace leaf {bool Pointer_List_Does_Not_Contain_W(void*,void*);}
