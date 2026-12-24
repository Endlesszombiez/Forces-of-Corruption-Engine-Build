// Leaf group ft: a text assignment into a game string field, an element count
// of 24-byte records, and a float fraction helper. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"

namespace leaf_ft {
namespace {

// ---- 0x14014aa80 -----------------------------------------------------------
// Original name unknown. Measures the NUL-terminated text and assigns it to the
// game-owned std::string at +0xc8 through string::assign(ptr, length) at
// 0x140022730, returning that routine's result (the string pointer). The original
// tail-jumps, so the callee's rax is returned.
struct Text_Holder_C8 {
    std::uint8_t pad_00[0xc8];
    statics::GameString name_c8;
};
static_assert(offsetof(Text_Holder_C8, name_c8) == 0xc8);

void* Assign_Text_To_Field_C8(void* self, const char* text) {
    std::uint64_t length = 0;
    while (text[length] != '\0') {
        ++length;
    }
    auto* holder = static_cast<Text_Holder_C8*>(self);
    return static_cast<void*>(leaf::Assign_String_TA(static_cast<void*>(&holder->name_c8), text, length));
}

// ---- 0x14014e7b0 -----------------------------------------------------------
// Original name unknown. Element count of a vector of 24-byte records: the
// begin pointer is at +0 and the end pointer at +8, and the result is
// (end - begin) / 24 with signed division (the original's magic-number multiply
// is the compiler's expansion of that division).
struct Record_Range_24 {
    std::uint8_t* begin;
    std::uint8_t* end;
};

std::ptrdiff_t Count_24_Byte_Records(void* range) {
    auto* records = static_cast<Record_Range_24*>(range);
    return (records->end - records->begin) / 24;
}

// ---- 0x14014f870 -----------------------------------------------------------
// Original name unknown. Computes a fraction from the owner's float at +0x2e0
// (owner pointer at +0x20) minus this object's float at +0x148, stores that
// difference at +0x14c, and returns a scaled value:
//   - when 0 < start (+0x150) and start < span, the done flag (+0xe4) is set;
//   - when the done flag is set, the result is 0.0;
//   - otherwise, when 0 < start, the result is 0.0 if start < span, else
//     ((start - span) / start) * base (+0xb0);
//   - otherwise the result is base.
// Comparisons written as 0.0 < x and x < y keep the NaN behavior of the original's
// comiss/jbe sequence (an unordered compare fails the condition).
struct Owner_Value_2E0 {
    std::uint8_t pad_00[0x2e0];
    float value_2e0;
};
static_assert(offsetof(Owner_Value_2E0, value_2e0) == 0x2e0);

struct Fraction_Object {
    std::uint8_t pad_00[0x20];
    Owner_Value_2E0* owner;     // +0x20
    std::uint8_t pad_28[0x88];  // +0x28 .. +0xaf
    float base_value;           // +0xb0
    std::uint8_t pad_b4[0x30];  // +0xb4 .. +0xe3
    std::uint8_t done;          // +0xe4
    std::uint8_t pad_e5[0x63];  // +0xe5 .. +0x147
    float offset_148;           // +0x148
    float span_14c;             // +0x14c
    float start_150;            // +0x150
};
static_assert(offsetof(Fraction_Object, owner) == 0x20);
static_assert(offsetof(Fraction_Object, base_value) == 0xb0);
static_assert(offsetof(Fraction_Object, done) == 0xe4);
static_assert(offsetof(Fraction_Object, offset_148) == 0x148);
static_assert(offsetof(Fraction_Object, span_14c) == 0x14c);
static_assert(offsetof(Fraction_Object, start_150) == 0x150);

float Scaled_Remaining_Fraction(void* self) {
    auto* object = static_cast<Fraction_Object*>(self);
    const float start = object->start_150;
    const float span = object->owner->value_2e0 - object->offset_148;
    object->span_14c = span;
    if (0.0f < start && start < span) {
        object->done = 1;
    }
    if (object->done != 0) {
        return 0.0f;
    }
    float result = object->base_value;
    if (0.0f < start) {
        if (start < span) {
            return 0.0f;
        }
        result = ((start - span) / start) * result;
    }
    return result;
}

}  // namespace
}  // namespace leaf_ft

REIMPL_REPLACE(0x14014aa80, leaf_ft::Assign_Text_To_Field_C8);
REIMPL_REPLACE(0x14014e7b0, leaf_ft::Count_24_Byte_Records);
REIMPL_REPLACE(0x14014f870, leaf_ft::Scaled_Remaining_Fraction);
