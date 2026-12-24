// Leaf group fz: default parameter block for lightning and the copy of 0x30-byte
// named records. Original names are unknown; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"

// Recovered in leaf_a (float4.cpp) as the entry point for 0x1401f93e0.
float* Float4_From_Bytes(float* out, std::int32_t a, std::int32_t b, std::int32_t c, std::int32_t d);

namespace leaf {
namespace {

// MSVC std::string layout at +8 of a record: 16 bytes of buffer or heap pointer,
// then size and capacity.
struct Text_Field {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(Text_Field) == 0x20);

// ---- 0x140482370 -----------------------------------------------------------
// Original name unknown. Assigns "Default" to +0x30 and "lightning_default.tga"
// to +0x50, then stores float constants (given here as bit patterns), two
// 4-dword colours from 0x1401f93e0 (the first with 100, 100, 0xff, 0xff, the
// second with zeros) and the remaining defaults. The qword at +0xc0 stores 0.3f
// with a zero high dword.
struct Lightning_Params {
    std::uint8_t Pad_0[0x30];
    Text_Field Name_30;
    Text_Field Texture_50;
    std::uint64_t Field_70;
    std::uint32_t Float_78;
    std::uint32_t Float_7c;
    std::uint32_t Float_80;
    std::uint32_t Float_84;
    std::uint32_t Float_88;
    std::uint32_t Float_8c;
    std::uint32_t Color_90[4];
    std::uint32_t Color_a0[4];
    std::uint32_t Float_b0;
    std::uint32_t Float_b4;
    std::int32_t Int_b8;
    std::uint32_t Float_bc;
    std::uint32_t Float_c0;
    std::uint32_t High_c4;
    std::uint64_t Field_c8;
    std::uint16_t Field_d0;
};
static_assert(offsetof(Lightning_Params, Name_30) == 0x30);
static_assert(offsetof(Lightning_Params, Texture_50) == 0x50);
static_assert(offsetof(Lightning_Params, Field_70) == 0x70);
static_assert(offsetof(Lightning_Params, Float_78) == 0x78);
static_assert(offsetof(Lightning_Params, Float_8c) == 0x8c);
static_assert(offsetof(Lightning_Params, Color_90) == 0x90);
static_assert(offsetof(Lightning_Params, Color_a0) == 0xa0);
static_assert(offsetof(Lightning_Params, Float_b0) == 0xb0);
static_assert(offsetof(Lightning_Params, Int_b8) == 0xb8);
static_assert(offsetof(Lightning_Params, Float_c0) == 0xc0);
static_assert(offsetof(Lightning_Params, Field_c8) == 0xc8);
static_assert(offsetof(Lightning_Params, Field_d0) == 0xd0);

// ---- 0x1404c6780 and 0x1404c6830 -------------------------------------------
// Original names unknown. Both copy the records in [first, last) to dest: the
// key at +0, the text at +8, the dword at +0x28 and the byte at +0x2c. Each
// destination text is first zeroed (size 0, capacity 0xf, first qword 0) and
// then assigned from the source text unless the two texts are the same object.
// The first returns the end of the destination range, the second returns
// nothing.
struct Named_Record {
    std::uint64_t Key_0;
    Text_Field Text_8;
    std::int32_t Value_28;
    std::uint8_t Flag_2c;
    std::uint8_t Pad_2d[3];
};
static_assert(sizeof(Named_Record) == 0x30);
static_assert(offsetof(Named_Record, Text_8) == 8);
static_assert(offsetof(Named_Record, Value_28) == 0x28);
static_assert(offsetof(Named_Record, Flag_2c) == 0x2c);

void Copy_One_Named_Record(const Named_Record* source, Named_Record* dest) {
    dest->Text_8.Size = 0;
    dest->Text_8.Capacity = 0xf;
    dest->Text_8.Pointer = nullptr;
    dest->Key_0 = source->Key_0;
    if (&dest->Text_8 != &source->Text_8) {
        const char* text = source->Text_8.Capacity > 0xf ? source->Text_8.Pointer : source->Text_8.Buffer;
        leaf::Assign_String_TA(static_cast<void*>(&dest->Text_8), text, source->Text_8.Size);
    }
    dest->Value_28 = source->Value_28;
    dest->Flag_2c = source->Flag_2c;
}

}  // namespace

// ---- entry points ------------------------------------------------------------

void Reset_Lightning_Default_Params(void* self) {
    auto* params = static_cast<Lightning_Params*>(self);
    leaf::Assign_String_TA(static_cast<void*>(&params->Name_30), "Default",
                       std::size_t{7});
    leaf::Assign_String_TA(static_cast<void*>(&params->Texture_50),
                       "lightning_default.tga", std::size_t{0x15});
    params->Float_78 = 0x40a00000u;  // 5.0f
    params->Float_7c = 0x41a00000u;  // 20.0f
    params->Field_70 = 0;
    params->Float_80 = 0x3ecccccdu;  // 0.4f
    params->Float_84 = 0x3ecccccdu;  // 0.4f
    params->Float_88 = 0x3ecccccdu;  // 0.4f
    params->Float_8c = 0x41200000u;  // 10.0f

    alignas(16) std::uint8_t colour[16];
    const auto* first = reinterpret_cast<const std::uint32_t*>(
        Float4_From_Bytes(reinterpret_cast<float*>(colour), 100, 100, 0xff, 0xff));
    params->Color_90[0] = first[0];
    params->Color_90[1] = first[1];
    params->Color_90[2] = first[2];
    params->Color_90[3] = first[3];
    tiny::Do_Nothing();

    const auto* second = reinterpret_cast<const std::uint32_t*>(
        Float4_From_Bytes(reinterpret_cast<float*>(colour), 0, 0, 0, 0));
    params->Color_a0[0] = second[0];
    params->Color_a0[1] = second[1];
    params->Color_a0[2] = second[2];
    params->Color_a0[3] = second[3];
    tiny::Do_Nothing();

    params->Float_b0 = 0x3f800000u;  // 1.0f
    params->Float_b4 = 0x40400000u;  // 3.0f
    params->Int_b8 = 10;
    params->Float_bc = 0x3d4ccccdu;  // 0.05f
    params->Float_c0 = 0x3e99999au;  // 0.3f
    params->High_c4 = 0;
    params->Field_c8 = 0;
    params->Field_d0 = 0;
}

void* Copy_Named_Records_Return_End(void* /*unused*/, const void* first, const void* last, void* dest) {
    const auto* source = static_cast<const Named_Record*>(first);
    const auto* end = static_cast<const Named_Record*>(last);
    auto* out = static_cast<Named_Record*>(dest);
    for (; source != end; ++source, ++out) {
        Copy_One_Named_Record(source, out);
    }
    return out;
}

void Copy_Named_Records(void* /*unused*/, const void* first, const void* last, void* dest) {
    const auto* source = static_cast<const Named_Record*>(first);
    const auto* end = static_cast<const Named_Record*>(last);
    auto* out = static_cast<Named_Record*>(dest);
    for (; source != end; ++source, ++out) {
        Copy_One_Named_Record(source, out);
    }
}

}  // namespace leaf

REIMPL_REPLACE(0x140482370, leaf::Reset_Lightning_Default_Params);
REIMPL_REPLACE(0x1404c6780, leaf::Copy_Named_Records_Return_End);
REIMPL_REPLACE(0x1404c6830, leaf::Copy_Named_Records);
