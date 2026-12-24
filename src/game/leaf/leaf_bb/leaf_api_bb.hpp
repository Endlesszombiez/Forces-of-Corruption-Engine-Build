#pragma once
// Leaf routines in group leaf_bb that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_bb.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Returns 20 times the float from 0x140373b50 (called with the same this).
float Scale_Callee_Float_By_20(void* self);  // 0x140373b10

// Frees the two static buffers (operator delete, or HeapFree when bit 31 of
// their flag is set) and clears their pointers and counts.
void Release_Two_Static_Buffers();  // 0x140378ac0

// Calls 0x1404c4ec0 on each entry of the first static list and 0x1404c4e30
// on each entry of the second.
void Call_Entries_Of_Two_Lists();  // 0x140378dd0

// Returns the object in the manager's name list (at this+0x18) whose name
// case-insensitively equals name, or null.
void* Find_Named_Object_In_Manager(void* self, const char* name);  // 0x14037bd90

// Returns the C string of the std::string stored at +0x18 of self.
const char* Get_Name_CStr(void* self);  // 0x14037bf40

// Steps the wrapping index at +0x118 (count at +0x11c, mode flag at +0x120)
// when enabled, then tail-calls 0x14037f6f0 with self.
void Step_Cycle_Index(void* self);  // 0x140380110

// Ratio (state of the object at +0x20, global manager counter, and the ints
// at +0x58, +0x5c, +0x68), or 0.0 / 1.0 for the special cases.
float Fraction_Of_Counter(void* self);  // 0x140385c00

// Byte-flag gate on the object at +0x333, +0x336, +0x3a0 and the child at
// +0xc0; true when all tests pass.
bool Check_Byte_Flags_And_Child(void* self);  // 0x14038e360

// Mask test on the object at +0x298 and the pointers at +0x150, with flags
// at +0x3a2 and +0x387.
bool Test_Mask_And_Flags(void* self, std::uint64_t mask);  // 0x140395c10

// Forwards the object returned by virtual slot 0x228 of the global manager at
// 0x140b15418 to 0x140426140 (with self) when it is non-null.
std::int64_t Forward_Manager_Target_To_Tail(void* self);  // 0x140397260

// Float at +0x1d6c of the object at +0x298 when gated by its flag, or the
// result of 0x1403722a0 when the manager's mode is 1.
float Manager_Gated_Value(void* self);  // 0x1403979d0

// Copies the three ints at +0x78..+0x80 to out, then replaces them with the
// position of the "HP_trac_bone" link when the link's lookup succeeds.
void Read_Link_Bone_Position(void* self, std::uint32_t* out);  // 0x140397b60

// True when any child of the array at +0x278 reports slot 0xb0 non-zero, or
// the object at +0x298 has its flags set.
bool Any_Child_Or_Owner_Flag(void* self);  // 0x14039ac80

// Returns 1 when the object at +0x100 has a non-zero int at +0x2cc; otherwise
// the byte at +0x28e of the object at +0xa8 (0 when that object is null).
std::uint32_t Owner_Flag_Or_Zero(void* self);  // 0x14039ad10

// Recent sensor-jamming state on linked component +0xf0; false when absent.
bool Link_Ratio_Check(void* self);  // 0x14039b2f0

// Calls 0x14037d0d0 on the object at +0x100 (plus 8), then tail-calls
// 0x140501860 with the result of virtual slot 2 (argument 0x3d) when valid.
void Forward_Child_Then_Slot(void* self);  // 0x14039fc40

// Tail-calls 0x14037a8d0 with the object at +0x2b0's child at +0xf8 when the
// flags allow it; returns its rax.
std::uint64_t Forward_Object_Tail(void* self);  // 0x1403a56b0

// Stores a float into the object at +0x100 at offset +0x8c when non-null.
void Set_Float_8c_Of_Child(void* self, float value);  // 0x1403a7b90

// Copies three uint32 values to the object at +0x1a8 (offsets +0x18..+0x20).
void Copy_Vec3_To_Child_18(void* self, const std::uint32_t* src);  // 0x1403a8b40

// Copies three uint32 values to +0x48..+0x50, then stores c at +0x54 and d at +0x58.
void Set_Event_Fields_48(void* self, const std::uint32_t* src, std::uint32_t c, std::uint8_t d);  // 0x1403ad330

}  // namespace leaf
