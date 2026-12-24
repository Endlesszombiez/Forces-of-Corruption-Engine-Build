#pragma once
// Leaf group fy: entry points for the recovered routines. Object parameters are
// untyped void*; each definition casts them to the struct it touches.
#include <cstdint>

namespace leaf {
// 0x1403f2dd0: bit cursor from the input record's address and bit delta; returns out.
void* Bit_Cursor_Advance(const void* input, void* out);
// 0x14041b600: last record with int +0x24 == 3 in [+0xf8, +0x100), or the static at 0x140a28b10.
void* Find_Last_Kind3_Record_Or_Sentinel(void* self);
// 0x1403f8520: counts the table entries (owner+0xb8) whose item passes 0x14039a2c0.
std::int32_t Count_Table_Items_Matching_Owner(void* unused, void* owner);
// 0x1403b7b60: first named entry of the vector at +0x3a0 whose name equals key (_stricmp).
void* Find_Named_Entry_CI(void* self, void* key);
// 0x1403facc0: credit siphon note; sets the byte at +0x210 of the source's sub-object.
void Credit_Siphon_Discovery_Note(void* holder, void* target);
// 0x14038ca90: scales each non-zero item value at +0x28 by factor; returns the last count.
std::int32_t Scale_Items_Field_28_By(void* self, float factor);
// 0x14038e4f0: lowers each item value at +0x28 to the 0x140385ae0 limit; returns the last count.
std::int32_t Scale_Items_Field_28_Down_To_Limit(void* self);
// 0x140395850: type multiplier with an override from the table entry (fallback when none).
float Find_Type_Pair_Multiplier_Override(void* self, std::uintptr_t unused, std::int32_t row,
                                         void* object, std::int32_t fallback);
// 0x1403bcaa0: clears the qword vector and fills it from the reader's id-3 micro chunks; returns 0 or 1.
std::uint32_t Read_Micro_Qwords_Tag3(void* reader, void* out);
}  // namespace leaf
