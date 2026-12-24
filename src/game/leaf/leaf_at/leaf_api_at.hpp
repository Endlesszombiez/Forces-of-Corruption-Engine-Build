#pragma once
// Leaf routines in group leaf_at. Object parameters are untyped; the
// definitions in leaf_at.cpp cast them to their own partial layout structs.
// Original names are unknown unless noted.
#include <cstdint>

namespace leaf {

// Stores *value at index `index` of the double vector at self (begin at +0,
// end at +8) when index is below the element count; otherwise does nothing.
void Store_Double_At_Checked(void* self, std::uint32_t index, const double* value);  // 0x1405c5d90

// TacticalSuperWeaponEventClass constructor (RTTI-confirmed vtable 0x1408a65f8).
void* Construct_Tactical_Super_Weapon_Event(void* self);  // 0x1405d6ba0

// TacticalBuildEventClass constructor (RTTI-confirmed vtable 0x1408a67b8).
void* Construct_Tactical_Build_Event(void* self);  // 0x1405d7740

// Calls 0x1406b2fb0(entry, arg) for the entry at index (clamped to the last
// entry) of the pointer vector at self, when the enabled byte at +0x30 is set
// and the vector is not empty; otherwise returns 0.
std::uint64_t Dispatch_Indexed_Entry(void* self, std::uint64_t arg, std::uint32_t excluded, std::uint32_t other_excluded);  // 0x1405d7ae0

// Returns the 8-byte entry at index of the vector at self (begin at +0x48,
// end at +0x50), or 0 when the signed index is out of range.
std::uint64_t Get_Qword_At_Or_Zero(void* self, std::int32_t index);  // 0x1405dd060

// Sets the flag at +0xe9 when the object at +0xa8 reports 1 (through
// 0x14039ae20); otherwise runs 0x1405ea190 and, when it returns true, 0x1405ea910.
std::uint8_t Update_Flag_E9(void* self);  // 0x1405e9ed0

// Calls 0x1405ec090 on 18 entries of 0x108 bytes below this+0x1290.
void Reset_Slot_Array(void* self);  // 0x1405ec050

// Constructor of TacticalAIManagerClass (RTTI-confirmed vtable 0x1408a8948).
void* Construct_Tactical_AI_Manager(void* self);  // 0x1405f4be0

// Constructor of DebugTreeItem (RTTI-confirmed vtable 0x1408a8a08).
void* Construct_Debug_Tree_Item(void* self);  // 0x1405f5e70

// Calls 0x1406006b0(element, a, b, 0) for every pointer in the vector at
// self (begin at +0x68, end at +0x70).
void Call_Each_Entry(void* self, std::int32_t a, std::uint64_t b);  // 0x1405f6c60

// Stores the pointer at index of the vector at self (begin +0x68, end +0x70)
// into *out (null when out of range), calls its virtual slot 0 when non-null,
// and returns out.
void** Get_Entry_Or_Null_Call_Slot0(void* self, void** out, std::uint32_t index);  // 0x1405f7040

// Inserts the key (value, 1) into the container at self+0xa8 and increments
// the int at +0x18 of the returned node when the insert reported no new entry.
void Increment_Keyed_Entry(void* self, std::uint64_t key);  // 0x1405f9f90

// Looks up self's sub object (+0xf0) through 0x1406887c0; when found, calls
// 0x14025a250 with the object at +0xd8 of 0x140264a30(sub), the found value
// and the int at +0xf8. Returns 0 when not found.
std::uint64_t Forward_Keyed_Lookup(void* self, std::int32_t arg);  // 0x1405fd250

// Population count of a 64-bit value (SWAR form).
std::int32_t Popcount64_Swar(std::uint64_t value);  // 0x140607ae0

// Resets the handle fields of the owner at self, releasing the owned objects
// at +0x20, +0x78, +0x10 and +0x80 through their virtual slot 1.
void Reset_Owner_Handles(void* self);  // 0x14060c950

// Constructor of AIBudgetClass::BudgetedCategoryStruct (RTTI-confirmed vtable
// 0x1408ac3a8); stores arg at +0x30.
void* Construct_Budgeted_Category(void* self, std::uint64_t arg);  // 0x140610a70

// Returns the float at +0x2c of the object returned by 0x140612bd0(self).
float Get_Float_2c_From_Helper(void* self, void* key);  // 0x140612f90

// Maps the type code from 0x1403956a0(owner+0x28) to 0xd or 0xf, otherwise
// returns 0xffffffff.
std::uint64_t Type_Code_Or_Minus_One(void* self);  // 0x14061d810

// Same mapping as Type_Code_Or_Minus_One, but returns 0 when unmapped.
std::uint64_t Type_Code_Or_Zero(void* self);  // 0x140640b30

// Returns false when the list at self+0x28 -> +0xc8 has mode 3 at +0x50 or
// holds key in its array at +0xa8 (count at +0xb0); returns true otherwise,
// including when the list pointer is null.
bool Key_Absent_From_Owner_List(void* self, std::uint64_t key);  // 0x140644280

}  // namespace leaf
