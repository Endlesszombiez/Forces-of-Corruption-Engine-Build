#pragma once
// Leaf routines in group leaf_x that other recovered code calls directly. The
// object parameters are untyped; each definition casts to its own partial
// layout struct (see leaf_x.cpp). The original names are unknown for all of
// them.
#include <cstdint>
#include <string>

namespace leaf {

// Returns the uint32 at owner+0x230, capped at 5.
std::uint32_t Count_230_Capped_At_5(void* owner);                                // 0x1404b7eb0

// Sets owner+0 from the name at owner+8: 0 for "None", else the handle that
// 0x1402d48e0 returns for the name.
void Lookup_Named_Handle_Unless_None(void* owner);                               // 0x1404c4f10

// Replaces the owned C string at owner+8 with a copy of source's text.
void Assign_Owned_Cstr_From_String(void* owner, const std::string* source);      // 0x1404c5490

// True when every non-null entry of the pointer list at object+0xc8 passes
// 0x1403a9760. The first argument is never read (it is rcx in the original).
bool All_Pointer_Items_Pass_Predicate(void* unused_rcx, void* object);           // 0x1404f4610

// Calls 0x14050c550 with value and tests bit 3 of its low byte or bit 15.
bool Result_Has_Flag_8_Or_15(void* owner, std::uint32_t value);                  // 0x14050b2a0

// Sets the defaults of a 0x50-byte record (fields +0x8 .. +0x48).
void Init_Record_3c_Defaults(void* owner);                                       // 0x1405528b0

// Resizes a vector of 8-byte float pairs to count, filling new pairs with (1, 1).
void Float2_Vector_Resize_Filled(void* owner, std::uint64_t count);              // 0x1405c5ef0

// Releases the handle at owner+0 through the global at 0x140b15418 and resets
// the record fields.
void Release_Handle_29(void* owner);                                             // 0x1405efe00

}  // namespace leaf

namespace leaf {
void Unregister_From_Registry_C_And_Clear_String(void* self); // 0x1404c4800
}

namespace leaf { bool Object_Category_Mask_Check_X(void* self, void* object); } // 0x140540140

namespace leaf {void Apply_Mask_When_Object_Matches_Entry(void* self,void* object);}
