#include "game/render/particle_sampling.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/audio/lifecycle.hpp"
// Leaf group jj: ready-retry routines from leaf_jj/ASSIGNMENT.txt. Most are STL
// helpers (fill, std::string and std::wstring tidy and copy, vector reserve, copy
// and storage replacement) recovered with typed records and game_stl. Callees are
// called through their public names or leaf:: entry points, the statics templates,
// or original runtime code with reimpl::call. Original names are unknown for most
// of them; the names describe what each routine does.
#include "game/foundation/byte_memory.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

#include "core/hook.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

namespace {

// ---- 0x140046100 ------------------------------------------------------------
// std::fill for 8-byte scalars with an alias check. count = ceil((last - first) / 8),
// 0 when first is above last. When the value lies inside the filled range the
// elements are written one by one, re-reading the value each time; otherwise the
// even part is filled in one pass. Returns the last value written (rax): the value
// for a non-empty range, 0 for an empty one.
std::uint64_t Fill_Qwords_Alias_Checked(std::uint64_t* first, std::uint64_t* last, const std::uint64_t* value) {
    const auto begin = reinterpret_cast<std::uintptr_t>(first);
    const auto end = reinterpret_cast<std::uintptr_t>(last);
    const auto source = reinterpret_cast<std::uintptr_t>(value);
    const std::uintptr_t count = begin > end ? 0 : (end - begin + 7) >> 3;
    std::uint64_t* cursor = first;
    std::uint64_t result = 0;
    if (count >= 2) {
        const std::uint64_t fill = *value;
        result = fill;
        const std::uintptr_t last_element = begin + count * 8 - 8;
        if (begin > source || last_element < source) {
            const std::uintptr_t even = count & ~std::uintptr_t{1};
            for (std::uintptr_t i = 0; i < even; ++i) first[i] = fill;
            cursor = first + even;
        }
    }
    for (; cursor != last; ++cursor) {
        result = *value;
        *cursor = result;
    }
    return result;
}
REIMPL_REPLACE(0x140046100, Fill_Qwords_Alias_Checked);

// ---- 0x14004f9f0 ------------------------------------------------------------
// Tidies two std::string members of a record: the one at 0x20 first, then the one
// at 0x00. Both are left empty (size 0, capacity 15). rax is not meaningful at the
// return, so the function is void.
struct String_Pair_Record {
    game_stl::String Text_00;
    game_stl::String Text_20;
};
static_assert(sizeof(String_Pair_Record) == 0x40);
static_assert(offsetof(String_Pair_Record, Text_20) == 0x20);

void Tidy_String_Pair_20(String_Pair_Record* self) {
    game_stl::Tidy(&self->Text_20);
    game_stl::Tidy(&self->Text_00);
}
REIMPL_REPLACE(0x14004f9f0, Tidy_String_Pair_20);

// ---- 0x140050100 ------------------------------------------------------------
// Vector of 0x20-byte std::string records: reserves capacity records. The new block
// receives the old records (Move_Strings_20_IY). When the old block exists the old
// range is destroyed and the block freed. Size becomes the old byte size rounded
// down to a multiple of 0x20; the end is capacity records past the new block.
void Reserve_Relocate_Strings_20(game_stl::Vector<game_stl::String>* self, std::uint64_t capacity) {
    auto* first = reinterpret_cast<std::uint8_t*>(self->First);
    auto* last = reinterpret_cast<std::uint8_t*>(self->Last);
    const std::uint64_t old_bytes = static_cast<std::uint64_t>(last - first);
    auto* block = static_cast<std::uint8_t*>(leaf::Allocate_Count_Records_32_IY(self, capacity));
    leaf::Move_Strings_20_IY(first, last, block, self);
    if (first != nullptr) {
        statics::Destroy_Range_Strings<0x20>(first, last);
        const auto* end = reinterpret_cast<std::uint8_t*>(self->End);
        game_stl::Deallocate_Bytes(first, static_cast<std::uint64_t>(end - first) & ~std::uint64_t{0x1f});
    }
    self->First = reinterpret_cast<game_stl::String*>(block);
    self->Last = reinterpret_cast<game_stl::String*>(block + (old_bytes & ~std::uint64_t{0x1f}));
    self->End = reinterpret_cast<game_stl::String*>(block + capacity * 0x20);
}
REIMPL_REPLACE(0x140050100, Reserve_Relocate_Strings_20);

// ---- 0x1400582a0 ------------------------------------------------------------
// std::string move assignment. Self-assignment changes nothing. Otherwise the target
// is tidied and takes the source's 0x20 bytes, and the source is reset to empty.
// Returns this.
game_stl::String* Move_Assign_String(game_stl::String* self, game_stl::String* other) {
    if (self == other) return self;
    game_stl::Tidy(self);
    std::memcpy(self, other, sizeof(game_stl::String));
    game_stl::Construct_Empty(other);
    return self;
}
REIMPL_REPLACE(0x1400582a0, Move_Assign_String);

// ---- 0x14007a960 and 0x1400bbe60 --------------------------------------------
// std::wstring copy construction (wchar buffers, small capacity 7). The destination
// is reset first. A source that is small, or whose size is below 8, is copied inline
// (16 bytes from its data pointer). Otherwise a block of max(size | 7, ...) + 1
// wchars is allocated and the size + NUL is copied with memmove. Returns the memmove
// result on the heap path and null otherwise (rax as the original leaves it).
void* Copy_Construct_WString_Body(game_stl::WString* dest, const game_stl::WString* src) {
    return foundation::Copy_Wide_String(dest,src);
}

game_stl::WString* Copy_Construct_WString_Impl(game_stl::WString* self, const game_stl::WString* src) {
    Copy_Construct_WString_Body(self, src);
    return self;
}

// The same copy constructor with the destination in rdx and the source in r8; rcx is
// not read by the original, so it is the first (unused) parameter here.
void* Copy_Construct_WString_Rdx_Dest(void* /*rcx: not read*/, game_stl::WString* dest, const game_stl::WString* src) {
    return Copy_Construct_WString_Body(dest, src);
}
REIMPL_REPLACE(0x1400bbe60, Copy_Construct_WString_Rdx_Dest);

// ---- 0x14007c890 -------------------------------------------------------------
// Vector of 0x40-byte records, each holding two std::string members at 0x00 and
// 0x20. Reserves capacity records like Reserve_Relocate_Strings_20.
struct Two_String_Record_40 {
    game_stl::String Text_00;
    game_stl::String Text_20;
};
static_assert(sizeof(Two_String_Record_40) == 0x40);

void Reserve_Relocate_Two_Strings_40(game_stl::Vector<Two_String_Record_40>* self, std::uint64_t capacity) {
    auto* first = reinterpret_cast<std::uint8_t*>(self->First);
    auto* last = reinterpret_cast<std::uint8_t*>(self->Last);
    const std::uint64_t old_bytes = static_cast<std::uint64_t>(last - first);
    auto* block = static_cast<std::uint8_t*>(leaf::Allocate_Count_Records_64_IY(self, capacity));
    leaf::Move_Range_Two_Strings_40_IY(self, first, last, block);
    if (first != nullptr) {
        statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x40>(first, last);
        const auto* end = reinterpret_cast<std::uint8_t*>(self->End);
        game_stl::Deallocate_Bytes(first, static_cast<std::uint64_t>(end - first) & ~std::uint64_t{0x3f});
    }
    self->First = reinterpret_cast<Two_String_Record_40*>(block);
    self->Last = reinterpret_cast<Two_String_Record_40*>(block + (old_bytes & ~std::uint64_t{0x3f}));
    self->End = reinterpret_cast<Two_String_Record_40*>(block + capacity * 0x40);
}
REIMPL_REPLACE(0x14007c890, Reserve_Relocate_Two_Strings_40);

// ---- 0x140082d90 -------------------------------------------------------------
// Pushes the sound scale table to the sound groups. Four scales are read from the
// owner at 0x140a7d0a0 (indices 0, 3, 1, 2, in that call order); then music streams
// get (scale 3, scale 0), fixed samples (scale 1, scale 0), dynamic samples (scale 1,
// scale 0), and the ambient streams (scale 2, scale 0) as the tail call.
void Update_Sound_Volumes_From_Scale_Table() {
    void* owner = audio::Primary_Audio_Field<void,0x0>();
    const float scale0 = leaf::Scale_Entry_Or_One_Entry(owner, 0);
    const float scale3 = leaf::Scale_Entry_Or_One_Entry(owner, 3);
    const float scale1 = leaf::Scale_Entry_Or_One_Entry(owner, 1);
    const float scale2 = leaf::Scale_Entry_Or_One_Entry(owner, 2);
    leaf::Update_Music_Stream_Volumes(audio::Primary_Audio_Field<void,0x10>(), scale3, scale0);
    leaf::Update_Fixed_Sample_Volumes(audio::Primary_Audio_Field<void,0x68>(), scale1, scale0);
    leaf::Update_Dynamic_Sample_Volumes(audio::Primary_Audio_Field<void,0x490>(), scale1, scale0);
    leaf::Update_Ambient_Stream_Volumes(audio::Primary_Audio_Field<void,0xf40>(), scale2, scale0);
}
REIMPL_REPLACE(0x140082d90, Update_Sound_Volumes_From_Scale_Table);

// ---- 0x14010e130 -------------------------------------------------------------
// Copy constructor of a std::vector of 16-byte records: the destination is zeroed;
// a non-empty source is copied into a new block of the same count. Returns this.
struct Record16 {
    std::uint64_t Lo;
    std::uint64_t Hi;
};
static_assert(sizeof(Record16) == 16);

game_stl::Vector<Record16>* Copy_Construct_Vector16(game_stl::Vector<Record16>* self,
                                                     const game_stl::Vector<Record16>* source) {
    self->First = nullptr;
    self->Last = nullptr;
    self->End = nullptr;
    if (source->First != source->Last) {
        const auto* source_first = reinterpret_cast<const std::uint8_t*>(source->First);
        const auto* source_last = reinterpret_cast<const std::uint8_t*>(source->Last);
        const std::uint64_t bytes = static_cast<std::uint64_t>(source_last - source_first);
        const std::uint64_t count = bytes >> 4;
        auto* block = static_cast<std::uint8_t*>(leaf::Allocate_Count_Records_16_IY(self, count));
        self->First = reinterpret_cast<Record16*>(block);
        self->Last = reinterpret_cast<Record16*>(block);
        self->End = reinterpret_cast<Record16*>(block + count * 16);
        foundation::Move_Bytes( block, source_first, bytes);
        self->Last = reinterpret_cast<Record16*>(block + bytes);
    }
    return self;
}
REIMPL_REPLACE(0x14010e130, Copy_Construct_Vector16);

// ---- 0x14013cd80 -------------------------------------------------------------
// Replaces the storage of a vector of 16-byte records: frees the old block (its
// byte size is (end - first) rounded down to 16) and sets first = base, last =
// base + count records, end = base + capacity records. Nothing is copied.
void Replace_Vector16_Storage(game_stl::Vector<Record16>* self, void* base, std::uint64_t count,
                              std::uint64_t capacity) {
    auto* first = reinterpret_cast<std::uint8_t*>(self->First);
    if (first != nullptr) {
        const auto* end = reinterpret_cast<std::uint8_t*>(self->End);
        game_stl::Deallocate_Bytes(first, static_cast<std::uint64_t>(end - first) & ~std::uint64_t{0xf});
    }
    auto* data = static_cast<std::uint8_t*>(base);
    self->First = reinterpret_cast<Record16*>(data);
    self->Last = reinterpret_cast<Record16*>(data + count * 16);
    self->End = reinterpret_cast<Record16*>(data + capacity * 16);
}
REIMPL_REPLACE(0x14013cd80, Replace_Vector16_Storage);

// ---- 0x140153a90 ------------------------------------------------------------
// Reserves capacity elements of a vector of 12-byte records: a new block is allocated
// for the capacity, the old records are copied into it, and the storage is adopted
// with Change_Vector_Array<12> (count = old size in records).
struct Record12 {
    std::uint8_t Bytes[12];
};
static_assert(sizeof(Record12) == 12);

void Reserve_Copy_Vector12(game_stl::Vector<Record12>* self, std::uint64_t capacity) {
    const std::int64_t bytes = reinterpret_cast<std::uint8_t*>(self->Last) - reinterpret_cast<std::uint8_t*>(self->First);
    const std::uint64_t count = static_cast<std::uint64_t>(bytes / 12);
    auto* block = static_cast<std::uint8_t*>(statics::Allocate<0xc>(self, capacity));
    const auto* source = reinterpret_cast<const std::uint8_t*>(self->First);
    const auto* last = reinterpret_cast<const std::uint8_t*>(self->Last);
    std::uint8_t* dest = block;
    for (; source != last; source += 12, dest += 12) std::memcpy(dest, source, 12);
    statics::Change_Vector_Array<0xc>(reinterpret_cast<std::uint8_t**>(self), block, count, capacity);
}
REIMPL_REPLACE(0x140153a90, Reserve_Copy_Vector12);

// ---- 0x14016ee80 ------------------------------------------------------------
// Copy constructor of a 0x4c-byte record: a vector of 8-byte values at 0x00 (copied
// into a new block when the source is not empty), two qwords at 0x18 and 0x20, a
// dword at 0x28 and a 32-byte blob at 0x2c. Returns this.
struct Qword_Record_4C {
    game_stl::Vector<std::uint64_t> Values_00;
    std::uint64_t Field_18;
    std::uint64_t Field_20;
    std::uint32_t Field_28;
    std::uint8_t Blob_2C[0x20];
};
static_assert(offsetof(Qword_Record_4C, Field_18) == 0x18);
static_assert(offsetof(Qword_Record_4C, Field_20) == 0x20);
static_assert(offsetof(Qword_Record_4C, Field_28) == 0x28);
static_assert(offsetof(Qword_Record_4C, Blob_2C) == 0x2c);

Qword_Record_4C* Copy_Construct_Qword_Record(Qword_Record_4C* self, const Qword_Record_4C* source) {
    self->Values_00.First = nullptr;
    self->Values_00.Last = nullptr;
    self->Values_00.End = nullptr;
    const auto* source_first = reinterpret_cast<const std::uint8_t*>(source->Values_00.First);
    const auto* source_last = reinterpret_cast<const std::uint8_t*>(source->Values_00.Last);
    if (source_first != source_last) {
        const std::uint64_t bytes = static_cast<std::uint64_t>(source_last - source_first);
        const std::uint64_t count = bytes >> 3;
        auto* block = static_cast<std::uint8_t*>(leaf::Allocate_Count_Qwords_IY(self, count));
        self->Values_00.First = reinterpret_cast<std::uint64_t*>(block);
        self->Values_00.Last = reinterpret_cast<std::uint64_t*>(block);
        self->Values_00.End = reinterpret_cast<std::uint64_t*>(block + count * 8);
        std::uint8_t* dest = block;
        for (const auto* element = source_first; element != source_last; element += 8, dest += 8) {
            std::memcpy(dest, element, 8);
        }
        self->Values_00.Last = reinterpret_cast<std::uint64_t*>(dest);
    }
    self->Field_18 = source->Field_18;
    self->Field_20 = source->Field_20;
    self->Field_28 = source->Field_28;
    std::memcpy(self->Blob_2C, source->Blob_2C, sizeof(self->Blob_2C));
    return self;
}
REIMPL_REPLACE(0x14016ee80, Copy_Construct_Qword_Record);

// ---- 0x14007f700 ------------------------------------------------------------
// std::wstring erase of the one wchar at a position (nothing when the position is
// the end). The count is min(1, size - index); the tail including the NUL moves
// down with memmove and the size shrinks by the count. The iterator of the position
// is written to *out and out is returned (rax).
wchar_t** Erase_One_WChar_At_Impl(game_stl::WString* self, wchar_t** out, wchar_t* position) {
    const std::uint64_t size = self->Size;
    const wchar_t* data = self->Capacity >= 8 ? self->Pointer : self->Buffer;
    const std::int64_t index = (reinterpret_cast<std::intptr_t>(position) - reinterpret_cast<std::intptr_t>(data)) >> 1;
    std::uint64_t count = 1;
    const std::uint64_t available = size - static_cast<std::uint64_t>(index);
    if (available < count) count = available;
    self->Size = size - count;
    wchar_t* dest = const_cast<wchar_t*>(data) + index;
    const std::uint64_t tail = size - count - static_cast<std::uint64_t>(index);
    foundation::Move_Bytes( dest, dest + count, tail * 2 + 2);
    *out = dest;
    return out;
}

// ---- 0x140168520 ------------------------------------------------------------
// Scaled curve sample: the element at index (0x70-byte records) gives a product of
// two floats times 31; that value's integer part selects an entry of a 32-entry
// float table (linear interpolation between neighbours, the last entry from 31 up,
// the first entry for values up to 0). The result is multiplied by the element's
// value plus 1 and by the slot value from the owner's slot table; negative or NaN
// results return 0, others are halved.
struct Scaled_Curve_Element {
    std::uint8_t Unknown_00[0x3c];
    float Scale_3c;
    std::uint8_t Unknown_40[0x10];
    float Value_50;
    float Value_54;
    std::uint8_t Unknown_58[0x70 - 0x58];
};
static_assert(sizeof(Scaled_Curve_Element) == 0x70);
static_assert(offsetof(Scaled_Curve_Element, Scale_3c) == 0x3c);
static_assert(offsetof(Scaled_Curve_Element, Value_50) == 0x50);
static_assert(offsetof(Scaled_Curve_Element, Value_54) == 0x54);

struct Scaled_Curve_Table {
    std::uint8_t Unknown_00[0x664];
    float Samples_664[32];
};
static_assert(offsetof(Scaled_Curve_Table, Samples_664) == 0x664);

struct Scaled_Curve_Owner {
    std::uint8_t Unknown_00[0xc8];
    Scaled_Curve_Element* Elements_c8;
    std::uint8_t Unknown_d0[0x100 - 0xd0];
    void* Slots_100;
    std::uint8_t Unknown_108[0x118 - 0x108];
    Scaled_Curve_Table* Table_118;
};
static_assert(offsetof(Scaled_Curve_Owner, Elements_c8) == 0xc8);
static_assert(offsetof(Scaled_Curve_Owner, Slots_100) == 0x100);
static_assert(offsetof(Scaled_Curve_Owner, Table_118) == 0x118);

// cvttss2si: truncation, with the integer indefinite value for NaN and out of range.
std::int32_t Truncate_Float_To_Int32(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(value);
}

float Scaled_Curve_Sample(Scaled_Curve_Owner* self, std::int32_t index) {
    const Scaled_Curve_Element& element = self->Elements_c8[index];
    const Scaled_Curve_Table* table = self->Table_118;
    float x = element.Value_54 * element.Scale_3c;
    x = x * 31.0f;
    const std::int32_t whole = Truncate_Float_To_Int32(x);
    float value;
    if (whole > 0) {
        if (whole >= 0x1f) {
            value = table->Samples_664[31];
        } else {
            const float fraction = x - static_cast<float>(whole);
            value = (1.0f - fraction) * table->Samples_664[whole] + fraction * table->Samples_664[whole + 1];
        }
    } else {
        value = table->Samples_664[0];
    }
    float product = (element.Value_50 + 1.0f) * value;
    void* slot = leaf::Select_Slot_Address_By_Index_Entry(self->Slots_100, 1);
    product = product * *static_cast<float*>(slot);
    if (!(product >= 0.0f)) return 0.0f;
    return product * 0.5f;
}
REIMPL_REPLACE(0x140168520, Scaled_Curve_Sample);

}  // namespace

namespace leaf {

// 0x14007a960 (std::wstring copy constructor, object in rcx, source in rdx): other groups
// reach it through reimpl::call, so it has untyped object parameters.
void* Copy_Construct_WString(void* self, const void* source) {
    return Copy_Construct_WString_Impl(static_cast<game_stl::WString*>(self), static_cast<const game_stl::WString*>(source));
}

// 0x14007f700 (std::wstring erase of one wchar; out receives the iterator and is returned).
void* Erase_One_WChar_At(void* self, void* out, void* position) {
    return Erase_One_WChar_At_Impl(static_cast<game_stl::WString*>(self), static_cast<wchar_t**>(out),
                                   static_cast<wchar_t*>(position));
}

}  // namespace leaf

REIMPL_REPLACE(0x14007a960, leaf::Copy_Construct_WString);
REIMPL_REPLACE(0x14007f700, leaf::Erase_One_WChar_At);
namespace leaf { std::uint64_t Fill_Qwords_Alias_Checked_Entry(std::uint64_t* first, std::uint64_t* last, const std::uint64_t* value) { return Fill_Qwords_Alias_Checked(first, last, value); } }  // 0x140046100
namespace leaf { void Reserve_Copy_Vector12_KJ_Entry(void* self, std::uint64_t capacity) { Reserve_Copy_Vector12(static_cast<game_stl::Vector<Record12>*>(self), capacity); } }  // 0x140153a90
namespace leaf { void Tidy_String_Pair_KQ_Entry(void* self) { Tidy_String_Pair_20(static_cast<String_Pair_Record*>(self)); } }  // 0x14004f9f0
namespace leaf { void* Move_Assign_String_KX_Entry(void* self, void* source) { return Move_Assign_String(static_cast<game_stl::String*>(self), static_cast<game_stl::String*>(source)); } }  // 0x1400582a0

namespace engine::graphics {
float Sample_Particle_Size(void* particles,std::int32_t index){return Scaled_Curve_Sample(static_cast<Scaled_Curve_Owner*>(particles),index);}
}

namespace leaf { void Reserve_Checksum_File_Strings(void* self,std::uint64_t capacity){Reserve_Relocate_Strings_20(static_cast<game_stl::Vector<game_stl::String>*>(self),capacity);} }

namespace leaf {void Refresh_Audio_Options_Volumes_JJ(){::Update_Sound_Volumes_From_Scale_Table();}}
