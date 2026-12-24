#pragma once
// Leaf group fu: entry points for the recovered routines. Object parameters are
// untyped void*; each definition casts them to the struct it touches.
#include <cstdint>

namespace leaf {
// 0x14015e890: tail-calls 0x140168130(self, 1) when the inner mode is 3.
std::uint64_t Inner_Mode3_Dispatch(void* self);
// 0x140163a30: flag and inner-state query returning 0, 1 or the byte at +0x194.
std::uint32_t Query_Flag_Or_Byte_194(void* self);
// 0x1401709a0: copies 28-byte records from [first, last) to dest; returns the end of dest.
void* Copy_Record28_Range(void* unused, const void* first, const void* last, void* dest);
// 0x140173100: sets the byte at +0x414 of each entry's sub-object (unless owner thread).
void Set_Byte_414_On_Entries(void* self, std::uint8_t value);
// 0x14017fbe0: stores 0x1401854d0(global 0x140a6fe48, count) into *first; returns true.
bool Store_Vertex_Stream24_Lock(std::int32_t count, std::uint64_t* first);
// 0x1401855a0: clears four fields and marks each entry's byte at +0x14.
void Clear_Fields_And_Mark_Entries(void* self);
// 0x1401859f0: stride-36 variant of the stream entry routine (returns true).
bool Stream_Entry_Stride36_Apply(void* self, std::int32_t kind, std::uintptr_t a, std::uint32_t b, std::uint8_t flag);
// 0x140185b70: stride-24 variant of the stream entry routine (returns true).
bool Stream_Entry_Stride24_Apply(void* self, std::int32_t kind, std::uintptr_t a, std::uint32_t b, std::uint8_t flag);
// 0x140177b90: SetTextureStageState on the device, returns its HRESULT.
std::int32_t Set_Texture_Stage_State_Counted(std::int32_t stage, std::int32_t type, float value);
// 0x14017f7c0 .. 0x14017fa70: cached matrices, each returns its output matrix.
void* Cached_Inverse_Of_EEE4();
void* Cached_Product_EEE4_EF24();
void* Cached_Transposed_Inverse_EEA4();
void* Cached_Product_EEA4_EEE4();
void* Cached_Product_Of_D_And_EF24();
void* Cached_Inverse_Of_D();
void* Cached_Product_4DC_35C();
}  // namespace leaf
