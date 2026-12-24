#include "game/signals/registry.hpp"
// Leaf group fp: flag-gated record updates, record resets and copies, and a
// keyed lookup forwarder. Original names are unknown for all of them; the names
// describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"

namespace leaf_fp {
namespace {

void Zero_Bytes(std::uint8_t* bytes, std::size_t count) {
    std::memset(bytes, 0, count);
}

// ---- 0x140221410 -----------------------------------------------------------
// Registers {generator pointer, index=-1} in the inline map at dispatcher+8.
// The original leaves an expired stack-result address in RAX; callers discard
// it. Registration has no meaningful return value.
void Lookup_Key_Index_Minus_One(void* self, std::uintptr_t key) {
    engine::signals::Register_Generator(self,key);
}

// ---- 0x140226b30 -----------------------------------------------------------
// Original name unknown. True when the pointer at +0x130 is set and the byte at
// +0x138 is nonzero.
struct Pointer_Flag_Owner {
    std::uint8_t Unknown00[0x130];
    void* Pointer_130;
    std::uint8_t Flag_138;
};
static_assert(offsetof(Pointer_Flag_Owner, Pointer_130) == 0x130);
static_assert(offsetof(Pointer_Flag_Owner, Flag_138) == 0x138);

bool Pointer_130_Set_And_Flag_138(const void* self) {
    const auto* owner = static_cast<const Pointer_Flag_Owner*>(self);
    return owner->Pointer_130 != nullptr && owner->Flag_138 != 0;
}

// ---- 0x14022c3b0 -----------------------------------------------------------
// Original name unknown. Resets a 0x54-byte record to zero. The word and byte
// stores at +0x2c and +0x4c clear those two bytes. Fields at +0x14..+0x17 and
// +0x34..+0x37 are not written.
struct Record_A_54 {
    std::uintptr_t Qword_00;
    std::uint8_t Byte_08;
    std::uint8_t Unknown09[0x03];
    std::uint8_t Zeroed_0c[0x08];
    std::uint8_t Unknown14[0x04];
    std::uintptr_t Qword_18;
    std::uintptr_t Qword_20;
    std::int32_t Dword_28;
    std::uint8_t Zeroed_2c[0x02];
    std::int32_t Dword_30;
    std::uint8_t Unknown34[0x04];
    std::uintptr_t Qword_38;
    std::uintptr_t Qword_40;
    std::int32_t Dword_48;
    std::uint8_t Zeroed_4c[0x02];
    std::uint8_t Unknown4e[0x02];
    std::int32_t Dword_50;
};
static_assert(offsetof(Record_A_54, Qword_18) == 0x18);
static_assert(offsetof(Record_A_54, Qword_20) == 0x20);
static_assert(offsetof(Record_A_54, Dword_28) == 0x28);
static_assert(offsetof(Record_A_54, Zeroed_2c) == 0x2c);
static_assert(offsetof(Record_A_54, Dword_30) == 0x30);
static_assert(offsetof(Record_A_54, Qword_38) == 0x38);
static_assert(offsetof(Record_A_54, Qword_40) == 0x40);
static_assert(offsetof(Record_A_54, Dword_48) == 0x48);
static_assert(offsetof(Record_A_54, Zeroed_4c) == 0x4c);
static_assert(offsetof(Record_A_54, Dword_50) == 0x50);

void Reset_Record_A(void* self) {
    auto* record = static_cast<Record_A_54*>(self);
    record->Qword_00 = 0;
    record->Byte_08 = 0;
    Zero_Bytes(record->Zeroed_0c, sizeof record->Zeroed_0c);
    record->Qword_18 = 0;
    record->Qword_20 = 0;
    record->Dword_28 = 0;
    Zero_Bytes(record->Zeroed_2c, sizeof record->Zeroed_2c);
    record->Dword_30 = 0;
    record->Qword_38 = 0;
    record->Qword_40 = 0;
    record->Dword_48 = 0;
    Zero_Bytes(record->Zeroed_4c, sizeof record->Zeroed_4c);
    record->Dword_50 = 0;
}

// ---- 0x14022d2e0 -----------------------------------------------------------
// Original name unknown. Initializes a record: dword -1 at +0x30, zeros in the
// qword/dword fields, dword 3 at +0x54, and the qword store of 0x3f000000 at
// +0x4c, which is the float 0.5 at +0x4c and a zero dword at +0x50.
struct Record_B_5a {
    std::uintptr_t Qword_00;
    std::uint8_t Byte_08;
    std::uint8_t Unknown09[0x03];
    std::uint8_t Zeroed_0c[0x08];
    std::uint8_t Unknown14[0x14];
    std::uintptr_t Qword_28;
    std::int32_t Dword_30;
    std::uint8_t Unknown34[0x04];
    std::uintptr_t Qword_38;
    std::uintptr_t Qword_40;
    std::int32_t Dword_48;
    float Float_4c;
    std::int32_t Dword_50;
    std::int32_t Dword_54;
    std::uint8_t Zeroed_58[0x02];
};
static_assert(offsetof(Record_B_5a, Qword_28) == 0x28);
static_assert(offsetof(Record_B_5a, Dword_30) == 0x30);
static_assert(offsetof(Record_B_5a, Qword_38) == 0x38);
static_assert(offsetof(Record_B_5a, Qword_40) == 0x40);
static_assert(offsetof(Record_B_5a, Dword_48) == 0x48);
static_assert(offsetof(Record_B_5a, Float_4c) == 0x4c);
static_assert(offsetof(Record_B_5a, Dword_50) == 0x50);
static_assert(offsetof(Record_B_5a, Dword_54) == 0x54);
static_assert(offsetof(Record_B_5a, Zeroed_58) == 0x58);

void Init_Record_B(void* self) {
    auto* record = static_cast<Record_B_5a*>(self);
    record->Dword_30 = -1;
    record->Qword_00 = 0;
    record->Byte_08 = 0;
    Zero_Bytes(record->Zeroed_0c, sizeof record->Zeroed_0c);
    record->Qword_28 = 0;
    record->Qword_38 = 0;
    record->Qword_40 = 0;
    record->Dword_48 = 0;
    Zero_Bytes(record->Zeroed_58, sizeof record->Zeroed_58);
    record->Float_4c = 0.5f;  // low dword of the original qword store 0x3f000000
    record->Dword_50 = 0;     // high dword of that qword store
    record->Dword_54 = 3;
}

// ---- 0x14022eed0 -----------------------------------------------------------
// Original name unknown. When neither byte at +0x34 nor +0x35 is set, sets the
// byte at +0x35, zeroes the qword at +0x10 and the dwords at +0x18 and +0x30,
// and returns true. Otherwise returns false.
struct Claim_Owner {
    std::uint8_t Unknown00[0x10];
    std::uintptr_t Qword_10;
    std::int32_t Dword_18;
    std::uint8_t Unknown1c[0x14];
    std::int32_t Dword_30;
    std::uint8_t Flag_34;
    std::uint8_t Flag_35;
};
static_assert(offsetof(Claim_Owner, Qword_10) == 0x10);
static_assert(offsetof(Claim_Owner, Dword_18) == 0x18);
static_assert(offsetof(Claim_Owner, Dword_30) == 0x30);
static_assert(offsetof(Claim_Owner, Flag_34) == 0x34);
static_assert(offsetof(Claim_Owner, Flag_35) == 0x35);

bool Claim_Flag_35_When_Clear(void* self) {
    auto* owner = static_cast<Claim_Owner*>(self);
    if (owner->Flag_34 != 0 || owner->Flag_35 != 0) {
        return false;
    }
    owner->Flag_35 = 1;
    owner->Qword_10 = 0;
    owner->Dword_30 = 0;
    owner->Dword_18 = 0;
    return true;
}

// ---- 0x14022ef50 -----------------------------------------------------------
// Original name unknown. Returns 100 - value * 100 / total, where value is the
// signed dword at +0x10 and total the unsigned dword at +0x14. Returns 0 when
// total is 0. The product wraps in 32 bits and the division is unsigned, as in
// the original.
struct Ratio_Owner {
    std::uint8_t Unknown00[0x10];
    std::int32_t Value_10;
    std::uint32_t Total_14;
};
static_assert(offsetof(Ratio_Owner, Value_10) == 0x10);
static_assert(offsetof(Ratio_Owner, Total_14) == 0x14);

std::int32_t Percent_Remaining(const void* self) {
    const auto* owner = static_cast<const Ratio_Owner*>(self);
    const std::uint32_t total = owner->Total_14;
    if (total == 0) {
        return 0;
    }
    const std::uint32_t scaled = static_cast<std::uint32_t>(owner->Value_10) * 100u;
    return static_cast<std::int32_t>(100u - scaled / total);
}

// ---- 0x14022fd10 -----------------------------------------------------------
// Original name unknown. Copies three dwords from values into the triple at
// index of the array at +0x10 (triples are 12 bytes).
struct Triple {
    std::int32_t Values[3];
};
static_assert(sizeof(Triple) == 0x0c);

struct Triple_Table_Owner {
    std::uint8_t Unknown00[0x10];
    Triple* Triples_10;
};
static_assert(offsetof(Triple_Table_Owner, Triples_10) == 0x10);

void Store_Triple_At_Index(void* self, std::uint32_t index, const std::int32_t* values) {
    auto* owner = static_cast<Triple_Table_Owner*>(self);
    Triple& triple = owner->Triples_10[index];
    triple.Values[0] = values[0];
    triple.Values[1] = values[1];
    triple.Values[2] = values[2];
}

// ---- 0x140231be0 -----------------------------------------------------------
// Original name unknown. Copies the 28-byte records (seven dwords) from first up
// to last into dest, in order, and returns the pointer just past the last copied
// record. The first argument is not read.
struct Record_28 {
    std::int32_t Dwords[7];
};
static_assert(sizeof(Record_28) == 0x1c);

Record_28* Copy_Record_Range_28(void* /*unused*/, const Record_28* first,
                                const Record_28* last, Record_28* dest) {
    Record_28* out = dest;
    for (const Record_28* in = first; in != last; ++in, ++out) {
        *out = *in;
    }
    return out;
}

// ---- 0x140233700 -----------------------------------------------------------
// Original name unknown. Copies four dwords from values into +0x30..+0x3c.
struct Four_Dword_Owner {
    std::uint8_t Unknown00[0x30];
    std::int32_t Dwords_30[4];
};
static_assert(offsetof(Four_Dword_Owner, Dwords_30) == 0x30);

void Store_Four_Dwords_30(void* self, const std::int32_t* values) {
    auto* owner = static_cast<Four_Dword_Owner*>(self);
    owner->Dwords_30[0] = values[0];
    owner->Dwords_30[1] = values[1];
    owner->Dwords_30[2] = values[2];
    owner->Dwords_30[3] = values[3];
}

}  // namespace
}  // namespace leaf_fp

REIMPL_REPLACE(0x140221410, leaf_fp::Lookup_Key_Index_Minus_One);
REIMPL_REPLACE(0x140226b30, leaf_fp::Pointer_130_Set_And_Flag_138);
REIMPL_REPLACE(0x14022c3b0, leaf_fp::Reset_Record_A);
REIMPL_REPLACE(0x14022d2e0, leaf_fp::Init_Record_B);
REIMPL_REPLACE(0x14022eed0, leaf_fp::Claim_Flag_35_When_Clear);
REIMPL_REPLACE(0x14022ef50, leaf_fp::Percent_Remaining);
REIMPL_REPLACE(0x14022fd10, leaf_fp::Store_Triple_At_Index);
REIMPL_REPLACE(0x140231be0, leaf_fp::Copy_Record_Range_28);
REIMPL_REPLACE(0x140233700, leaf_fp::Store_Four_Dwords_30);
