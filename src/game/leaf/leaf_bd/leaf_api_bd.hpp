#pragma once
// Leaf routines in group bd. Object parameters are untyped; the definitions in
// leaf_bd.cpp cast them to their own partial layout structs. Original names
// are unknown unless noted.
#include <cstdint>

namespace leaf {

// Initializes `count` 0x68-byte records starting at `first` (the first
// parameter is unused) and returns the address just past the last record.
void* Init_Record68_Array(void* unused, void* first, std::uint64_t count);  // 0x140425610

// Constructor of TacticalSpecialAbilityWithDummyTargetEventClass (event 57).
void* Construct_Tactical_Dummy_Target_Event(void* self);  // 0x140429320

// Distance from the object at +0x28 to its target, minus a threshold from the
// object at +0x298, clamped at zero.
float Excess_Distance_To_Target(void* self);  // 0x140429fb0

// Stores `frames` in the countdown arrays of the table at +0x1e8 of the object
// at +0x28, for ability ids 1..0x4c, and logs it through Debug_Printf.
void Set_Ability_Recharge_Countdown_Frames(void* self, std::int32_t ability, std::int32_t frames);  // 0x14042fa70

// Stores `value` at +0x90 of the sub object at +0xc0 of the second parameter
// (the first parameter is unused).
void Set_Sub_C0_Value_90(void* unused, void* self, std::uint32_t value);  // 0x1404355c0

// Constructor of PlaceBeaconEventClass (event 48).
void* Construct_Place_Beacon_Event(void* self);  // 0x1404362c0

// Constructor of SelectAllEventClass (event 37).
void* Construct_Select_All_Event(void* self);  // 0x140437f40

// Copies the std::string at the given index of a 0x30-byte-entry table into
// `out`, or writes an empty string when the index is 0x4d or more.
void* Copy_Entry_String_Or_Empty(void* table, void* out, std::uint32_t index);  // 0x14043ebc0

// Initializes a 0xa8-byte record (original name unknown); returns self.
void* Init_Record_A8(void* self);  // 0x140440d00

// True when the sub object at +0x210 of the object at +0x28 exists and has type 7.
bool Child_Sub210_Is_Type7(void* self);  // 0x140443cc0

// Searches the pointer-sized values at +0x288 (count at +0x290); returns true
// when `value` is not among them.
bool Value_Not_In_List(void* self, std::uint64_t value);  // 0x1404472e0

// Sets two floats and two flag bytes after 0x14044cad0 when the enable byte is set.
void Enable_Pair_And_Set(void* self, float value);  // 0x14044b2c0

// Assigns a wide string to the string at +0x28 (when it is short and not the
// same object) and stores a flag byte at +0x48.
void Assign_Name_And_Set_Flag(void* self, void* source, std::uint8_t flag);  // 0x14044d470

// Constructor of GameOptionsEventClass (event 39).
void* Construct_Game_Options_Event(void* self);  // 0x14044d530

// Returns the byte at +0xd0 of the global object at 0x140b306d0, or 0 when unset.
std::uint32_t Read_Global_Object_D0_Flag();  // 0x14044d840

// Tail-forwards (element, value) to 0x1405edab0 for the element at `index` of
// the table at +0x30; returns the array base with its low byte cleared when the
// element is null.
std::uint64_t Forward_Slot_Or_Null(void* self, std::int32_t index, std::uint64_t value);  // 0x140470700

// Walks a circular list at +0x10 and returns the value of the entry whose mask
// is a subset of `mask` and has the most bits set, or -1.
std::int32_t Find_Best_Mask_Value(void* self, std::uint32_t mask);  // 0x140477b00

}  // namespace leaf
