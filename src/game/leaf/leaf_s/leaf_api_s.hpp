#pragma once
// Leaf routines in group leaf_s that other recovered code calls directly.
// Object parameters are untyped; each definition casts to its own partial
// layout struct (see leaf_s.cpp). Original names are unknown for all of them.
#include <cstdint>

namespace leaf {
void Notify_Child_If_Flag_38_Entry(void*,std::int32_t);

// Context at owner+0x298 with a 64-bit mask at +0x1648. True when `object` is
// listed for the context (0x1404c4e00), or when mask_in overlaps the context
// mask and mask_out does not, unless skip_object is listed for the context.
bool Mask_Pair_Filter(void* self, std::uint64_t mask_in, void* object, std::uint64_t mask_out,
                      void* skip_object);                                             // 0x14039f300

// Owner record of `object` (+0xb8) selects an entry of the owner registry; returns
// that entry's pointer at +0x68, or the element found by 0x140331cc0.
void* Find_Object_Owner_Target(void* unused_self, void* object);                      // 0x1403f8820

// True when `value` is one of the pointers in the list at owner+0x28 -> +0x110.
bool Owner_List_Contains_Pointer(void* self, void* value);                            // 0x140405500

// Ends cinematic mode on a CinematicClass-like object (debug string
// "CinematicClass::End_Cinematic_Mode").
void End_Cinematic_Mode(void* self);                                                  // 0x14049b5c0

// Stores `object` at owner+0x150 through 0x1404bb4a0 and calls 0x1404bdaa0 on
// success. Returns the success flag as 0 or 1.
std::uint32_t Set_Sub_150_Object_Value(void* self, void* object, void* value,
                                       std::int32_t index);                           // 0x1404bb420

// As Set_Sub_150_Object_Value, for the sub-object at owner+0x168.
bool Set_Sub_168_Object_Value(void* self, void* object, void* value,
                              std::int32_t index);                                    // 0x1404bb470

float Range_Fraction_Of_Global_Clamped(void* self);  // 0x1404914e0

void Resolve_Name_Unless_None(void* self);  // 0x1404c4ec0

}  // namespace leaf
namespace leaf {void Clear_Line_Elements_S(void* self);} // 0x14037f9d0

namespace leaf {bool Owner_Object_Index_Valid_S(void* self);}
