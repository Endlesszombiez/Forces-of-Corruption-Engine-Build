#pragma once

// Entry points of the leaf group jp routines (see leaf_jp.cpp). Object parameters are
// untyped; the definitions cast them to their own layouts. The address of each original
// routine is in the comment.

#include <cstdint>

namespace leaf {

// 0x14001e680: copy constructor of a narrow game string; returns the destination.
void* Copy_String_Construct(void* self, const void* source);

// 0x14001f160: deleting destructor of a 0x28-byte record (string at +0x08); array form when
// flags bit 1 is set (count stored before the first element).
void* Destroy_Record28_Vector(void* object, std::uint32_t flags);

// 0x1400583d0: deleting destructor of a 0x70-byte record (wide string at +0x08, narrow at +0x28).
void* Destroy_Record70_Vector(void* object, std::uint32_t flags);

// 0x14007bdf0: deleting destructor of a 0x108-byte GameEntryStruct (six wide strings).
void* Destroy_GameEntry_Vector(void* object, std::uint32_t flags);

// 0x1400ccf10: deleting destructor of a 0x120-byte object (two narrow strings, a FileClass, one more).
void* Destroy_Object_120(void* object, std::uint32_t flags);

// 0x1400f4ea0: copy constructor of a 0x58-byte record (wide string, value fields, two Float4s).
void* Copy_Record58(void* dest, const void* source);

// 0x14016ef40: copy constructor of a 0xac-byte record (std::vector<double> plus fields).
void* Copy_Double_Vector_Record(void* dest, const void* source);

// 0x14013bbd0: writes chunk 0x900 of the owner (nested chunks 0x800 and 2) to the writer.
bool Save_Chunk_900(void* owner, void* writer);

// 0x1401a4ed0: writes chunk 0x1100 (0x40-byte payload built from the source) to the writer.
bool Save_Payload_1100(const void* source, void* writer);

// 0x140171e00 (leaf_hi, appended entry): Check_All_Items_With_Arg.
std::uint8_t Check_All_Items_With_Arg_Entry(void* self, void* arg);

}  // namespace leaf
