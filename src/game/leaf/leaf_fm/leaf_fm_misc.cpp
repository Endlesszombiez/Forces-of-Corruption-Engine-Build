#include "game/render/color_names.hpp"
// Leaf group fm: small predicates, slot tables, a bit-record scan, a random
// roll, network endpoint conversion and a name table. Original names are
// unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_fm/leaf_api_fm.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"

namespace leaf_fm {
namespace {

// ---- 0x1401e31b0 -----------------------------------------------------------
// Original name unknown. Returns true when the int at +0x104 is 9, or when the
// byte at +0xf0 is zero. Otherwise returns false when the byte at +0xf2 is
// zero, and finally compares the float at +0x138 with 1.0f using ucomiss: the
// flags of an unordered compare (NaN) look equal, so NaN also returns true.
struct UnitStateFields {
    std::uint8_t Unknown00[0xf0];
    std::uint8_t Flag_F0;
    std::uint8_t Unknown_F1;
    std::uint8_t Flag_F2;
    std::uint8_t Unknown_F3[0x104 - 0xf3];
    std::int32_t Int_104;
    std::uint8_t Unknown_108[0x138 - 0x108];
    float Float_138;
};
static_assert(offsetof(UnitStateFields, Flag_F0) == 0xf0);
static_assert(offsetof(UnitStateFields, Flag_F2) == 0xf2);
static_assert(offsetof(UnitStateFields, Int_104) == 0x104);
static_assert(offsetof(UnitStateFields, Float_138) == 0x138);

bool State_Matches_Unit_Value(void* self) {
    const auto* state = static_cast<const UnitStateFields*>(self);
    // Fixed in review: only (id != 9, F0 set, F2 clear) returns false
    // directly; every other path ends in the float test.
    if (state->Int_104 != 9 && state->Flag_F0 != 0 && state->Flag_F2 == 0) {
        return false;
    }
    // The constant at 0x1407ffaf8 is 1.0f. Equal, or unordered (NaN), counts.
    constexpr float kOne = 1.0f;
    const float value = state->Float_138;
    return !(value < kOne) && !(value > kOne);
}

// ---- 0x1401ffdb0 -----------------------------------------------------------
// Original name unknown. A linear congruential step on the dword at *state
// (multiplier 0x41c64e6d, increment 0xbdf). Values 0 and 100 for the threshold
// return false at once. Otherwise draws v = (next >> 10) & 0x7f, redraws while
// v is above 100, and returns v < threshold.
bool Roll_Percent_Below(void* state_pointer, std::int32_t threshold) {
    auto* state = static_cast<std::uint32_t*>(state_pointer);
    if (threshold == 0) {
        return false;
    }
    if (threshold == 100) {
        return true;  // fixed in review: `je` to `mov al, 1`
    }
    for (;;) {
        const std::uint32_t next = *state * 0x41c64e6du + 0xbdfu;
        *state = next;
        const std::uint32_t v = (next >> 10) & 0x7fu;
        if (v > 100) {
            continue;
        }
        return static_cast<std::int32_t>(v) < threshold;
    }
}

// ---- 0x140203ae0 and 0x140203b00 -------------------------------------------
// Original names unknown. A table of eleven int32 slots at +0x1ac. Indices
// above 10 (unsigned, so negative ones too) are ignored: the getter returns -1
// and the setter does nothing.
struct SlotTableOwner {
    std::uint8_t Unknown00[0x1ac];
    std::int32_t Slot_1ac[11];
};
static_assert(offsetof(SlotTableOwner, Slot_1ac) == 0x1ac);
static_assert(sizeof(SlotTableOwner) == 0x1ac + 11 * 4);

std::int32_t Get_Slot_Or_Minus_One(void* self, std::int32_t index) {
    auto* owner = static_cast<SlotTableOwner*>(self);
    if (static_cast<std::uint32_t>(index) > 10) {
        return -1;
    }
    return owner->Slot_1ac[index];
}

void Set_Slot_If_In_Range(void* self, std::int32_t index, std::int32_t value) {
    auto* owner = static_cast<SlotTableOwner*>(self);
    if (static_cast<std::uint32_t>(index) > 10) {
        return;
    }
    owner->Slot_1ac[index] = value;
}

// ---- 0x140202390 -----------------------------------------------------------
// Original name unknown. Converts a network-order endpoint record into a host
// endpoint. The source has a big-endian word at +2 and a big-endian dword at
// +4 (sockaddr_in layout). The output is zeroed first, then receives ntohs of
// the word and ntohl of the dword, in that call order. Returns the output.
struct NetSourceRecord {
    std::uint8_t Unknown00[2];
    std::uint16_t Port_02;
    std::uint32_t Address_04;
};
static_assert(offsetof(NetSourceRecord, Port_02) == 0x2);
static_assert(offsetof(NetSourceRecord, Address_04) == 0x4);

struct HostEndpoint {
    std::uint32_t Address_00;
    std::uint16_t Port_04;
    std::uint16_t Pad_06;
};
static_assert(offsetof(HostEndpoint, Port_04) == 0x4);
static_assert(sizeof(HostEndpoint) == 8);



// ---- 0x1401fe130 -----------------------------------------------------------
// Original name unknown. For indices -1 through 25 returns the first qword of
// the 16-byte table entry at 0x140a13c08 (the table is writable data, so it is
// read at run time). Other indices format the value with "UNKNOWN(%d)" into the
// static buffer at 0x140a7be40 and return that buffer.
struct NameTableEntry {
    const char* Name_00;
    std::uint64_t Unknown08;
};
static_assert(sizeof(NameTableEntry) == 0x10);

const char* Name_Or_Unknown_Format(std::int32_t index) {return engine::graphics::Color_Name(index);}


}  // namespace
}  // namespace leaf_fm

namespace leaf {

// Entry point for the other leaf groups that call 0x1401e31b0 (see leaf_api_fm.hpp).
bool State_Matches_Unit_Value(void* self) { return leaf_fm::State_Matches_Unit_Value(self); }

void Set_Int32_Slot_FM(void* self,std::int32_t index,std::int32_t value) {leaf_fm::Set_Slot_If_In_Range(self,index,value);}

}  // namespace leaf

REIMPL_REPLACE(0x1401e31b0, leaf::State_Matches_Unit_Value);
REIMPL_REPLACE(0x1401ffdb0, leaf_fm::Roll_Percent_Below);
REIMPL_REPLACE(0x140203ae0, leaf_fm::Get_Slot_Or_Minus_One);
REIMPL_REPLACE(0x140203b00, leaf_fm::Set_Slot_If_In_Range);

REIMPL_REPLACE(0x1401fe130, leaf_fm::Name_Or_Unknown_Format);

namespace leaf { bool Roll_Percent_Below_FM(std::uint32_t* state,std::int32_t threshold){return leaf_fm::Roll_Percent_Below(state,threshold);} }
