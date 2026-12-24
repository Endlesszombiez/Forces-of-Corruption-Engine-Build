#include "game/render/settings_copy.hpp"
#include "game/foundation/string_helpers.hpp"
#include <cctype>
// Leaf group jz: ready-retry routines skipped by earlier workers whose callees are all
// recovered now. Original names are unknown for all of them; the names here describe the
// behaviour. REPORT.txt lists the addresses that were skipped and why.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// ---- 0x14016f3a0: copies a 0x48-byte record into two destinations ----------------------

struct Copy_Record_48_JZ {
    std::uint32_t Value_00;
    std::uint32_t Value_04;
    std::uint32_t Value_08;
    std::uint32_t Value_0c;
    std::uint32_t Value_10;
    std::uint32_t Value_14;
    std::uint32_t Value_18;
    std::uint32_t Value_1c;
    std::uint32_t Value_20;
    std::uint8_t Flag_24;
    std::uint32_t Value_28;
    std::uint8_t Flag_2c;
    std::uint32_t Value_30;
    std::uint32_t Value_34;
    std::uint32_t Value_38;
    std::uint32_t Value_3c;
    std::uint32_t Value_40;
    std::uint8_t Flag_44;
};
static_assert(sizeof(Copy_Record_48_JZ) == 0x48);
static_assert(offsetof(Copy_Record_48_JZ, Flag_24) == 0x24);
static_assert(offsetof(Copy_Record_48_JZ, Value_28) == 0x28);
static_assert(offsetof(Copy_Record_48_JZ, Flag_2c) == 0x2c);
static_assert(offsetof(Copy_Record_48_JZ, Value_40) == 0x40);
static_assert(offsetof(Copy_Record_48_JZ, Flag_44) == 0x44);

// ---- 0x14032a420: moves a range of 0x50-byte elements ----------------------------------

struct Element_50_JZ {
    std::uint8_t Unknown_00[0x50];
};
static_assert(sizeof(Element_50_JZ) == 0x50);

struct Element_Array_JZ {
    std::uint8_t Unknown_00[8];
    Element_50_JZ* Items_08;
    std::uint8_t Unknown_10[4];
    // The sign bit selects a block move (memmove) instead of element-wise assignment.
    std::int32_t Flags_14;
};
static_assert(offsetof(Element_Array_JZ, Items_08) == 0x08);
static_assert(offsetof(Element_Array_JZ, Flags_14) == 0x14);

// ---- 0x140341250: copies a record holding a string vector ----------------------------------

struct String_Vector_Record_JZ {
    std::uint32_t Value_00;
    std::uint32_t Value_04;
    std::uint32_t Value_08;
    std::uint32_t Value_0c;
    std::uint32_t Value_10;
    std::uint8_t Flag_14;
    std::uint8_t Flag_15;
    std::uint8_t Unknown_16[2];
    game_stl::Vector<game_stl::String> Strings_18;
};
static_assert(sizeof(String_Vector_Record_JZ) == 0x30);
static_assert(offsetof(String_Vector_Record_JZ, Strings_18) == 0x18);

// ---- 0x140242440: string built from two pieces ---------------------------------------------

// (no record type: the function works on game_stl::String directly)

// ---- 0x140294750: collects flagged objects into a pointer vector ---------------------------

struct Flag_Holder_JZ {
    std::uint8_t Unknown_00[0x4c];
    std::int32_t Index_4c;
};
static_assert(offsetof(Flag_Holder_JZ, Index_4c) == 0x4c);

struct Flag_Owner_JZ {
    std::uint8_t Unknown_00[0x20];
    Flag_Holder_JZ** Items_20;
    std::int32_t Count_28;
};
static_assert(offsetof(Flag_Owner_JZ, Items_20) == 0x20);
static_assert(offsetof(Flag_Owner_JZ, Count_28) == 0x28);

struct Pointer_Vector_JZ {
    std::uint8_t Unknown_00[8];
    void** Items_08;
    std::int32_t Size_10;
    // Bit 31 is a flag; the capacity is the low 31 bits, sign-extended by `shl 1; sar 1`.
    std::int32_t Capacity_14;
};
static_assert(offsetof(Pointer_Vector_JZ, Items_08) == 0x08);
static_assert(offsetof(Pointer_Vector_JZ, Size_10) == 0x10);
static_assert(offsetof(Pointer_Vector_JZ, Capacity_14) == 0x14);

std::int32_t Pointer_Vector_Capacity(const Pointer_Vector_JZ* vector) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(vector->Capacity_14) << 1) >> 1;
}

// ---- 0x140185dd0: copy constructor of a texture object with two vtables -------------------

struct D3d_Texture_JZ {
    void* Vtable_00;
    std::uint32_t Value_08;
    std::uint8_t Unknown_0c[4];
    void* Secondary_Vtable_10;
    std::uint64_t Value_18;
    game_stl::String Text_20;
    std::uint64_t Value_40;
    game_stl::String Text_48;
    std::uint8_t Flag_68;
    std::uint8_t Unknown_69[7];
    std::uint64_t Value_70;
};
static_assert(sizeof(D3d_Texture_JZ) == 0x78);
static_assert(offsetof(D3d_Texture_JZ, Secondary_Vtable_10) == 0x10);
static_assert(offsetof(D3d_Texture_JZ, Text_20) == 0x20);
static_assert(offsetof(D3d_Texture_JZ, Text_48) == 0x48);
static_assert(offsetof(D3d_Texture_JZ, Flag_68) == 0x68);
static_assert(offsetof(D3d_Texture_JZ, Value_70) == 0x70);

}  // namespace

// Original 0x140220eb0: when rdx (self) or r8 (object) is null, returns rdx as the result
// (rax holds it); otherwise tail-jumps to 0x1402408c0 with (rdx, r9d, r8). rcx is not read.
namespace leaf {
std::uintptr_t Find_Dword_Key_Or_Return_Self_JZ(void* /*unused*/, void* self, void* object, std::uint32_t key) {
    if (self == nullptr || object == nullptr) return reinterpret_cast<std::uintptr_t>(self);
    return static_cast<std::uintptr_t>(Find_Dword_Key_And_Detach_Entry(self, key, object));
}
}  // namespace leaf
REIMPL_REPLACE(0x140220eb0, leaf::Find_Dword_Key_Or_Return_Self_JZ);

// Original 0x14016f3a0 (callers 1401604c0, 1401619b0): copies the source record into the
// first destination, copies that into the second, then calls 0x1401a4ec0 on the source.
// 0x1401a4ec0 is `ret 0` (tiny::Do_Nothing), so the call has no effect and is not made.
// The first copy does not write the byte at +0x44; the second copy reads it from the first
// destination as the original does.
Copy_Record_48_JZ* Copy_Record_48_Twice_JZ(Copy_Record_48_JZ* first, Copy_Record_48_JZ* second,
                                          const Copy_Record_48_JZ* source) {
    first->Value_00 = source->Value_00;
    first->Value_04 = source->Value_04;
    first->Value_08 = source->Value_08;
    first->Value_0c = source->Value_0c;
    first->Value_10 = source->Value_10;
    first->Value_14 = source->Value_14;
    first->Value_18 = source->Value_18;
    first->Value_1c = source->Value_1c;
    first->Value_20 = source->Value_20;
    first->Value_38 = source->Value_38;
    first->Value_3c = source->Value_3c;
    first->Value_40 = source->Value_40;
    first->Flag_24 = source->Flag_24;
    first->Value_30 = source->Value_30;
    first->Value_28 = source->Value_28;
    first->Flag_2c = source->Flag_2c;
    first->Value_34 = source->Value_34;

    second->Value_00 = first->Value_00;
    second->Value_04 = first->Value_04;
    second->Value_08 = first->Value_08;
    second->Value_0c = first->Value_0c;
    second->Value_10 = first->Value_10;
    second->Value_14 = first->Value_14;
    second->Value_18 = first->Value_18;
    second->Value_1c = first->Value_1c;
    second->Value_20 = first->Value_20;
    second->Flag_24 = first->Flag_24;
    second->Value_28 = first->Value_28;
    second->Flag_2c = first->Flag_2c;
    second->Value_30 = first->Value_30;
    second->Value_34 = first->Value_34;
    second->Value_38 = first->Value_38;
    second->Value_3c = first->Value_3c;
    second->Value_40 = first->Value_40;
    second->Flag_44 = first->Flag_44;
    return second;
}
REIMPL_REPLACE(0x14016f3a0, Copy_Record_48_Twice_JZ);

// Original 0x14032a420: moves `count` 0x50-byte elements from index `src` to index `dst`
// (signed 32-bit indices). A negative flags word copies the block with memmove. Otherwise
// each element is assigned with 0x140326190 (Assign_Story_Text_Record), walking backwards
// when dst is past src so overlapping ranges are not corrupted. The returned value is the
// last assignment's result, or the memmove result on the block path. A zero or negative
// count returns null, where the original leaves rax as it found it.
namespace leaf {
void* Move_Element_Range_JZ(void* array_pointer, std::int32_t dst, std::int32_t src, std::int32_t count) {
    auto* array = static_cast<Element_Array_JZ*>(array_pointer);
    if (count == 0) return nullptr;
    if (array->Flags_14 < 0) {
        return foundation::Move_Bytes( static_cast<void*>(array->Items_08 + dst),
                                   static_cast<const void*>(array->Items_08 + src),
                                   static_cast<std::uint64_t>(static_cast<std::int64_t>(count) * 0x50));
    }
    void* last = nullptr;
    if (dst > src) {
        std::int32_t dst_index = dst - 1 + count;
        std::int32_t src_index = src - 1 + count;
        for (std::int32_t remaining = count; remaining > 0; --remaining) {
            last = leaf::Assign_Story_Text_Record(array->Items_08 + dst_index, array->Items_08 + src_index);
            --dst_index;
            --src_index;
        }
    } else {
        std::int32_t dst_index = dst;
        std::int32_t src_index = src;
        for (std::int32_t remaining = count; remaining > 0; --remaining) {
            last = leaf::Assign_Story_Text_Record(array->Items_08 + dst_index, array->Items_08 + src_index);
            ++dst_index;
            ++src_index;
        }
    }
    return last;
}
}  // namespace leaf
REIMPL_REPLACE(0x14032a420, leaf::Move_Element_Range_JZ);

// Original 0x140341250 (leaf_v): copies the header fields and a string vector. The source's
// strings are copy-constructed into storage from leaf::Allocate_Count_Records_32_IY. The
// destination vector is zeroed before the source is read, as the original does. Returns the
// last copy's destination (rax), or null for an empty source.
namespace leaf {
void* Copy_String_Vector_Record_JZ(void* /*unused*/, void* destination_pointer, const void* source_pointer) {
    auto* destination = static_cast<String_Vector_Record_JZ*>(destination_pointer);
    const auto* source = static_cast<const String_Vector_Record_JZ*>(source_pointer);
    destination->Value_00 = source->Value_00;
    destination->Value_04 = source->Value_04;
    destination->Value_08 = source->Value_08;
    destination->Value_0c = source->Value_0c;
    destination->Value_10 = source->Value_10;
    destination->Flag_14 = source->Flag_14;
    destination->Flag_15 = source->Flag_15;
    destination->Strings_18.First = nullptr;
    destination->Strings_18.Last = nullptr;
    destination->Strings_18.End = nullptr;

    game_stl::String* const begin = source->Strings_18.First;
    game_stl::String* const end = source->Strings_18.Last;
    void* last = nullptr;
    if (begin != end) {
        const std::uint64_t count = static_cast<std::uint64_t>(end - begin);
        auto* storage = static_cast<game_stl::String*>(
            leaf::Allocate_Count_Records_32_IY(&destination->Strings_18, count));
        destination->Strings_18.First = storage;
        destination->Strings_18.Last = storage;
        destination->Strings_18.End = storage + count;
        game_stl::String* out = storage;
        for (game_stl::String* item = begin; item != end; ++item, ++out) {
            last = leaf::Copy_String_Construct(out, item);
        }
        destination->Strings_18.Last = out;
    }
    return last;
}
}  // namespace leaf
REIMPL_REPLACE(0x140341250, leaf::Copy_String_Vector_Record_JZ);

// Original 0x140242440: std::string constructed from two pieces (first, then second).
// The original stores zero into the first word of the string, then sizes the storage:
// small totals (up to 15) stay in the small buffer, larger ones take max(total | 15, 22)
// bytes plus the terminator. Totals whose rounded value exceeds INT64_MAX use the
// 0x8000000000000000 allocation path. Returns the string.
void* leaf::Concat_Two_Pieces_String_JZ(void* out, std::uintptr_t /*rdx: zeroed by the original*/,
                                  std::uintptr_t /*r8: overwritten by the original*/, const char* first,
                                  std::uint64_t first_size, const char* second, std::uint64_t second_size) {
    auto* text = static_cast<game_stl::String*>(out);
    text->Pointer = nullptr;
    text->Size = 0;
    text->Capacity = 0;
    const std::uint64_t total = first_size + second_size;
    char* storage = static_cast<char*>(out);
    std::uint64_t capacity = 0xf;
    if (total > 0xf) {
        if ((total | 0xf) > 0x7fffffffffffffffULL) {
            capacity = 0x7fffffffffffffffULL;
            storage = static_cast<char*>(game_stl::Allocate_Bytes(0x8000000000000000ULL));
        } else {
            const std::uint64_t rounded = total | 0xf;
            capacity = rounded < 0x16 ? 0x16 : rounded;
            storage = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
        }
        text->Pointer = reinterpret_cast<char*>(storage);
    }
    text->Size = total;
    text->Capacity = capacity;
    foundation::Move_Bytes( static_cast<void*>(storage), static_cast<const void*>(first), first_size);
    foundation::Move_Bytes( static_cast<void*>(storage + first_size),
                        static_cast<const void*>(second), second_size);
    storage[total] = 0;
    return out;
}
REIMPL_REPLACE(0x140242440, leaf::Concat_Two_Pieces_String_JZ);

// Original 0x140294750 (callers 1404cb6f0, 1404cc010, 14070f070): empties the output pointer
// vector, then, when the owner's entry `index` exists and the owner has entries, appends
// every other entry whose index differs and for which leaf::Flag_Table_Is_Clear(entry, index)
// is true. The original leaves rax from its last call; no value is returned.
void Collect_Clear_Flag_Holders_JZ(void* self, std::int32_t index, void* out) {
    auto* owner = static_cast<Flag_Owner_JZ*>(self);
    auto* result = static_cast<Pointer_Vector_JZ*>(out);
    result->Size_10 = 0;
    if (index < 0 || index >= owner->Count_28 || owner->Items_20[index] == nullptr) return;
    for (std::int32_t i = 0; i < owner->Count_28; ++i) {
        Flag_Holder_JZ* const holder = owner->Items_20[i];
        if (holder == nullptr || holder->Index_4c == index) continue;
        if (!leaf::Flag_Table_Is_Clear(holder, index)) continue;
        if (Pointer_Vector_Capacity(result) <= result->Size_10) {
            std::int32_t grow = Pointer_Vector_Capacity(result) / 10;
            if (grow < 10) grow = 10;
            leaf::Resize_Pointer_Vector_BV(result,
                                           static_cast<std::uint32_t>(grow + Pointer_Vector_Capacity(result)), 0, 1);
        }
        result->Items_08[result->Size_10] = holder;
        result->Size_10 = result->Size_10 + 1;
    }
}
REIMPL_REPLACE(0x140294750, Collect_Clear_Flag_Holders_JZ);

// Original 0x140185dd0 (copy constructor of ValD3dTexture, RTTI 0x14081b060): sets both
// vtables (primary at +0, secondary at +0x10), zeroes the two counters, copy-constructs the
// two strings and the qword and byte fields, zeroes the last qword, and returns this.
void* Copy_Construct_D3d_Texture_JZ(void* self, const void* source) {
    auto* texture = static_cast<D3d_Texture_JZ*>(self);
    const auto* from = static_cast<const D3d_Texture_JZ*>(source);
    reimpl::use_original_vtable(self, 0x14081b060);
    texture->Value_08 = 0;
    texture->Secondary_Vtable_10 = reimpl::at<void>(0x14081b0b8);
    texture->Value_18 = 0;
    leaf::Copy_String_Construct(&texture->Text_20, &from->Text_20);
    texture->Value_40 = from->Value_40;
    leaf::Copy_String_Construct(&texture->Text_48, &from->Text_48);
    texture->Flag_68 = from->Flag_68;
    texture->Value_70 = 0;
    return self;
}
REIMPL_REPLACE(0x140185dd0, Copy_Construct_D3d_Texture_JZ);

// Original 0x140200da0 (callers 1400792d0, 1403ac290, 140474c50, 14060f840): finds the pattern
// string in the text, from the start, with a restart rule. Characters are compared as signed
// chars, folded with the CRT toupper (0x140785dc4) when ignore_case is set, and only the low
// byte of each folded value is compared. A mismatch moves the text index by (1 - matched count)
// and the pattern index back to the start; with allow_skip clear, a mismatch on the first
// pattern character ends the search at once. Returns the start index of the match, or -1.
std::int32_t Find_Text_Match_JZ(void* text_pointer, void* pattern_pointer, std::uint8_t ignore_case,
                                std::uint8_t allow_skip) {
    const auto* text = static_cast<const game_stl::String*>(text_pointer);
    const auto* pattern = static_cast<const game_stl::String*>(pattern_pointer);
    const std::int32_t text_size = static_cast<std::int32_t>(text->Size);
    const std::int32_t pattern_size = static_cast<std::int32_t>(pattern->Size);
    std::int32_t text_index = 0;
    std::int32_t pattern_index = 0;
    std::ptrdiff_t text_offset = 0;
    std::ptrdiff_t pattern_offset = 0;
    if (text_size > 0) {
        do {
            if (pattern_index >= pattern_size) break;
            std::int32_t text_char = static_cast<std::int8_t>(text->c_str()[text_offset]);
            std::int32_t pattern_char = static_cast<std::int8_t>(pattern->c_str()[pattern_offset]);
            if (ignore_case != 0) {
                text_char = std::toupper(text_char);
                pattern_char = std::toupper(pattern_char);
            }
            ++pattern_index;
            ++pattern_offset;
            if (static_cast<std::uint8_t>(text_char) != static_cast<std::uint8_t>(pattern_char)) {
                text_index += 1 - pattern_index;
                pattern_index = 0;
                text_offset += 1 - pattern_offset;
                pattern_offset = 0;
            }
            if (allow_skip == 0 && pattern_offset == 0) return -1;
            ++text_index;
            ++text_offset;
        } while (text_index < text_size);
    }
    if (pattern_index == pattern_size) return text_index - pattern_index;
    return -1;
}
REIMPL_REPLACE(0x140200da0, Find_Text_Match_JZ);

std::int32_t foundation::find_text_match(void* text,void* pattern,std::uint8_t fold,std::uint8_t skip){return Find_Text_Match_JZ(text,pattern,fold,skip);}

namespace engine::graphics {void* Copy_Render_Settings(void* first,void* second,const void* source){return ::Copy_Record_48_Twice_JZ(static_cast<Copy_Record_48_JZ*>(first),static_cast<Copy_Record_48_JZ*>(second),static_cast<const Copy_Record_48_JZ*>(source));}}
