#pragma once
// Leaf routines in group leaf_cz. Object parameters are untyped; the
// definitions in leaf_cz.cpp cast them to their own partial layout structs.
// Original names are unknown; the names here describe what each routine does.
#include <cstdint>

namespace leaf {

// 0x14006ed20: when the flag at +0x344 is set, maps id through 0x140055650
// (unless -1), stores it at +0x340 and +0x228, calls 0x14002b3d0(id) and then
// 0x14006deb0(self).
void Set_Id_And_Refresh(void* self, std::int32_t id);

// 0x14013edd0: releases the global object at 0x140a626b0 (virtual slot 1) and
// runs the four shutdown routines 0x140195730, 0x140195a70, 0x14017c2f0 and
// 0x140176430.
void Release_Global_Object_And_Shutdown();

// 0x1402d41b0: number of entries of the pointer array at +0x70 (count at
// +0x78, signed) whose int at +8 is 2 or 3; 0 when the count is not positive.
std::int32_t Count_Entries_Type_2_Or_3(void* self);

// 0x1403c2670: stores value at +0x48; also stores it at +0x44 when value == 1.0f.
void Set_Value_48_And_Mirror_44_If_One(void* self, float value);

// 0x1405f8370: replaces the reference at +0x58 with the result of
// 0x1406019f0(arg, +0x48), releasing the old one through vtable slot 1 and
// addressing the new one through vtable slot 0.
void Replace_Ref_58_With_Lookup(void* self, void* arg);

// 0x1406110b0: holder(self, key) value at +0x28 += value.
void Add_Float_28_To_Holder(void* self, void* key, float value);

// 0x1406110e0: holder value at +0x28 -= value and +0x2c += value.
void Move_Float_28_Down_And_2c_Up(void* self, void* key, float value);

// 0x140612ac0: for every entry of the list at +0x30, clears the pointer at
// entry +0x30 and sets the int at entry +0x40 to 1; then sets the flag at +0x74.
void Reset_Entries_And_Set_Flag_74(void* self);

// 0x140613570: sums the int at +0x1a8 of every third-level object reached from
// the list entries (entry +0x68..+0x70 -> +0x48 -> +0x68); 0 when the child at
// +0x78 has a non-zero int at +0x34.
std::int32_t Sum_Level3_Int_1a8_Over_Entries(void* self);

// 0x140613690: min(holder +0x3c + holder +0x38, holder +0x2c).
float Get_Min_Of_Sum_3c_38_And_2c(void* self, void* key);

// 0x1406136b0: when the flag at +0x84 is set, max(0, +0x88 - +0x8c); otherwise
// the float at +0x70 of the chain node two +0x28 hops from +0x78.
float Get_Clamped_Available_Or_Tail_70(void* self);

// 0x1406136f0: max(holder +0x30, 0); 0 when the holder is null.
float Get_Positive_Holder_30(void* self, void* key);

// 0x140613720: computes a clamped quotient from holder fields and value
// (with the value at +0x40); returns 0 when the truncated result is not
// positive, and returns the unscaled remainder when holder +0x30 <= 0.
float Compute_Clamped_Quotient(void* self, void* key, float value);

// 0x140613790: holder value at +0x28.
float Get_Holder_Value_28(void* self, void* key);

// 0x140614310: holder value at +0x40 += value.
void Add_Float_40_To_Holder(void* self, void* key, float value);

// 0x140614840: holder value at +0x2c -= min(holder +0x2c, value).
void Subtract_Min_From_Holder_2c(void* self, void* key, float value);

// 0x140614a70: when the flag at +0x84 is set, clears it, stores the dword at
// +0x88 into the float at +0x70 of the chain tail and tail-calls
// 0x14027f370(tail, old - +0x8c, true) (returns that result).
std::uint32_t Flush_Pending_Value_88(void* self);

// 0x140615b40: for every entry of the list at +0x30, entry +0x4c += value *
// entry +0x3c.
void Scale_Add_Float_4c_For_Entries(void* self, float value);

// 0x14061b380: zeroes the 16-byte records in [first, last) (the first
// argument is unused and passed in rcx by the caller).
void Zero_Range_16_Byte_Records(void* unused, void* first, void* last);

// 0x140630d60: returns the int at +8 of the child of the parent at +0x28, and
// when the delta is positive adds it to that int and returns the new value.
std::int32_t Add_Positive_Delta_To_Child_Int(void* self, std::int32_t delta);

// 0x1406147d0: adds the amount clamped to the available range (+0x88 - +0x8c)
// to +0x8c through 0x14027f370(tail, amount, false), then limits +0x8c to +0x88.
void Add_Clamped_Amount_8c(void* self, float value);

}  // namespace leaf
