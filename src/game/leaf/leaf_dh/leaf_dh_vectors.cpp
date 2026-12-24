#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_dh/attachment_preference_score.hpp"
// Leaf group dh: routines over a vector of 52-byte (0x34) records and over an
// int32 id table. Original names are unknown; the names describe behavior.

#include "core/hook.hpp"

#include <cstddef>
#include <bit>
#include <cstdint>

namespace leaf_dh {
namespace {

// 52-byte record of the vector at Record52Vector.
struct Record52 {
    std::int32_t Field00;
    std::int32_t Field04;
    std::int32_t Field08;
    std::uint8_t Unknown0c[0xc];
    float Field18;
    std::int32_t Field1c;
    std::int32_t Field20;
    std::int32_t Field24;
    std::int32_t Field28;
    std::uint8_t Unknown2c[0x8];
};
static_assert(sizeof(Record52) == 0x34);
static_assert(offsetof(Record52, Field18) == 0x18);
static_assert(offsetof(Record52, Field1c) == 0x1c);
static_assert(offsetof(Record52, Field28) == 0x28);

// Vector of records: begin at +0, end at +8.
struct Record52Vector {
    Record52* Begin;
    Record52* End;
};
static_assert(offsetof(Record52Vector, End) == 0x8);

struct Quad4 {
    std::int32_t A;
    std::int32_t B;
    std::int32_t C;
    std::int32_t D;
};
static_assert(sizeof(Quad4) == 0x10);

struct Triple {
    std::int32_t X;
    std::int32_t Y;
    std::int32_t Z;
};
static_assert(sizeof(Triple) == 0xc);

// Two int32 vectors: the first at +0x58/+0x60, the second at +0x70/+0x78.
struct IdTable {
    std::uint8_t Unknown00[0x58];
    std::int32_t* FirstBegin58;
    std::int32_t* FirstEnd60;
    std::uint8_t Unknown68[0x8];
    std::int32_t* SecondBegin70;
    std::int32_t* SecondEnd78;
};
static_assert(offsetof(IdTable, FirstBegin58) == 0x58);
static_assert(offsetof(IdTable, FirstEnd60) == 0x60);
static_assert(offsetof(IdTable, SecondBegin70) == 0x70);
static_assert(offsetof(IdTable, SecondEnd78) == 0x78);

// Moves [first, last) forward to dest, one whole record at a time (13 dwords,
// copied in order). Returns the end of the destination range.
Record52* Copy_Record52_Range(Record52* first, Record52* last, Record52* dest) {
    for (; first != last; ++first, ++dest) {
        *dest = *first;
    }
    return dest;
}

std::ptrdiff_t Record_Count(const Record52Vector* vector) {
    return vector->End - vector->Begin;
}

}  // namespace

// 0x14054dd80. Original name unknown. Returns (float)(position + 1) of the
// value in the first table, -1.0f when it is in the second table, and 1e18f
// when it is in neither. The value is compared as int32.
float Find_Id_In_Tables(const IdTable* table, std::int32_t value) {
    // The original compares count bits unsigned and wraps both indices at32 bits.
    const auto* first = table->FirstBegin58;
    const auto first_count = static_cast<std::uint64_t>(std::bit_cast<std::int64_t>(
        reinterpret_cast<std::uint64_t>(table->FirstEnd60) -
        reinterpret_cast<std::uint64_t>(first)) >> 2);
    if (first_count != 0) {
        std::uint32_t i = 0;
        do {
            const auto index = i;
            ++i;
            if (first[index] == value) {
                // Zero-extension before signed64 CVTSI2SS preserves high positions.
                return static_cast<float>(static_cast<std::uint64_t>(i));
            }
        } while (static_cast<std::uint64_t>(i) < first_count);
    }
    const auto* second = table->SecondBegin70;
    const auto second_count = static_cast<std::uint64_t>(std::bit_cast<std::int64_t>(
        reinterpret_cast<std::uint64_t>(table->SecondEnd78) -
        reinterpret_cast<std::uint64_t>(second)) >> 2);
    if (second_count != 0) {
        std::uint32_t i = 0;
        do {
            if (second[i] == value) return -1.0f;
            ++i;
        } while (static_cast<std::uint64_t>(i) < second_count);
    }
    return 1.0e18f;
}

float Attachment_Preference_Score(void* table, std::int32_t value) {
    return Find_Id_In_Tables(static_cast<const IdTable*>(table), value);
}

// 0x14054fd00. Original name unknown. Copies the four dwords at +0x1c, +0x20,
// +0x24 and +0x28 of record[index] into out. When index is out of range,
// out is zeroed (16 bytes). Returns out.
Quad4* Copy_Record52_Quad_Or_Zero(Record52Vector* vector, Quad4* out, std::uint32_t index) {
    const auto count = static_cast<std::uint64_t>(Record_Count(vector));
    if (static_cast<std::uint64_t>(index) < count) {
        const Record52& record = vector->Begin[index];
        out->A = record.Field1c;
        out->B = record.Field20;
        out->C = record.Field24;
        out->D = record.Field28;
    } else {
        out->A = 0;
        out->B = 0;
        out->C = 0;
        out->D = 0;
    }
    return out;
}

// 0x14054ff10. Original name unknown. Returns the float at +0x18 of
// record[index], or 0.0f when index is out of range.
float Get_Record52_Float_18_Or_Zero(Record52Vector* vector, std::uint32_t index) {
    const auto count = static_cast<std::uint64_t>(Record_Count(vector));
    if (static_cast<std::uint64_t>(index) < count) {
        return vector->Begin[index].Field18;
    }
    return 0.0f;
}

// 0x1405506d0. Original name unknown. Clamps both indices into the vector
// (an index at or past the end becomes the last element), then erases the
// records from the smaller index up to the larger one by moving the tail
// down (through 0x14040aef0). Does nothing when the vector is empty or both
// indices name the same element.
void Erase_Record52_Range_Clamped(Record52Vector* vector, std::uint32_t first_index, std::uint32_t last_index) {
    const auto count = static_cast<std::uint64_t>(Record_Count(vector));
    if (count == 0) {
        return;
    }
    if (static_cast<std::uint64_t>(first_index) >= count) {
        first_index = static_cast<std::uint32_t>(count - 1);
    }
    if (static_cast<std::uint64_t>(last_index) >= count) {
        last_index = static_cast<std::uint32_t>(count - 1);
    }
    const std::uint32_t low = (first_index <= last_index) ? first_index : last_index;
    const std::uint32_t high = (first_index <= last_index) ? last_index : first_index;
    Record52* first = vector->Begin + low;
    Record52* last = vector->Begin + high;
    if (first != last) {
        vector->End = Copy_Record52_Range(last, vector->End, first);
    }
}

// 0x140550c60. Original name unknown. When index is in range, copies the
// three dwords at src[0..2] to record[index] at +0, +4 and +8.
void Set_Record52_First_Triple(Record52Vector* vector, std::uint32_t index, const Triple* src) {
    const auto count = static_cast<std::uint64_t>(Record_Count(vector));
    if (static_cast<std::uint64_t>(index) < count) {
        Record52& record = vector->Begin[index];
        record.Field00 = src->X;
        record.Field04 = src->Y;
        record.Field08 = src->Z;
    }
}

// 0x140550cb0. Original name unknown. When index is in range, stores value
// (the third argument arrives in xmm2) at record[index]+0x18.
void Set_Record52_Float_18(Record52Vector* vector, std::uint32_t index, float value) {
    const auto count = static_cast<std::uint64_t>(Record_Count(vector));
    if (static_cast<std::uint64_t>(index) < count) {
        vector->Begin[index].Field18 = value;
    }
}

// 0x140550e20. Original name unknown; it is a forward copy of records from
// [first, last) to dest. The first argument is unused. Returns the end of the
// destination.
Record52* Copy_Record52_Range_Forward(std::uintptr_t /*rcx, unused*/, Record52* first, Record52* last,
                                      Record52* dest) {
    return Copy_Record52_Range(first, last, dest);
}

}  // namespace leaf_dh

REIMPL_REPLACE(0x14054dd80, leaf_dh::Find_Id_In_Tables);
REIMPL_REPLACE(0x14054fd00, leaf_dh::Copy_Record52_Quad_Or_Zero);
REIMPL_REPLACE(0x14054ff10, leaf_dh::Get_Record52_Float_18_Or_Zero);
REIMPL_REPLACE(0x1405506d0, leaf_dh::Erase_Record52_Range_Clamped);
REIMPL_REPLACE(0x140550c60, leaf_dh::Set_Record52_First_Triple);
REIMPL_REPLACE(0x140550cb0, leaf_dh::Set_Record52_Float_18);
REIMPL_REPLACE(0x140550e20, leaf_dh::Copy_Record52_Range_Forward);
namespace leaf { void* Copy_Record52_Quad_KT_Entry(void* self, void* out, std::uint32_t index) { return leaf_dh::Copy_Record52_Quad_Or_Zero(static_cast<leaf_dh::Record52Vector*>(self), static_cast<leaf_dh::Quad4*>(out), index); } } // 0x14054fd00

float LocomotorSubObject::Key_Speed(std::uint32_t index) {
    return leaf_dh::Get_Record52_Float_18_Or_Zero(reinterpret_cast<leaf_dh::Record52Vector*>(this),index);
}
void LocomotorSubObject::Set_Key_Speed(std::uint32_t index,float value) {
    leaf_dh::Set_Record52_Float_18(reinterpret_cast<leaf_dh::Record52Vector*>(this),index,value);
}
