#pragma once
// Leaf group fz: entry points for the recovered routines. Object parameters are
// untyped void*; each definition casts them to the struct it touches.
#include <cstdint>

namespace leaf {
// 0x14041b6c0: counts the 0x68-byte entries whose dword at +0x48 has bit 3 set.
std::uint32_t Count_Flagged_Entries(void* self);
// 0x140422150: stream step on the object and its subobject at +0x10; returns the AND of the results.
std::uint8_t Process_Object_With_Subobject(void* self, void* stream);
// 0x140429e60: fills the table of up to 0x7f entries at +0x50 from a list and stores the arguments.
void Fill_Entry_Table_From_List(void* self, void* source, std::uint32_t arg3, std::int32_t kind,
                                const std::uint32_t* triple, std::uint32_t last);
// 0x140470d20: destroys the 0x1298-byte entries of the array at +0x30 and clears the name when the flag is 1.
void Release_Entry_Array(void* self);
// 0x1404809d0: destroys the payloads of the node list at +0x28 and clears the name at +8.
void Drain_Node_List(void* self);
// 0x140482370: resets the default lightning parameters.
void Reset_Lightning_Default_Params(void* self);
// 0x140497460: replaces the id at +0x2c with the one at +0x50 of the target in both lists.
void Replace_Id_In_Lists(void* self, void* from, void* to);
// 0x1404b0310: sets a float on the child of the element that matches the global lookup.
void Set_Float_On_Matching_Child(void* self, float value);
// 0x1404b0d20: forwards two values and a byte to the child of the element that matches the global.
void Dispatch_To_Matching_Child(void* self, std::uintptr_t arg2, std::uintptr_t arg3, std::uint8_t flag);
// 0x1404c1830: updates the flag arrays of self and other (other may be null).
void Update_Flag_Arrays(void* self, void* other);
// 0x1404c6780: copies the 0x30-byte named records [first, last) to dest; returns the end of dest.
void* Copy_Named_Records_Return_End(void* unused, const void* first, const void* last, void* dest);
// 0x1404c6830: the same record copy as Copy_Named_Records_Return_End, without a result.
void Copy_Named_Records(void* unused, const void* first, const void* last, void* dest);
}  // namespace leaf
