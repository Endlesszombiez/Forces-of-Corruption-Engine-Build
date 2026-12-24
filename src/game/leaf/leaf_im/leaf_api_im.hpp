#pragma once
// Leaf group im: entry points for the recovered routines that other code calls
// by address, and for routines in other leaf groups that are in an anonymous
// namespace there (appended one-line wrappers, see READY_ROUND.txt).
#include <cstdint>

namespace leaf {
// 0x14013d460: adds the count, as a float, to the indexed table entry, then
// returns Store_Vertex_Stream24_Lock(count, first).
bool Add_Int_To_Indexed_Entry_And_Lock(std::int32_t count, std::uint64_t* first);  // 0x14013d460
// 0x14022fc30: copies six qword fields of the object to the slot above each.
void Copy_Snapshot_Fields(void* self);  // 0x14022fc30
// 0x140198de0: constructor of alD3dTextureCube; returns the object.
void* Construct_D3dTextureCube(void* self);  // 0x140198de0
// 0x14025e930 and 0x14025e960: out-parameter reads through 0x140178490.
std::int32_t Read_Second_Of_Zeroed_Pair();  // 0x14025e930
std::int32_t Read_First_Of_Zeroed_Pair();  // 0x14025e960

// 0x140185d30: alD3dTexture base constructor body (leaf_q.cpp).
void* alD3dTexture_Init_Unnamed_Entry(void* self);
// 0x14021dbe0: Init_Version_String_Globals (leaf_z.cpp).
void Init_Version_String_Globals_Entry();
}  // namespace leaf

namespace leaf_f {
// 0x1401f9470: stores four bytes as floats in 0..1 (leaf_f_records.cpp).
void Float4_From_Byte_Args(float* out, std::uint8_t a, std::uint8_t b, std::uint8_t c, std::uint8_t d);
}  // namespace leaf_f
