#pragma once

// Entry points of recovered routines in other leaf groups that leaf_ir calls
// directly. The leaf:: ones were appended to the owning .cpp files (their
// originals sit in anonymous namespaces); the rest have external linkage.
// Calling them directly avoids reimpl::call on an address that is replaced.

#include <cstdint>

// 0x1401f92f0 (leaf_a/float4.cpp): sets the four floats to 1.0 and returns out.
float* Float4_Set_One(float* out);  // 0x1401f92f0

namespace leaf_f {
struct IntWordRecord;
// 0x140202370 (leaf_f/leaf_f_records.cpp): int at +0, 16-bit flag at +4.
IntWordRecord* Init_Int_Word_Record(IntWordRecord* self, std::int32_t value, std::uint16_t flag);  // 0x140202370
}  // namespace leaf_f

namespace leaf {

// 0x14021cef0 (leaf_z/leaf_z.cpp, appended entry): float at index of the owner's table, or 1.0 past index 3.
float Scale_Entry_Or_One_Entry(void* self, std::uint32_t index);  // 0x14021cef0

// 0x14006bde0 (leaf_hf/leaf_hf.cpp, appended entry): stores value at dst after initializing dst.
void* Reset_Tagged_Then_Store_Qword_Entry(void* ignored, void* dst, std::uint64_t value);  // 0x14006bde0

// 0x140241940 (leaf_bh/leaf_bh.cpp, appended entry): quantized-field initializer (bits).
void Initialize_Quantized_Field_Bits_Entry(void* field, std::int32_t bits);  // 0x140241940

// 0x14001e800 (leaf_ii/leaf_ii.cpp, appended entry): default constructor of std::bad_array_new_length.
void* Bad_Array_New_Length_Construct_Entry(void* object);  // 0x14001e800

void Tidy_String_Member_Entry(void* text);  // 0x14001eaa0
void Tidy_WString_Member_Entry(void* text);  // 0x14001eb00
void Throw_Bad_Array_New_Length_Entry();  // 0x1400225f0

}  // namespace leaf
