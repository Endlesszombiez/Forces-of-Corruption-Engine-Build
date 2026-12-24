#include "game/ui/component_texture.hpp"
// Leaf group ex: keyed table lookups, count and pointer getters and a flag
// getter. Original names are unknown for all of them; the names describe what
// each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <bit>
#include <cstdint>

#include "game/statics/static_templates.hpp"

namespace leaf_ex {
namespace {

// One 0x50-byte record of the keyed tables at 0x14033e540 and 0x14033e5a0. The
// key is the qword at +0x20 and the value the qword at +0x48.
struct Keyed_Record_20 {
    std::uint8_t Unknown00[0x20];
    std::uint64_t Key_20;
    std::uint8_t Unknown28[0x20];
    std::uint64_t Value_48;
};
static_assert(sizeof(Keyed_Record_20) == 0x50);
static_assert(offsetof(Keyed_Record_20, Key_20) == 0x20);
static_assert(offsetof(Keyed_Record_20, Value_48) == 0x48);

// Owner of the table used by 0x14033e540: records at +0x5c0, count at +0x5c8,
// default value at +0x548.
struct Keyed_Owner_540 {
    std::uint8_t Unknown00[0x548];
    std::uint64_t Default_548;
    std::uint8_t Unknown550[0x5c0 - 0x550];
    Keyed_Record_20* Records_5C0;
    std::int32_t Count_5C8;
};
static_assert(offsetof(Keyed_Owner_540, Default_548) == 0x548);
static_assert(offsetof(Keyed_Owner_540, Records_5C0) == 0x5c0);
static_assert(offsetof(Keyed_Owner_540, Count_5C8) == 0x5c8);

// Owner of the table used by 0x14033e5a0: records at +0x5a8, count at +0x5b0,
// default value at +0x520.
struct Keyed_Owner_5A0 {
    std::uint8_t Unknown00[0x520];
    std::uint64_t Default_520;
    std::uint8_t Unknown528[0x5a8 - 0x528];
    Keyed_Record_20* Records_5A8;
    std::int32_t Count_5B0;
};
static_assert(offsetof(Keyed_Owner_5A0, Default_520) == 0x520);
static_assert(offsetof(Keyed_Owner_5A0, Records_5A8) == 0x5a8);
static_assert(offsetof(Keyed_Owner_5A0, Count_5B0) == 0x5b0);

// One 0x50-byte record of the table used by 0x14033e920. The key is the qword at
// +0x40 and the value the qword at +0x48.
struct Keyed_Record_40 {
    std::uint8_t Unknown00[0x40];
    std::uint64_t Key_40;
    std::uint64_t Value_48;
};
static_assert(sizeof(Keyed_Record_40) == 0x50);
static_assert(offsetof(Keyed_Record_40, Key_40) == 0x40);
static_assert(offsetof(Keyed_Record_40, Value_48) == 0x48);

// Owner of the table used by 0x14033e920: default value at +0x2310, records from
// +0x2320 (begin) to +0x2328 (end).
struct Keyed_Owner_920 {
    std::uint8_t Unknown00[0x2310];
    std::uint64_t Default_2310;
    std::uint8_t Unknown2318[0x2320 - 0x2318];
    Keyed_Record_40* Begin_2320;
    Keyed_Record_40* End_2328;
};
static_assert(offsetof(Keyed_Owner_920, Default_2310) == 0x2310);
static_assert(offsetof(Keyed_Owner_920, Begin_2320) == 0x2320);
static_assert(offsetof(Keyed_Owner_920, End_2328) == 0x2328);

// Three (begin, end, capacity) vectors of 0x18-byte triples at +0x2ef0.
struct Vector_Triple {
    std::uint64_t Begin_00;
    std::uint64_t End_08;
    std::uint8_t Unknown10[8];
};
static_assert(sizeof(Vector_Triple) == 0x18);

struct Triple_Owner {
    std::uint8_t Unknown00[0x2ef0];
    Vector_Triple Vectors_2EF0[3];
};
static_assert(offsetof(Triple_Owner, Vectors_2EF0) == 0x2ef0);

// Pairs of (pointer, qword) at +0x2098, count at +0x20a0.
struct Pointer_Pair {
    void* First_00;
    std::uint8_t Unknown08[8];
};
static_assert(sizeof(Pointer_Pair) == 0x10);

struct Pointer_Pair_Owner {
    std::uint8_t Unknown00[0x2098];
    Pointer_Pair* Pairs_2098;
    std::int32_t Count_20A0;
};
static_assert(offsetof(Pointer_Pair_Owner, Pairs_2098) == 0x2098);
static_assert(offsetof(Pointer_Pair_Owner, Count_20A0) == 0x20a0);

// The record held at +0x80 with a flag byte at +0x3e4.
struct Flag_Record {
    std::uint8_t Unknown00[0x3e4];
    std::uint8_t Flags_3E4;
};
static_assert(offsetof(Flag_Record, Flags_3E4) == 0x3e4);

struct Flag_Owner {
    std::uint8_t Unknown00[0x80];
    Flag_Record* Record_80;
};
static_assert(offsetof(Flag_Owner, Record_80) == 0x80);

// Shared body of the two keyed lookups at 0x14033e540 and 0x14033e5a0. A zero
// key or an empty table gives the default without searching; otherwise the first
// record whose key matches supplies the value.
std::uint64_t Find_Keyed_Value(const Keyed_Record_20* records, std::int32_t count,
                               std::uint64_t fallback, std::uint64_t key) {
    if (key != 0 && count >= 1) {
        for (std::int32_t i = 0; i < count; ++i) {
            if (records[i].Key_20 == key) return records[i].Value_48;
        }
    }
    return fallback;
}

}  // namespace

// Original name unknown. Takes the element count of one of three vectors of
// 32-byte elements: for index 0 to 2 it returns (end - begin) >> 5 (arithmetic
// shift, so a negative difference stays negative). Any other index gives 0. The
// index is unsigned (the original compares it with jbe).
std::int64_t Get_Vector_Count_32_Byte_Element(void* self, std::uint32_t index) {
    if (index > 2) return 0;
    auto* owner = static_cast<Triple_Owner*>(self);
    const Vector_Triple& vector = owner->Vectors_2EF0[index];
    return static_cast<std::int64_t>(vector.End_08 - vector.Begin_00) >> 5;
}

// Original name unknown. Keyed lookup in the table at +0x5c0 (count +0x5c8) with
// the default at +0x548. See Find_Keyed_Value.
std::uint64_t Find_Keyed_Value_540(void* self, std::uint64_t key) {
    auto* owner = static_cast<Keyed_Owner_540*>(self);
    return Find_Keyed_Value(owner->Records_5C0, owner->Count_5C8, owner->Default_548, key);
}

// Original name unknown. Keyed lookup in the table at +0x5a8 (count +0x5b0) with
// the default at +0x520. See Find_Keyed_Value.
std::uint64_t Find_Keyed_Value_5A0(void* self, std::uint64_t key) {
    auto* owner = static_cast<Keyed_Owner_5A0*>(self);
    return Find_Keyed_Value(owner->Records_5A8, owner->Count_5B0, owner->Default_520, key);
}

// Original name unknown. Keyed lookup over the records from +0x2320 to +0x2328,
// key at +0x40. Unlike the two lookups above, this one has no zero-key test: a
// record whose key is zero matches a zero key, as in the original.
std::uint64_t Find_Keyed_Value_920(void* self, std::uint64_t key) {
    auto* owner = static_cast<Keyed_Owner_920*>(self);
    const Keyed_Record_40* records = owner->Begin_2320;
    // Preserve the original signed byte quotient and unsigned loop comparison.
    // The index wraps at 32 bits; zero keys are searched like every other key.
    const auto byte_count = std::bit_cast<std::int64_t>(
        reinterpret_cast<std::uint64_t>(owner->End_2328) -
        reinterpret_cast<std::uint64_t>(records));
    const auto count = static_cast<std::uint64_t>(byte_count / 0x50);
    if (count != 0) {
        std::uint32_t i = 0;
        do {
            if (records[i].Key_40 == key) return records[i].Value_48;
            ++i;
        } while (static_cast<std::uint64_t>(i) < count);
    }
    return owner->Default_2310;
}

// Original name unknown. Returns the first qword of pair `index` of the array at
// +0x2098, or null when the count at +0x20a0 is zero or the index is outside
// 0 to count-1 (a negative index is rejected by the js test).
void* Get_Pair_First_Or_Null(void* self, std::int32_t index) {
    auto* owner = static_cast<Pointer_Pair_Owner*>(self);
    if (owner->Count_20A0 == 0) return nullptr;
    if (index < 0 || index >= owner->Count_20A0) return nullptr;
    return owner->Pairs_2098[index].First_00;
}

// Original name unknown. Returns the flag bit 0 of the record at +0x80 as a
// dword, or 1 when there is no record.
std::uint32_t Get_Record_Flag_Bit_Or_True(void* self) {
    auto* owner = static_cast<Flag_Owner*>(self);
    if (owner->Record_80 != nullptr) return owner->Record_80->Flags_3E4 & 1u;
    return 1;
}

}  // namespace leaf_ex

REIMPL_REPLACE(0x14033e2e0, leaf_ex::Get_Vector_Count_32_Byte_Element);
REIMPL_REPLACE(0x14033e540, leaf_ex::Find_Keyed_Value_540);
REIMPL_REPLACE(0x14033e5a0, leaf_ex::Find_Keyed_Value_5A0);
REIMPL_REPLACE(0x14033e6c0, leaf_ex::Get_Pair_First_Or_Null);
REIMPL_REPLACE(0x14033e920, leaf_ex::Find_Keyed_Value_920);
// The record string getter (vector of std::string at +0x40 of the record at +0x80).
REIMPL_REPLACE(0x14034c950, (statics::String_Element_Or_Null<0x40>));
REIMPL_REPLACE(0x14034ced0, leaf_ex::Get_Record_Flag_Bit_Or_True);

namespace engine::ui {std::uint32_t Component_Pixel_Snap(void* p){return leaf_ex::Get_Record_Flag_Bit_Or_True(p);}}
