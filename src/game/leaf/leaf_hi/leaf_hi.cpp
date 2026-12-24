#include "game/ui/tooltip_query.hpp"
#include "game/ui/custom_image.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group hi: small original routines called from one or two places each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"


namespace {

// Game string layout (std::string / std::wstring, MSVC x64): the 16-byte
// buffer holds the characters inline while the capacity is small, otherwise
// its first qword is the heap pointer. Size and capacity follow.
struct Name_Storage {
    std::uint8_t Buffer_00[0x10];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(Name_Storage) == 0x20);
static_assert(offsetof(Name_Storage, Size_10) == 0x10);
static_assert(offsetof(Name_Storage, Capacity_18) == 0x18);

// Data pointer of a game string. kSmallMax is the largest capacity that still
// stores inline: 0xf for std::string, 7 for std::wstring.
template <std::uint64_t kSmallMax>
const void* Name_Data(const Name_Storage& s) {
    if (s.Capacity_18 > kSmallMax) {
        return *reinterpret_cast<void* const*>(s.Buffer_00);
    }
    return s.Buffer_00;
}

// ---- 0x140171e00 ------------------------------------------------------------
// Original name unknown. Object with a vector of 8-byte pointers at +0xd0
// (begin) and +0xd8 (end). For each element, in order, it calls
// 0x14021fe20(arg, 0x700), 0x14015ed60(element, arg) and 0x14021feb0(arg) and
// ANDs the three byte results into a running result that starts at 1. All
// three calls run for every element; the bounds are re-read on each pass.
struct Pointer_Vector_Owner {
    std::uint8_t Pad_00[0xd0];
    void** Items_Begin_d0;
    void** Items_End_d8;
};
static_assert(offsetof(Pointer_Vector_Owner, Items_Begin_d0) == 0xd0);
static_assert(offsetof(Pointer_Vector_Owner, Items_End_d8) == 0xd8);

std::uint64_t Pointer_Vector_Count(const Pointer_Vector_Owner* owner) {
    return static_cast<std::uint64_t>(
        (reinterpret_cast<std::intptr_t>(owner->Items_End_d8) -
         reinterpret_cast<std::intptr_t>(owner->Items_Begin_d0)) >> 3);
}

std::uint8_t Check_All_Items_With_Arg(void* self, void* arg) {
    auto* owner = static_cast<Pointer_Vector_Owner*>(self);
    std::uint8_t result = 1;
    for (std::uint64_t i = 0; i < Pointer_Vector_Count(owner); ++i) {
        result &= static_cast<std::uint8_t>(static_cast<ChunkWriterClass*>(arg)->Begin_Chunk(0x700));
        result &= static_cast<std::uint8_t>(leaf::Save_Particle_Source_PZ(owner->Items_Begin_d0[i], static_cast<ChunkWriterClass*>(arg)));
        result &= static_cast<std::uint8_t>(static_cast<ChunkWriterClass*>(arg)->End_Chunk());
    }
    return result;
}
REIMPL_REPLACE(0x140171e00, Check_All_Items_With_Arg);

// ---- 0x140175300 ------------------------------------------------------------
// Original name unknown. Sorts three object slots (void**) into ascending
// order of the int32 key at info+0x410, where the info pointer is at
// object+0x118. Equal keys do not swap. The swap is the original routine at
// 0x140175cd0, called as swap(later_slot, earlier_slot).
struct Sort_Info {
    std::uint8_t Pad_000[0x410];
    std::int32_t Key_410;
};
static_assert(offsetof(Sort_Info, Key_410) == 0x410);

struct Sort_Object {
    std::uint8_t Pad_000[0x118];
    Sort_Info* Info_118;
};
static_assert(offsetof(Sort_Object, Info_118) == 0x118);

std::int32_t Sort_Key_Of_Slot(void** slot) {
    return static_cast<Sort_Object*>(*slot)->Info_118->Key_410;
}

void Sort_Three_Objects_By_Info_Key(void** a, void** b, void** c) {
    if (Sort_Key_Of_Slot(b) < Sort_Key_Of_Slot(a)) {
        leaf::Swap_Referenced_Objects_PN(b, a);
    }
    if (Sort_Key_Of_Slot(c) < Sort_Key_Of_Slot(b)) {
        leaf::Swap_Referenced_Objects_PN(c, b);
        if (Sort_Key_Of_Slot(b) < Sort_Key_Of_Slot(a)) {
            leaf::Swap_Referenced_Objects_PN(b, a);
        }
    }
}
REIMPL_REPLACE(0x140175300, Sort_Three_Objects_By_Info_Key);

// ---- 0x14019f0d0 ------------------------------------------------------------
// Original name unknown. Assignment for a DynamicVectorClass-style vector of
// 12-byte elements: data at +8, count at +0x10, capacity word at +0x14 (31-bit
// capacity; bit 31 is an owner flag). The destination's capacity word becomes
// the source's word (the two xor/btr steps reduce to a copy). If the capacity
// is non-zero the destination is reserved with 0x14019f6a0(dst, cap, 0, true)
// and the elements and count are copied. A zero capacity leaves the count
// unchanged, as in the original.
struct Triple_Vector {
    std::uint8_t Pad_00[8];
    void* Data_08;
    std::int32_t Count_10;
    std::uint32_t Capacity_14;
};
static_assert(offsetof(Triple_Vector, Data_08) == 0x8);
static_assert(offsetof(Triple_Vector, Count_10) == 0x10);
static_assert(offsetof(Triple_Vector, Capacity_14) == 0x14);

struct Triple_Element {
    std::uint32_t X_00;
    std::uint32_t Y_04;
    std::uint32_t Z_08;
};
static_assert(sizeof(Triple_Element) == 0xc);

void* Assign_Triple_Vector(void* dst_v, void* src_v) {
    if (dst_v == src_v) {
        return dst_v;
    }
    auto* dst = static_cast<Triple_Vector*>(dst_v);
    auto* src = static_cast<Triple_Vector*>(src_v);
    foundation::free_dynamic_vector_storage(dst_v);
    dst->Capacity_14 = src->Capacity_14;
    const std::int32_t cap = static_cast<std::int32_t>(dst->Capacity_14 << 1) >> 1;
    if (cap == 0) {
        return dst_v;
    }
    leaf::Resize_Vector3_Vector_CE(dst_v, cap, false, true);
    for (std::int32_t i = 0; i < src->Count_10; ++i) {
        static_cast<Triple_Element*>(dst->Data_08)[i] = static_cast<Triple_Element*>(src->Data_08)[i];
    }
    dst->Count_10 = src->Count_10;
    return dst_v;
}
REIMPL_REPLACE(0x14019f0d0, Assign_Triple_Vector);

// ---- 0x1401a5180 ------------------------------------------------------------
// Original name unknown. Reads a 0x40-byte record from the stream through
// 0x140220730(stream, buffer, 0x40, 0) and copies its fields into the object.
// Words are copied as raw dwords (floats are bit copies); the two byte fields
// take the low byte of record words 0x24 and 0x2c. The destination has no
// word at 0x34 and the record's 0x34/0x38/0x3c words land at 0x38/0x3c/0x40.
struct Record_Source {
    std::uint32_t Word_00;
    std::uint32_t Word_04;
    std::uint32_t Word_08;
    std::uint32_t Word_0c;
    std::uint32_t Word_10;
    std::uint32_t Word_14;
    std::uint32_t Word_18;
    std::uint32_t Word_1c;
    std::uint32_t Word_20;
    std::uint32_t Word_24;
    std::uint32_t Word_28;
    std::uint32_t Word_2c;
    std::uint32_t Word_30;
    std::uint32_t Word_34;
    std::uint32_t Word_38;
    std::uint32_t Word_3c;
};
static_assert(sizeof(Record_Source) == 0x40);

struct Record_Dest {
    std::uint32_t Word_00;
    std::uint32_t Word_04;
    std::uint32_t Word_08;
    std::uint32_t Word_0c;
    std::uint32_t Word_10;
    std::uint32_t Word_14;
    std::uint32_t Word_18;
    std::uint32_t Word_1c;
    std::uint32_t Word_20;
    std::uint8_t Byte_24;
    std::uint8_t Pad_25[3];
    std::uint32_t Word_28;
    std::uint8_t Byte_2c;
    std::uint8_t Pad_2d[3];
    std::uint32_t Word_30;
    std::uint8_t Pad_34[4];
    std::uint32_t Word_38;
    std::uint32_t Word_3c;
    std::uint32_t Word_40;
};
static_assert(offsetof(Record_Dest, Byte_24) == 0x24);
static_assert(offsetof(Record_Dest, Word_28) == 0x28);
static_assert(offsetof(Record_Dest, Byte_2c) == 0x2c);
static_assert(offsetof(Record_Dest, Word_30) == 0x30);
static_assert(offsetof(Record_Dest, Word_38) == 0x38);
static_assert(offsetof(Record_Dest, Word_40) == 0x40);

bool Read_Record_64_Into_Fields(void* self, void* stream) {
    Record_Source source{};
    const bool ok = static_cast<ChunkReaderClass*>(stream)->Read(&source, 0x40, nullptr);
    auto* dst = static_cast<Record_Dest*>(self);
    dst->Word_00 = source.Word_00;
    dst->Word_04 = source.Word_04;
    dst->Word_08 = source.Word_08;
    dst->Word_0c = source.Word_0c;
    dst->Word_10 = source.Word_10;
    dst->Word_14 = source.Word_14;
    dst->Word_18 = source.Word_18;
    dst->Word_1c = source.Word_1c;
    dst->Word_20 = source.Word_20;
    dst->Byte_24 = static_cast<std::uint8_t>(source.Word_24);
    dst->Word_28 = source.Word_28;
    dst->Byte_2c = static_cast<std::uint8_t>(source.Word_2c);
    dst->Word_30 = source.Word_30;
    dst->Word_38 = source.Word_34;
    dst->Word_3c = source.Word_38;
    dst->Word_40 = source.Word_3c;
    return ok;
}
REIMPL_REPLACE(0x1401a5180, Read_Record_64_Into_Fields);
extern "C" bool Owned_Read_Legacy_Particle_Bounds(void* object,void* stream){return Read_Record_64_Into_Fields(object,stream);}

// ---- 0x1401a8420 ------------------------------------------------------------
// Original name unknown. Searches a list of `count` entries for `needle`. When
// mode (dword at +0) is 0, entries are fixed-size byte records of `stride`
// bytes at +8 and are compared with memcmp (0x14076c5d0); otherwise the array
// at +8 holds pointers that are compared by identity. Returns true when found.
struct Needle_List {
    std::int32_t Mode_00;
    std::uint8_t Pad_04[4];
    std::uint8_t* Base_08;
    std::uint32_t Stride_10;
    std::uint32_t Count_14;
};
static_assert(offsetof(Needle_List, Base_08) == 0x8);
static_assert(offsetof(Needle_List, Stride_10) == 0x10);
static_assert(offsetof(Needle_List, Count_14) == 0x14);





// ---- 0x1401c3530 ------------------------------------------------------------
// Original name unknown. Copies three names held by the object into the three
// string arguments (two std::string at +0x1308 and +0x1328, one std::wstring at
// +0x1348; each copy skipped when the destination is the member itself) using
// the game's assign routines, and returns the dword at +0x1300.
struct Name_Owner_3530 {
    std::uint8_t Pad_0000[0x1300];
    std::uint32_t Result_1300;
    std::uint8_t Pad_1304[4];
    Name_Storage Name_A_1308;
    Name_Storage Name_B_1328;
    Name_Storage Wide_1348;
};
static_assert(offsetof(Name_Owner_3530, Result_1300) == 0x1300);
static_assert(offsetof(Name_Owner_3530, Name_A_1308) == 0x1308);
static_assert(offsetof(Name_Owner_3530, Name_B_1328) == 0x1328);
static_assert(offsetof(Name_Owner_3530, Wide_1348) == 0x1348);

std::uint32_t Copy_Three_Names_Return_Result(void* self, void* out_a, void* out_b, void* out_wide) {
    auto* owner = static_cast<Name_Owner_3530*>(self);
    if (out_a != &owner->Name_A_1308) {
        leaf::Assign_String_TA(out_a, static_cast<const char*>(Name_Data<0xf>(owner->Name_A_1308)),
                           owner->Name_A_1308.Size_10);
    }
    if (out_b != &owner->Name_B_1328) {
        leaf::Assign_String_TA(out_b, static_cast<const char*>(Name_Data<0xf>(owner->Name_B_1328)),
                           owner->Name_B_1328.Size_10);
    }
    if (out_wide != &owner->Wide_1348) {
        leaf::Assign_Wide_Text_TC(out_wide, static_cast<const wchar_t*>(Name_Data<7>(owner->Wide_1348)),
                           owner->Wide_1348.Size_10);
    }
    return owner->Result_1300;
}
REIMPL_REPLACE(0x1401c3530, Copy_Three_Names_Return_Result);

// ---- 0x1401ebab0 ------------------------------------------------------------
// Original name unknown. Calls vtable slot 5 (+0x28) of every element of the
// vector of 0x90-byte records at +0x138 (begin) / +0x140 (end), passing
// (element, this+0x128). The count is re-derived on each pass.
struct Element_List_Owner {
    std::uint8_t Pad_000[0x128];
    std::uint8_t Context_128[0x10];
    std::uint8_t* Elements_138;
    std::uint8_t* Elements_140;
};
static_assert(offsetof(Element_List_Owner, Context_128) == 0x128);
static_assert(offsetof(Element_List_Owner, Elements_138) == 0x138);
static_assert(offsetof(Element_List_Owner, Elements_140) == 0x140);

std::int64_t Element_List_Count(const Element_List_Owner* owner) {
    return (reinterpret_cast<std::intptr_t>(owner->Elements_140) -
            reinterpret_cast<std::intptr_t>(owner->Elements_138)) / 0x90;
}

void Call_Slot5_On_Each_Element(void* self) {
    engine::ui::Restore_Custom_Image_Border_Color(self);
}
REIMPL_REPLACE(0x1401ebab0, Call_Slot5_On_Each_Element);

// ---- 0x1401f97b0 ------------------------------------------------------------
// Original name unknown. Adds addend to dst component by component and clamps
// each sum to [0, 1], stores the result in dst and in out, and returns out.
// The clamp is the original comiss/minss sequence: a sum below zero gives 0,
// otherwise minss(1.0, sum), which yields the sum itself when it is NaN.
float Clamp_Unit_Of_Sum(float sum) {
    if (0.0f > sum) {
        return 0.0f;
    }
    return (1.0f < sum) ? 1.0f : sum;
}

float* Add_Clamp_Unit_Vec4(float* dst, float* out, const float* addend) {
    float results[4];
    for (int i = 0; i < 4; ++i) {
        results[i] = Clamp_Unit_Of_Sum(addend[i] + dst[i]);
        dst[i] = results[i];
    }
    for (int i = 0; i < 4; ++i) {
        out[i] = results[i];
    }
    return out;
}
REIMPL_REPLACE(0x1401f97b0, Add_Clamp_Unit_Vec4);

}  // namespace
namespace leaf { std::uint8_t Check_All_Items_With_Arg_Entry(void* self, void* arg) { return Check_All_Items_With_Arg(self, arg); } }  // 0x140171e00

namespace engine::ui {std::uint32_t Query_Tooltip(void* self,void* window,void* control,void* text){return ::Copy_Three_Names_Return_Result(self,window,control,text);}}
