#pragma once
// Leaf routines in group leaf_ar that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ar.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// First matching int32 in count +0x16a8 / values +0x16b0; -1 when absent.
std::int32_t Find_Int_Index(void* self, std::int32_t value); // 0x1402c7990

// Stores native display dimensions and floating ratio; zero height retains IEEE division.
void Set_Display_Dimensions_AR(void*, std::int32_t width, std::int32_t height);

// Counts the entries of the object's first list (count +0x160) and second list
// (count +0x178) whose element has the given key at +0x298. Original name unknown.
std::int32_t Count_Entries_With_Key(void* self, std::uintptr_t key);  // 0x1404b8170

// Returns false when the flag byte at +0x20 is 1. Otherwise calls
// 0x14037b580(self, 6, key, 0, 0, 1); when out is non-null it also stores
// (0x14037bf50(self, 6, key) == 0) into *out. Returns whether the first call
// returned a positive value. Original name unknown.
bool Query_Count_With_Out_Flag(void* self, std::uint64_t key, bool* out);  // 0x14037ccf0

// Ignores its first (rcx) argument. Returns true when some element of the list
// at owner+0xc8 is accepted by 0x14038e480 (returns exactly 1). Original name
// unknown.
bool Any_Entry_Accepts_Object(void* unused, void* owner);  // 0x1404f3930

}  // namespace leaf
