#include <bit>
#include "game/ui/video_options.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/window_state.hpp"
// Leaf group je: never-assigned small routines whose direct callees are all
// recovered. Original names are unknown for all of them; the names here describe
// the behaviour. REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// SSE minss/maxss return the second operand unless the first compares strictly
// less (greater): minss dst, src is dst < src ? dst : src. A NaN therefore
// yields the second operand.
float Min_Ss(float first, float second) {
    return first < second ? first : second;
}

float Max_Ss(float first, float second) {
    return first > second ? first : second;
}

// The chained `and` of the original's boolean results. Every call is made before
// the chain is combined, so no call is skipped.
bool And_Result(bool accumulated, bool next) {
    return accumulated && next;
}

std::uint32_t Float_Bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

float Crt_Fabs(float value) {
    return static_cast<float>(foundation::Absolute(static_cast<double>(value)));
}

float Crt_Sqrt(float value) {
    return foundation::Square_Root(value);
}

float Crt_Acos(float value) {
    return reimpl::call<float>(0x1407823c8, value);
}

float Crt_Cos(float angle) {
    return foundation::Cosine(angle);
}

float Crt_Sin(float angle) {
    return foundation::Sine(angle);
}

// Shared 32-bit LCG used by the random helpers (state at 0x140a13e20; the
// multiplier and increment are .rdata constants 0x140851168 and 0x14085116c).
constexpr std::uint32_t kLcgMultiplier = 0x41c64e6du;
constexpr std::uint32_t kLcgIncrement = 0xbdfu;

// ---- 0x140036f10: is any axis gap over the limit? ----------------------------
// Two axis pairs are tested in order. A pair is used only when its flag bytes
// are set. In each pair the two candidate values (int at dc/e0, float at
// f4/f8 or 118/11c) are compared by distance to their float partner, the
// nearer one is taken, and its gap to the int is compared with the .data
// float at 0x140b169f4; the count at +0x114 (or +0xf0) must reach 500.
struct Axis_Gap_Object_JE {
    std::uintptr_t Pointer_00;
    std::uintptr_t Pointer_08;
    std::uint8_t Pad_10[0xdc - 0x10];
    std::int32_t Int_dc;
    std::int32_t Int_e0;
    std::uint8_t Pad_e4[0xef - 0xe4];
    std::uint8_t Flag_ef;
    std::uint32_t Count_f0;
    float Float_f4;
    float Float_f8;
    std::uint8_t Pad_fc[0x111 - 0xfc];
    std::uint8_t Flag_111;
    std::uint8_t Pad_112[0x114 - 0x112];
    std::uint32_t Count_114;
    float Float_118;
    float Float_11c;
    std::uint8_t Flag_120;
    std::uint8_t Flag_121;
};
static_assert(offsetof(Axis_Gap_Object_JE, Int_dc) == 0xdc);
static_assert(offsetof(Axis_Gap_Object_JE, Flag_ef) == 0xef);
static_assert(offsetof(Axis_Gap_Object_JE, Count_f0) == 0xf0);
static_assert(offsetof(Axis_Gap_Object_JE, Float_f8) == 0xf8);
static_assert(offsetof(Axis_Gap_Object_JE, Flag_111) == 0x111);
static_assert(offsetof(Axis_Gap_Object_JE, Count_114) == 0x114);
static_assert(offsetof(Axis_Gap_Object_JE, Float_11c) == 0x11c);
static_assert(offsetof(Axis_Gap_Object_JE, Flag_120) == 0x120);
static_assert(offsetof(Axis_Gap_Object_JE, Flag_121) == 0x121);

bool Pair_Gap_Over_Limit_JE(float first, float second, std::int32_t int_dc, std::int32_t int_e0,
                            std::uint32_t count) {
    const float limit = *engine::config::Game_Constants_Field<float,0x11f4>();
    const float dist_first = Crt_Fabs(first - static_cast<float>(int_dc));
    const float dist_second = Crt_Fabs(second - static_cast<float>(int_e0));
    // jbe: taken (use the second candidate) unless dist_first > dist_second.
    std::int32_t int_value = int_dc;
    float float_value = first;
    if (!(dist_first > dist_second)) {
        int_value = int_e0;
        float_value = second;
    }
    const float gap = Crt_Fabs(float_value - static_cast<float>(int_value));
    return gap > limit && count >= 500u;
}

bool Axis_Gap_Over_Limit_JE(void* self) {
    auto* object = static_cast<Axis_Gap_Object_JE*>(self);
    if (object->Pointer_00 != 0 || object->Pointer_08 != 0) {
        return false;
    }
    if (object->Flag_120 == 1 && object->Flag_111 == 1 &&
        Pair_Gap_Over_Limit_JE(object->Float_118, object->Float_11c, object->Int_dc, object->Int_e0,
                               object->Count_114)) {
        return true;
    }
    if (object->Flag_121 == 1 && object->Flag_ef == 1 &&
        Pair_Gap_Over_Limit_JE(object->Float_f4, object->Float_f8, object->Int_dc, object->Int_e0,
                               object->Count_f0)) {
        return true;
    }
    return false;
}

// ---- 0x1400c3b10: erase one 0x108-byte record, keeping the order -------------
// The list stores 0x108-byte records at +0x8 with the count at +0x10. Bit 31 of
// +0x14 selects a single memmove of the tail; otherwise each tail record is
// assigned to its predecessor with the record copy 0x14007b720. The count drops
// by one. An index outside [0, count) changes nothing and returns false.
struct Record108_JE {
    std::uint8_t Bytes[0x108];
};
static_assert(sizeof(Record108_JE) == 0x108);

struct Record108_List_JE {
    std::uint8_t Pad_00[0x8];
    Record108_JE* Records_08;
    std::int32_t Count_10;
    std::uint32_t Flags_14;
};
static_assert(offsetof(Record108_List_JE, Records_08) == 0x8);
static_assert(offsetof(Record108_List_JE, Count_10) == 0x10);
static_assert(offsetof(Record108_List_JE, Flags_14) == 0x14);

bool Erase_Record108_Keep_Order_JE(void* self, std::int32_t index) {
    auto* list = static_cast<Record108_List_JE*>(self);
    const std::int32_t count = list->Count_10;
    if (index < 0 || index >= count) {
        return false;
    }
    const std::int32_t tail = count - index - 1;
    if (tail != 0) {
        if ((list->Flags_14 & 0x80000000u) != 0) {
            reimpl::call<void*>(0x14076bd80, &list->Records_08[index], &list->Records_08[index + 1],
                                static_cast<std::uint64_t>(tail) * 0x108u);
        } else {
            for (std::int32_t k = 0; k < tail; ++k) {
                leaf::Assign_Wide_Record_CB(&list->Records_08[index + k], &list->Records_08[index + 1 + k]);
            }
        }
    }
    list->Count_10 = count - 1;
    return true;
}

// ---- 0x14015da10: 4x4 matrix from a scale and two angle terms ----------------
// params[0] is the divisor (1/x scale), params[1] an angle, params[2] a factor
// and params[3] a second angle. Each angle uses cos/sin only when its float
// exponent is above 0x1d000000 (otherwise cos is 1 and sin is the angle itself).
// Row-major output: [0]=inv*cosA, [1]=inv*sinA, [3]=p2*cosB*scale,
// [4]=-0.0, [5]=inv*cosA, [7]=p2*sinB*scale, the rest identity.
bool Angle_Exponent_Is_Large_JE(float value) {
    return (Float_Bits(value) & 0x7f800000u) > 0x1d000000u;
}

void Build_Scaled_Angle_Matrix_JE(const float* params, float scale, float* out) {
    if (out == nullptr) {
        return;
    }
    const float divisor = params[0];
    const float angle_a = params[1];
    const float factor = params[2];
    const float angle_b = params[3];
    const float inverse = 1.0f / divisor;
    const float cos_a = Angle_Exponent_Is_Large_JE(angle_a) ? Crt_Cos(angle_a) : 1.0f;
    const float sin_a = Angle_Exponent_Is_Large_JE(angle_a) ? Crt_Sin(angle_a) : angle_a;
    const float cos_b = Angle_Exponent_Is_Large_JE(angle_b) ? Crt_Cos(angle_b) : 1.0f;
    const float sin_b = Angle_Exponent_Is_Large_JE(angle_b) ? Crt_Sin(angle_b) : angle_b;
    out[0] = inverse * cos_a;
    out[1] = inverse * sin_a;
    out[2] = 0.0f;
    out[3] = factor * cos_b * scale;
    out[4] = -0.0f;
    out[5] = inverse * cos_a;
    out[6] = 0.0f;
    out[7] = factor * sin_b * scale;
    out[8] = 0.0f;
    out[9] = 0.0f;
    out[10] = 1.0f;
    out[11] = 0.0f;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}

// ---- 0x14016ca50: order three 0x1c-byte records by their float key ----------
// Records: two words, five dwords and the float key at +0x18. The sorting network
// swaps the first two when key2 > key1, then the last two when key3 > key2, and
// (only after that swap) the first two again when key3 > key1. The comparisons
// are strict, so a NaN never swaps.
struct Keyed_Record_JE {
    std::uint16_t Word_00;
    std::uint16_t Word_02;
    std::uint32_t Dwords_04[5];
    float Key_18;
};
static_assert(sizeof(Keyed_Record_JE) == 0x1c);
static_assert(offsetof(Keyed_Record_JE, Key_18) == 0x18);

void Swap_Keyed_Record_JE(Keyed_Record_JE* first, Keyed_Record_JE* second) {
    const Keyed_Record_JE saved = *first;
    *first = *second;
    *second = saved;
}

void Order_Three_By_Key_JE(Keyed_Record_JE* first, Keyed_Record_JE* second, Keyed_Record_JE* third) {
    if (second->Key_18 > first->Key_18) {
        Swap_Keyed_Record_JE(first, second);
    }
    const float third_key = third->Key_18;
    if (third_key > second->Key_18) {
        Swap_Keyed_Record_JE(second, third);
        if (third_key > first->Key_18) {
            Swap_Keyed_Record_JE(first, second);
        }
    }
}

// ---- 0x14016fe70 and 0x14016ffd0: chunk writers for a record with a vector ----
// Chunk 0 holds three micro chunks (2, 3, 4) with the object's fields at +0x18,
// +0x20 and +0x28; chunk 1 holds one micro chunk (5) per element of the vector at
// +0 (begin) and +8 (end). The element is written as eight bytes.
struct Byte_Float_Element_JE {
    std::uint8_t Flag_00;
    std::uint8_t Pad_01[3];
    float Value_04;
};
static_assert(sizeof(Byte_Float_Element_JE) == 8);

struct Byte_Float_Object_JE {
    Byte_Float_Element_JE* Begin_00;
    Byte_Float_Element_JE* End_08;
    std::uint8_t Pad_10[0x18 - 0x10];
    std::uint8_t Flag_18;
    std::uint8_t Pad_19[0x20 - 0x19];
    std::uint8_t Flag_20;
    std::uint8_t Pad_21[0x28 - 0x21];
    std::uint32_t Dword_28;
};
static_assert(offsetof(Byte_Float_Object_JE, Flag_18) == 0x18);
static_assert(offsetof(Byte_Float_Object_JE, Flag_20) == 0x20);
static_assert(offsetof(Byte_Float_Object_JE, Dword_28) == 0x28);

bool Write_Byte_Fields_Flag_Floats_JE(void* object, void* stream) {
    auto* record = static_cast<Byte_Float_Object_JE*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    bool ok = writer->Begin_Chunk(0);
    ok = And_Result(ok, writer->Begin_Micro_Chunk(2));
    ok = And_Result(ok, writer->Write(&record->Flag_18, 1, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->Begin_Micro_Chunk(3));
    ok = And_Result(ok, writer->Write(&record->Flag_20, 1, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->Begin_Micro_Chunk(4));
    ok = And_Result(ok, writer->Write(&record->Dword_28, 4, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->End_Chunk());
    ok = And_Result(ok, writer->Begin_Chunk(1));
    for (std::size_t i = 0; i < static_cast<std::size_t>(record->End_08 - record->Begin_00); ++i) {
        Byte_Float_Element_JE element{};
        element.Flag_00 = record->Begin_00[i].Flag_00;
        element.Value_04 = record->Begin_00[i].Value_04;
        ok = And_Result(ok, writer->Begin_Micro_Chunk(5));
        ok = And_Result(ok, writer->Write(&element, 8, nullptr));
        ok = And_Result(ok, writer->End_Micro_Chunk());
    }
    ok = And_Result(ok, writer->End_Chunk());
    return ok;
}

struct Float_Pair_Element_JE {
    float First_00;
    float Second_04;
};
static_assert(sizeof(Float_Pair_Element_JE) == 8);

struct Float_Pair_Object_JE {
    Float_Pair_Element_JE* Begin_00;
    Float_Pair_Element_JE* End_08;
    std::uint8_t Pad_10[0x18 - 0x10];
    std::uint32_t Dword_18;
    std::uint32_t Dword_1c;  // not written by this routine; kept for layout
    std::uint32_t Dword_20;
    std::uint8_t Pad_24[0x28 - 0x24];
    std::uint32_t Dword_28;
};
static_assert(offsetof(Float_Pair_Object_JE, Dword_18) == 0x18);
static_assert(offsetof(Float_Pair_Object_JE, Dword_20) == 0x20);
static_assert(offsetof(Float_Pair_Object_JE, Dword_28) == 0x28);

bool Write_Dword_Fields_Float_Pairs_JE(void* object, void* stream) {
    auto* record = static_cast<Float_Pair_Object_JE*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    bool ok = writer->Begin_Chunk(0);
    ok = And_Result(ok, writer->Begin_Micro_Chunk(2));
    ok = And_Result(ok, writer->Write(&record->Dword_18, 4, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->Begin_Micro_Chunk(3));
    ok = And_Result(ok, writer->Write(&record->Dword_20, 4, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->Begin_Micro_Chunk(4));
    ok = And_Result(ok, writer->Write(&record->Dword_28, 4, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->End_Chunk());
    ok = And_Result(ok, writer->Begin_Chunk(1));
    for (std::size_t i = 0; i < static_cast<std::size_t>(record->End_08 - record->Begin_00); ++i) {
        Float_Pair_Element_JE element{};
        element.First_00 = record->Begin_00[i].First_00;
        element.Second_04 = record->Begin_00[i].Second_04;
        ok = And_Result(ok, writer->Begin_Micro_Chunk(5));
        ok = And_Result(ok, writer->Write(&element, 8, nullptr));
        ok = And_Result(ok, writer->End_Micro_Chunk());
    }
    ok = And_Result(ok, writer->End_Chunk());
    return ok;
}

// ---- 0x1401785d0: collect the distinct qualifying modes -----------------------
// Reads the mode source (object at 0x140a6d3e0 -> +0x458 -> count at +0x14), keeps
// each element whose kind (+0xc) is 0x16, width >= 800, height >= 600 and
// width >= height, and copies (width, height, +8) into a new array unless an
// identical triple is already there. The array is allocated with the game's
// operator new; the stored count is returned through `count`. Returns null when
// there are no sources or the allocation fails.
using Mode_Triple_JE=engine::ui::Video_Resolution;
static_assert(sizeof(Mode_Triple_JE) == 0xc);

struct Mode_Source_JE {
    std::uint8_t Pad_00[0x14];
    std::uint32_t Count_14;
};
static_assert(offsetof(Mode_Source_JE, Count_14) == 0x14);

struct Mode_Manager_JE {
    std::uint8_t Pad_000[0x458];
    void* Source_458;
};
static_assert(offsetof(Mode_Manager_JE, Source_458) == 0x458);

struct Mode_Record_JE {
    std::uint32_t Width_0;
    std::uint32_t Height_4;
    std::uint32_t Extra_8;
    std::uint32_t Kind_c;
};
static_assert(sizeof(Mode_Record_JE) == 0x10);

void* Collect_Unique_Mode_Triples_JE(std::int32_t* count) {
    *count = 0;
    auto* manager = static_cast<Mode_Manager_JE*>(*engine::graphics::Display_Field<void*,0x50>());
    const std::uint32_t total = static_cast<Mode_Source_JE*>(manager->Source_458)->Count_14;
    if (total == 0) {
        return nullptr;
    }
    const std::uint64_t bytes = static_cast<std::uint64_t>(total) * 0xc;
    void* storage = foundation::Allocate(bytes);
    if (storage == nullptr) {
        return nullptr;
    }
    auto* triples = static_cast<Mode_Triple_JE*>(storage);
    std::int32_t stored = 0;
    for (std::uint32_t index = 0; index < total; ++index) {
        auto* record = static_cast<Mode_Record_JE*>(leaf::Get_Element_Address_By_Mode_Entry(manager->Source_458, index));
        if (record->Kind_c != 0x16u || record->Width_0 < 800u || record->Height_4 < 600u ||
            record->Width_0 < record->Height_4) {
            continue;
        }
        bool duplicate = false;
        for (std::int32_t k = 0; k < stored; ++k) {
            if (std::bit_cast<std::uint32_t>(triples[k].Width) == record->Width_0 && std::bit_cast<std::uint32_t>(triples[k].Height) == record->Height_4 &&
                std::bit_cast<std::uint32_t>(triples[k].Refresh) == record->Extra_8) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            triples[stored].Width = std::bit_cast<std::int32_t>(record->Width_0);
            triples[stored].Height = std::bit_cast<std::int32_t>(record->Height_4);
            triples[stored].Refresh = std::bit_cast<std::int32_t>(record->Extra_8);
            ++stored;
            *count = stored;
        }
    }
    return storage;
}

// ---- 0x14019bdd0: min and max over a list of point spans ----------------------
// The outer vector holds 0x30-byte spans (begin at +0, end at +8) of float3
// points. Starting from +-1e18, each axis keeps the running minimum (out
// min_out, if non-null) and maximum (out max_out, if non-null).
struct Vec3_JE {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vec3_JE) == 0xc);

struct Point_Span_JE {
    Vec3_JE* Begin_00;
    Vec3_JE* End_08;
    std::uint8_t Pad_10[0x30 - 0x10];
};
static_assert(sizeof(Point_Span_JE) == 0x30);

struct Span_List_JE {
    Point_Span_JE* Begin_00;
    Point_Span_JE* End_08;
};

void Bounds_Of_Point_Spans_JE(void* self, float* min_out, float* max_out) {
    engine::graphics::Polygon_Bounds(self,min_out,max_out);
}

// ---- 0x1401a2740: save a bounds record (chunks 0x1201, 0x1202, 0x1203) --------
// Chunk 0x1201: the two float3 vectors (micro ids 0 and 1), then micro 2 holds
// the element count of the 10-byte list and micro 3 the element count of the
// 2-byte list (both 4 bytes). Chunk 0x1202 writes count*10 bytes of the 10-byte
// list; chunk 0x1203 writes count*2 bytes of the 2-byte list. Every call's result
// is ignored and the routine returns true.
struct Entry10_JE {
    std::uint8_t Bytes[10];
};
static_assert(sizeof(Entry10_JE) == 10);

struct Entry2_JE {
    std::uint16_t Word;
};
static_assert(sizeof(Entry2_JE) == 2);

struct Bounds_Lists_JE {
    Vec3_JE Min_00;
    Vec3_JE Extent_0c;
    Entry10_JE* Begin_18;
    Entry10_JE* End_20;
    std::uint8_t Pad_28[0x30 - 0x28];
    Entry2_JE* Begin_30;
    Entry2_JE* End_38;
};
static_assert(offsetof(Bounds_Lists_JE, Extent_0c) == 0xc);
static_assert(offsetof(Bounds_Lists_JE, Begin_18) == 0x18);
static_assert(offsetof(Bounds_Lists_JE, End_20) == 0x20);
static_assert(offsetof(Bounds_Lists_JE, Begin_30) == 0x30);
static_assert(offsetof(Bounds_Lists_JE, End_38) == 0x38);

bool Save_Bounds_Lists_JE(void* object, void* stream) {
    auto* lists = static_cast<Bounds_Lists_JE*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    writer->Begin_Chunk(0x1201);
    leaf::Write_Vector3_Micro_Chunk(stream, 0, &lists->Min_00);
    leaf::Write_Vector3_Micro_Chunk(stream, 1, &lists->Extent_0c);
    const std::int32_t count10 = static_cast<std::int32_t>(lists->End_20 - lists->Begin_18);
    writer->Begin_Micro_Chunk(2);
    writer->Write(&count10, 4, nullptr);
    writer->End_Micro_Chunk();
    const std::int32_t count2 = static_cast<std::int32_t>(lists->End_38 - lists->Begin_30);
    writer->Begin_Micro_Chunk(3);
    writer->Write(&count2, 4, nullptr);
    writer->End_Micro_Chunk();
    writer->End_Chunk();
    writer->Begin_Chunk(0x1202);
    writer->Write(lists->Begin_18, count10 * 10, nullptr);
    writer->End_Chunk();
    writer->Begin_Chunk(0x1203);
    writer->Write(lists->Begin_30, count2 * 2, nullptr);
    writer->End_Chunk();
    return true;
}

// ---- 0x1401a4fe0: load a bounds record (chunk 0x1100 with 0x1101 payload) -----
// The 0x40-byte payload is read into a local block and split into three pairs of
// floats: out min is min(first, second) and out max is max(first, second) per
// component, using the SSE operand order. The exact field copies follow the
// original. The local block is zeroed here; the original reads stack bytes when
// the 0x1101 chunk is absent.
struct Bounds_Payload_JE {
    std::uint32_t Id_00;
    float Lo_04;
    float Lo_08;
    float Lo_0c;
    float Hi_10;
    float Hi_14;
    float Hi_18;
    float Extent_1c;
    float Scale_20;
    std::uint8_t Flag_24;
    std::uint8_t Pad_25[3];
    std::uint32_t Dword_28;
    std::uint8_t Flag_2c;
    std::uint8_t Pad_2d[3];
    std::uint32_t Dword_30;
    std::uint32_t Dword_34;
    std::uint32_t Dword_38;
    std::uint32_t Dword_3c;
};
static_assert(sizeof(Bounds_Payload_JE) == 0x40);
static_assert(offsetof(Bounds_Payload_JE, Hi_10) == 0x10);
static_assert(offsetof(Bounds_Payload_JE, Dword_30) == 0x30);

struct Bounds_Record_JE {
    std::uint32_t Id_00;
    float Min_04;
    float Min_08;
    float Min_0c;
    float Max_10;
    float Max_14;
    float Max_18;
    float Extent_1c;
    float Scale_20;
    std::uint8_t Flag_24;
    std::uint8_t Pad_25[3];
    std::uint32_t Dword_28;
    std::uint8_t Flag_2c;
    std::uint8_t Pad_2d[3];
    std::uint32_t Dword_30;
    std::uint8_t Pad_34[4];
    std::uint32_t Dword_38;
    std::uint32_t Dword_3c;
    std::uint32_t Dword_40;
};
static_assert(sizeof(Bounds_Record_JE) == 0x44);
static_assert(offsetof(Bounds_Record_JE, Dword_40) == 0x40);

bool Load_Bounds_Record_JE(void* object, void* stream) {
    auto* record = static_cast<Bounds_Record_JE*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(stream);
    reader->Open_Chunk();
    if (reader->Cur_Chunk_Id() != 0x1100u) {
        reader->Close_Chunk();
        return false;
    }
    Bounds_Payload_JE payload{};
    bool more = reader->Open_Chunk();
    while (more) {
        if (reader->Cur_Chunk_Id() == 0x1101u) {
            reader->Read(&payload, 0x40, nullptr);
        }
        reader->Close_Chunk();
        more = reader->Open_Chunk();
    }
    reader->Close_Chunk();

    const float min_04 = Min_Ss(payload.Hi_10, payload.Lo_04);
    const float min_08 = Min_Ss(payload.Hi_14, payload.Lo_08);
    const float min_0c = Min_Ss(payload.Hi_18, payload.Lo_0c);
    const float max_10 = Max_Ss(payload.Hi_10, payload.Lo_04);
    const float max_14 = Max_Ss(payload.Hi_14, payload.Lo_08);
    const float max_18 = Max_Ss(payload.Hi_18, payload.Lo_0c);

    record->Id_00 = payload.Id_00;
    record->Min_04 = min_04;
    record->Min_08 = min_08;
    record->Min_0c = min_0c;
    record->Max_10 = max_10;
    record->Max_14 = max_14;
    record->Max_18 = max_18;
    record->Extent_1c = payload.Extent_1c;
    record->Scale_20 = payload.Scale_20;
    record->Flag_24 = payload.Flag_24;
    record->Dword_28 = payload.Dword_28;
    record->Flag_2c = payload.Flag_2c;
    record->Dword_30 = payload.Dword_30;
    record->Dword_38 = payload.Dword_34;
    record->Dword_3c = payload.Dword_38;
    record->Dword_40 = payload.Dword_3c;
    return true;
}

// ---- 0x1401a5ce0: random point inside a box -----------------------------------
// Three LCG steps (state written back each step). Component i uses the value
// from the i-th step: x from the last, y from the middle, z from the first,
// each as ((value >> 10) & 0x7fff) * (1/32767) * (max - min) + min.
struct Random_Box_JE {
    std::uint32_t Pad_00;
    float Min_04;
    float Min_08;
    float Min_0c;
    float Max_10;
    float Max_14;
    float Max_18;
};
static_assert(sizeof(Random_Box_JE) == 0x1c);

float* Random_Point_In_Box_JE(void* self, float* out) {
    auto* box = static_cast<Random_Box_JE*>(self);
    std::uint32_t& state = *foundation::Free_Random_State_Field<std::uint32_t>();
    const std::uint32_t step1 = state * kLcgMultiplier + kLcgIncrement;
    state = step1;
    const std::uint32_t step2 = step1 * kLcgMultiplier + kLcgIncrement;
    state = step2;
    const std::uint32_t step3 = step2 * kLcgMultiplier + kLcgIncrement;
    state = step3;
    const float scale = (0x1.0002p-15f);
    const float range_x = box->Max_10 - box->Min_04;
    const float range_y = box->Max_14 - box->Min_08;
    const float range_z = box->Max_18 - box->Min_0c;
    out[0] = static_cast<float>((step3 >> 10) & 0x7fffu) * scale * range_x + box->Min_04;
    out[1] = static_cast<float>((step2 >> 10) & 0x7fffu) * scale * range_y + box->Min_08;
    out[2] = static_cast<float>((step1 >> 10) & 0x7fffu) * scale * range_z + box->Min_0c;
    return out;
}

// ---- 0x1401a61f0: random rotated offset ---------------------------------------
// Four LCG steps unless the flag byte at +0x2c is set (then only three). The
// values come from steps 1..3 (plus step 4 for the flag-clear case). The offset
// is rotated about Z by an angle from step 1 through the matrix routine 0x1400480f0.
struct Random_Spin_Object_JE {
    std::uint8_t Pad_00[0x28];
    float Float_28;
    std::uint8_t Flag_2c;
    std::uint8_t Pad_2d[3];
    float Float_30;
    float Float_34;
};
static_assert(offsetof(Random_Spin_Object_JE, Float_28) == 0x28);
static_assert(offsetof(Random_Spin_Object_JE, Flag_2c) == 0x2c);
static_assert(offsetof(Random_Spin_Object_JE, Float_30) == 0x30);
static_assert(offsetof(Random_Spin_Object_JE, Float_34) == 0x34);

float* Random_Rotated_Offset_JE(void* self, float* out) {
    auto* object = static_cast<Random_Spin_Object_JE*>(self);
    std::uint32_t& state = *foundation::Free_Random_State_Field<std::uint32_t>();
    const float scale = (0x1.0002p-15f);
    const float per_unit_a = (0x1.0002p-16f);
    const float per_unit_b = (0x1.9222dap-13f);
    const std::uint32_t step1 = state * kLcgMultiplier + kLcgIncrement;
    state = step1;
    const std::uint32_t step2 = step1 * kLcgMultiplier + kLcgIncrement;
    const std::uint32_t step3 = step2 * kLcgMultiplier + kLcgIncrement;
    state = step3;

    float factor = static_cast<float>((step2 >> 10) & 0x7fffu) * object->Float_34 * per_unit_a;
    const float step3_scaled = static_cast<float>((step3 >> 10) & 0x7fffu) * scale;
    if (!(step3_scaled >= 0.5f)) {
        factor = 1.0f - factor;
    }
    const float quad = factor * 4.0f;
    float weight = (quad * factor - quad) + 1.0f;
    weight = weight * object->Float_28;
    if (object->Flag_2c == 0) {
        const std::uint32_t step4 = step3 * kLcgMultiplier + kLcgIncrement;
        state = step4;
        weight = static_cast<float>((step4 >> 10) & 0x7fffu) * scale * weight;
    }
    const float angle = static_cast<float>((step1 >> 10) & 0x7fffu) * per_unit_b;

    float matrix[12] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
    };
    leaf::Rotate_Matrix_Z_BP(matrix, angle);
    out[2] = factor * object->Float_30;
    out[1] = weight * matrix[5] + matrix[7];
    out[0] = weight * matrix[1] + matrix[3];
    return out;
}

// ---- 0x140206f20: erase the entry whose two keys match ------------------------
// The first pointer array (+0xf0, count at +0xf8) is searched for `first` with
// the second array (+0x108) matching `second` at the same index. A match is
// removed from the first array (memmove when bit 31 of +0xfc is set, else a
// forward shift), the count drops, and the vector at +0x100 erases the same
// index (its own data is the second array).
struct Pair_List_JE {
    std::uint8_t Pad_00[0xf0];
    void** First_f0;
    std::int32_t Count_f8;
    std::uint32_t Flags_fc;
    std::uint8_t Vector_100[0x8];
    void** Second_108;
};
static_assert(offsetof(Pair_List_JE, First_f0) == 0xf0);
static_assert(offsetof(Pair_List_JE, Count_f8) == 0xf8);
static_assert(offsetof(Pair_List_JE, Flags_fc) == 0xfc);
static_assert(offsetof(Pair_List_JE, Vector_100) == 0x100);
static_assert(offsetof(Pair_List_JE, Second_108) == 0x108);



// ---- 0x14020c000: squared-distance class of a sphere against an oriented box --
// The sphere centre (param 3, [0..2]) relative to the box centre (param 1) is
// transformed by the 3x4 rotation rows in param 2. Along each local axis the
// excess beyond the box half-extent is squared and summed; the result is 8 when
// the sphere radius squared is at least that sum, and 2 otherwise.
float Squared_Excess_JE(float value, float center, float extent) {
    const float low = center - extent;
    if (!(low > value)) {
        const float high = center + extent;
        if (!(value > high)) {
            return 0.0f;
        }
        const float excess = value - high;
        return excess * excess;
    }
    const float excess = value - low;
    return excess * excess;
}

std::uint32_t Sphere_Box_Classify_JE(const float* box, const float* transform, const float* sphere) {
    const float dx = sphere[0] - box[0];
    const float dy = sphere[1] - box[1];
    const float dz = sphere[2] - box[2];
    float local_x = dy * transform[1];
    local_x += dx * transform[0];
    local_x += dz * transform[2];
    local_x += box[0];
    float local_y = dx * transform[4];
    local_y += dy * transform[5];
    local_y += dz * transform[6];
    local_y += box[1];
    float local_z = dx * transform[8];
    local_z += dy * transform[9];
    local_z += dz * transform[10];
    local_z += box[2];

    float sum = 0.0f;
    sum += Squared_Excess_JE(local_x, box[0], box[3]);
    sum += Squared_Excess_JE(local_y, box[1], box[4]);
    sum += Squared_Excess_JE(local_z, box[2], box[5]);
    const float radius_squared = sphere[3] * sphere[3];
    return radius_squared >= sum ? 8u : 2u;
}

// ---- 0x1402128d0: save a list of int32 pairs ----------------------------------
// Chunk 0 holds micro 0 with the count. For each pair, chunk 1 holds micro 1
// (first int) and micro 2 (second int). A final empty chunk 2 closes the list.
// Every call's result is combined and returned.
struct Int_Pair_JE {
    std::int32_t First;
    std::int32_t Second;
};
static_assert(sizeof(Int_Pair_JE) == 8);

struct Int_Pair_List_JE {
    std::uint8_t Pad_00[0x8];
    Int_Pair_JE* Pairs_08;
    std::int32_t Count_10;
};
static_assert(offsetof(Int_Pair_List_JE, Pairs_08) == 0x8);
static_assert(offsetof(Int_Pair_List_JE, Count_10) == 0x10);

bool Save_Pair_List_JE(void* self, void* stream) {
    auto* list = static_cast<Int_Pair_List_JE*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(stream);
    const std::int32_t count = list->Count_10;
    bool ok = writer->Begin_Chunk(0);
    ok = And_Result(ok, writer->Begin_Micro_Chunk(0));
    ok = And_Result(ok, writer->Write(&count, 4, nullptr));
    ok = And_Result(ok, writer->End_Micro_Chunk());
    ok = And_Result(ok, writer->End_Chunk());
    for (std::int32_t i = 0; i < list->Count_10; ++i) {
        ok = And_Result(ok, writer->Begin_Chunk(1));
        ok = And_Result(ok, writer->Begin_Micro_Chunk(1));
        ok = And_Result(ok, writer->Write(&list->Pairs_08[i].First, 4, nullptr));
        ok = And_Result(ok, writer->End_Micro_Chunk());
        ok = And_Result(ok, writer->Begin_Micro_Chunk(2));
        ok = And_Result(ok, writer->Write(&list->Pairs_08[i].Second, 4, nullptr));
        ok = And_Result(ok, writer->End_Micro_Chunk());
        ok = And_Result(ok, writer->End_Chunk());
    }
    ok = And_Result(ok, writer->Begin_Chunk(2));
    ok = And_Result(ok, writer->End_Chunk());
    return ok;
}

// ---- 0x14022e950: erase the global record whose key (+8) matches --------------
// Global 16-byte records at 0x140a155a0 with the count at 0x140a155a8 and the
// bit-31 flag at 0x140a155ac, as in 0x140206f20. Nothing changes when no record
// matches.
struct Keyed_Entry16_JE {
    std::int32_t Word_0;
    std::int32_t Word_4;
    std::int32_t Key_8;
    std::int32_t Word_c;
};
static_assert(sizeof(Keyed_Entry16_JE) == 0x10);



// ---- 0x140233fe0: unit quaternion to axis and angle ---------------------------
// Quaternion (x, y, z, w) at param 1. When w > 1 and |q|^2 != 0 it is normalized
// first. The angle is 2 * acos(w), written to param 3 when non-null. The axis is
// (x, y, z) / sqrt(1 - w^2), skipped when sqrt is below 0.001 (it is then written
// unscaled), written to param 2 when non-null.
void Quaternion_To_Axis_Angle_JE(const float* quat, float* axis, float* angle) {
    float x = quat[0];
    float y = quat[1];
    float z = quat[2];
    float w = quat[3];
    if (1.0f < w) {
        const float norm_squared = y * y + x * x + z * z + w * w;
        if (!(norm_squared == 0.0f)) {
            const float inverse_length = 1.0f / Crt_Sqrt(norm_squared);
            x = x * inverse_length;
            y = y * inverse_length;
            z = z * inverse_length;
            w = w * inverse_length;
        }
    }
    if (angle != nullptr) {
        *angle = Crt_Acos(w) * 2.0f;
    }
    if (axis != nullptr) {
        const float sin_half = Crt_Sqrt(1.0f - w * w);
        if (!(0.001f > sin_half)) {
            const float inverse_sin = 1.0f / sin_half;
            z = z * inverse_sin;
            y = y * inverse_sin;
            x = x * inverse_sin;
        }
        axis[2] = z;
        axis[1] = y;
        axis[0] = x;
    }
}

// ---- 0x14017f080: refresh the gate bytes from the object pointers -------------
// Each gate byte is cleared unless its object pointer is set and the qword the
// original tests there is set (+0x38 or +0x70). The last step tail-calls the mode
// routine 0x14013f1d0 with 0 or 1; the caller ignores the result, so the routine
// is called and its value dropped.


// Native 3D playback updates: game/audio/sample_playback.cpp.

// ---- 0x1400ce460: dispatch a dialog event by its type and control name --------
// The event holds an int32 type at +0 and a text at +8 (inline when the capacity
// at +0x20 is below 0x10, otherwise the pointer stored there) with its length at
// +0x18. The routine runs only when leaf::Back_Entry_Has_Id accepts the dialog id.
// Type 0 closes the load dialog (tail call). Type 1 reads the save list for
// IDC_LOAD_GAME_BUTTON and closes the dialog for IDC_LOAD_CANCEL_BUTTON (the image
// text 0x1407ffb88). Type 10 reads the save list for IDC_SAVE_GAME_LIST (tail call).
struct Dialog_Event_JE {
    std::int32_t Type_00;
    std::uint8_t Pad_04[4];
    std::uint8_t Inline_08[0x10];
    std::uint64_t Length_18;
    std::uint64_t Capacity_20;
};
static_assert(offsetof(Dialog_Event_JE, Inline_08) == 0x8);
static_assert(offsetof(Dialog_Event_JE, Length_18) == 0x18);
static_assert(offsetof(Dialog_Event_JE, Capacity_20) == 0x20);

const char* Dialog_Event_Text_JE(const Dialog_Event_JE* event) {
    if (event->Capacity_20 >= 0x10) {
        return *reinterpret_cast<const char* const*>(event->Inline_08);
    }
    return reinterpret_cast<const char*>(event->Inline_08);
}

// "IDC_LOAD_GAME_BUTTON" (20 bytes) as the original compares it: qword, qword, dword.
bool Text_Is_Load_Game_Button_JE(const Dialog_Event_JE* event) {
    if (event->Length_18 != 0x14u) {
        return false;
    }
    const char* text = Dialog_Event_Text_JE(event);
    std::uint64_t head = 0;
    std::uint64_t middle = 0;
    std::uint32_t tail = 0;
    std::memcpy(&head, text, sizeof head);
    std::memcpy(&middle, text + 8, sizeof middle);
    std::memcpy(&tail, text + 16, sizeof tail);
    return head == 0x44414f4c5f434449u && middle == 0x55425f454d41475fu && tail == 0x4e4f5454u;
}

// "IDC_SAVE_GAME_LIST" (18 bytes): qword, qword, word.
bool Text_Is_Save_Game_List_JE(const Dialog_Event_JE* event) {
    if (event->Length_18 != 0x12u) {
        return false;
    }
    const char* text = Dialog_Event_Text_JE(event);
    std::uint64_t head = 0;
    std::uint64_t middle = 0;
    std::uint16_t tail = 0;
    std::memcpy(&head, text, sizeof head);
    std::memcpy(&middle, text + 8, sizeof middle);
    std::memcpy(&tail, text + 16, sizeof tail);
    return head == 0x455641535f434449u && middle == 0x494c5f454d41475fu && tail == 0x5453u;
}

void Dispatch_Dialog_Event_JE(void* self) {
    auto* event = static_cast<Dialog_Event_JE*>(self);
    if (!leaf::Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11adc))) {
        return;
    }
    const std::int32_t type = event->Type_00;
    if (type == 0) {
        leaf::Close_Load_Game_Dialog_CW();
        return;
    }
    if (type == 1) {
        if (Text_Is_Load_Game_Button_JE(event)) {
            leaf::Read_Save_Game_List_Control_Entry();
        }
        if (event->Length_18 == 0x16u &&
            foundation::Compare_Byte_Spans( Dialog_Event_Text_JE(event), reimpl::at<const char>(0x1407ffb88), 0x16) == 0) {
            leaf::Close_Load_Game_Dialog_CW();
        }
        return;
    }
    if (type == 10) {
        if (Text_Is_Save_Game_List_JE(event)) {
            leaf::Read_Save_Game_List_Control_Entry();
        }
    }
}

}  // namespace

// Registration: the address of each recovered routine.
REIMPL_REPLACE(0x140036f10, Axis_Gap_Over_Limit_JE);
REIMPL_REPLACE(0x1400c3b10, Erase_Record108_Keep_Order_JE);
REIMPL_REPLACE(0x14015da10, Build_Scaled_Angle_Matrix_JE);
REIMPL_REPLACE(0x14016ca50, Order_Three_By_Key_JE);
REIMPL_REPLACE(0x14016fe70, Write_Byte_Fields_Flag_Floats_JE);
REIMPL_REPLACE(0x14016ffd0, Write_Dword_Fields_Float_Pairs_JE);
REIMPL_REPLACE(0x1401785d0, Collect_Unique_Mode_Triples_JE);
REIMPL_REPLACE(0x1401a2740, Save_Bounds_Lists_JE);
REIMPL_REPLACE(0x1401a4fe0, Load_Bounds_Record_JE);
extern "C" bool Owned_Load_Particle_Bounds(void* object,void* stream){return Load_Bounds_Record_JE(object,stream);}
REIMPL_REPLACE(0x1401a5ce0, Random_Point_In_Box_JE);
REIMPL_REPLACE(0x1401a61f0, Random_Rotated_Offset_JE);

REIMPL_REPLACE(0x14020c000, Sphere_Box_Classify_JE);
REIMPL_REPLACE(0x1402128d0, Save_Pair_List_JE);
REIMPL_REPLACE(0x140233fe0, Quaternion_To_Axis_Angle_JE);
REIMPL_REPLACE(0x1400ce460, Dispatch_Dialog_Event_JE);

namespace leaf { bool Erase_Record108_Keep_Order_JE_Entry(void* self, std::int32_t index) { return Erase_Record108_Keep_Order_JE(self, index); } }  // 0x1400c3b10

namespace engine::ui {Video_Resolution* Collect_Video_Resolutions(std::int32_t* count){return static_cast<Video_Resolution*>(Collect_Unique_Mode_Triples_JE(count));}}
