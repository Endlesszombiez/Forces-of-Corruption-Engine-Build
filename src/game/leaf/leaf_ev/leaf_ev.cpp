#include "game/simulation/frame_synchronizer.hpp"
// Leaf group ev: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original method
// names are unknown beyond the RTTI class, so each function is named
// <Class>_<What it does>. Calls to unrecovered original code use reimpl::call
// with the argument registers as they are at that call.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"

namespace leaf_ev {

// Shared layout: a locomotor behavior keeps its owner at +0x28, and the owner
// keeps a child record at +0xa8. Both classes below read through this path.
struct LocomotorBehaviorFields {
    std::uint8_t Pad_00[0x28];
    void* Owner_28;
};
static_assert(offsetof(LocomotorBehaviorFields, Owner_28) == 0x28);

struct LocomotorOwnerFields {
    std::uint8_t Pad_00[0xa8];
    void* Child_a8;
};
static_assert(offsetof(LocomotorOwnerFields, Child_a8) == 0xa8);

// ---- SimpleSpaceLocomotorBehaviorClass ----------------------------------------

// Child record (at owner+0xa8) as used by the simple space locomotor.
struct SimpleSpaceLocomotorChildFields {
    std::uint8_t Pad_00[0x2c];
    std::uint32_t Triple_2c[3];  // +0x2c, +0x30, +0x34
};
static_assert(offsetof(SimpleSpaceLocomotorChildFields, Triple_2c) == 0x2c);

// Global level value at 0x140b0a320 (int32). The test is level <= global + 5.
inline std::int32_t Level_Limit() {
    const std::uint32_t base = static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    return static_cast<std::int32_t>(base + 5u);
}

// 0x1406262d0: SimpleSpaceLocomotorBehaviorClass slot 60. Original name unknown.
// Seven arguments: rcx this, edx level, r8 (overwritten before any read, so it
// is only a placeholder), r9 source triple, then three stack pointers/flags:
// [rsp+0x28] child triple out, [rsp+0x30] copy of the source triple out,
// [rsp+0x38] success flag (byte). If the child record is null, returns false
// with nothing written. Otherwise the source triple is always copied to the
// copy out, then on level <= limit the child triple is written out, the flag
// set to 1, and true returned. A level above the limit returns false after the
// copy.
bool SimpleSpaceLocomotorBehaviorClass_Get_Child_Triple_If_Level(
    void* self, std::int32_t level, std::uintptr_t /*unused r8*/, const std::uint32_t* source,
    std::uint32_t* child_out, std::uint32_t* copy_out, std::uint8_t* ok) {
    auto* behavior = static_cast<LocomotorBehaviorFields*>(self);
    auto* owner = static_cast<LocomotorOwnerFields*>(behavior->Owner_28);
    auto* child = static_cast<SimpleSpaceLocomotorChildFields*>(owner->Child_a8);
    if (child == nullptr) {
        return false;
    }
    copy_out[0] = source[0];
    copy_out[1] = source[1];
    copy_out[2] = source[2];
    if (level > Level_Limit()) {
        return false;
    }
    child_out[0] = child->Triple_2c[0];
    child_out[1] = child->Triple_2c[1];
    child_out[2] = child->Triple_2c[2];
    *ok = 1;
    return true;
}
REIMPL_REPLACE(0x1406262d0, leaf_ev::SimpleSpaceLocomotorBehaviorClass_Get_Child_Triple_If_Level);

// ---- StarshipLocomotorBehaviorClass ------------------------------------------

// Child record (at owner+0xa8) as used by the starship locomotor.
struct StarshipLocomotorChildFields {
    std::uint8_t Pad_00[0x48];
    std::int32_t Mode_48;
    std::int32_t Field_4c;
    std::uint8_t Pad_50[0x5c - 0x50];
    std::int32_t Field_5c;
};
static_assert(offsetof(StarshipLocomotorChildFields, Mode_48) == 0x48);
static_assert(offsetof(StarshipLocomotorChildFields, Field_4c) == 0x4c);
static_assert(offsetof(StarshipLocomotorChildFields, Field_5c) == 0x5c);

// 0x1406234d0: StarshipLocomotorBehaviorClass slot 30. Original name unknown.
// With no child record, returns false. The child's mode (+0x48) minus 4 is
// tested as an unsigned value: values 4 and 5 set +0x4c to 8. Any other mode
// stores 8 to +0x48 (0x140559250 is a plain store of edx) and sets +0x5c to -1. Both successful paths return true.
bool StarshipLocomotorBehaviorClass_Set_Child_Mode_From_Mode(void* self) {
    auto* behavior = static_cast<LocomotorBehaviorFields*>(self);
    auto* owner = static_cast<LocomotorOwnerFields*>(behavior->Owner_28);
    auto* child = static_cast<StarshipLocomotorChildFields*>(owner->Child_a8);
    if (child == nullptr) {
        return false;
    }
    const std::uint32_t phase = static_cast<std::uint32_t>(child->Mode_48) - 4u;
    if (phase > 1u) {
        // 0x140559250 is `mov [rcx + 0x48], edx; ret`, so the store is inline.
        child->Mode_48 = 8;
        child->Field_5c = static_cast<std::int32_t>(0xffffffffu);
        return true;
    }
    child->Field_4c = 8;
    return true;
}
REIMPL_REPLACE(0x1406234d0, leaf_ev::StarshipLocomotorBehaviorClass_Set_Child_Mode_From_Mode);

// ---- SpaceFreeStoreClass ------------------------------------------------------

// Object A (rdx): two flag bytes (+0x361, +0x369, both 0xff when unset) and a
// pointer at +0x158 to an object whose float ratio is read by 0x1404914e0.
struct SpaceFreeStorePairFields {
    std::uint8_t Pad_000[0x158];
    void* Ratio_Owner_158;
    std::uint8_t Pad_160[0x361 - 0x160];
    std::uint8_t Flag_361;
    std::uint8_t Pad_362[0x369 - 0x362];
    std::uint8_t Flag_369;
};
static_assert(offsetof(SpaceFreeStorePairFields, Ratio_Owner_158) == 0x158);
static_assert(offsetof(SpaceFreeStorePairFields, Flag_361) == 0x361);
static_assert(offsetof(SpaceFreeStorePairFields, Flag_369) == 0x369);

// Object B (r8): pointer chain +0xa0 -> +0xf0 -> +0x88 -> value at +0x68.
struct SpaceFreeStoreChainAFields {
    std::uint8_t Pad_00[0xa0];
    void* Ptr_a0;
};
struct SpaceFreeStoreChainBFields {
    std::uint8_t Pad_00[0xf0];
    void* Ptr_f0;
};
struct SpaceFreeStoreChainCFields {
    std::uint8_t Pad_00[0x88];
    void* Ptr_88;
};
struct SpaceFreeStoreChainDFields {
    std::uint8_t Pad_00[0x68];
    std::uintptr_t Value_68;
};
static_assert(offsetof(SpaceFreeStoreChainAFields, Ptr_a0) == 0xa0);
static_assert(offsetof(SpaceFreeStoreChainBFields, Ptr_f0) == 0xf0);
static_assert(offsetof(SpaceFreeStoreChainCFields, Ptr_88) == 0x88);
static_assert(offsetof(SpaceFreeStoreChainDFields, Value_68) == 0x68);

// Object C (r9): the key at +0x18 compared with the chain value.
struct SpaceFreeStoreKeyFields {
    std::uint8_t Pad_00[0x18];
    std::uintptr_t Key_18;
};
static_assert(offsetof(SpaceFreeStoreKeyFields, Key_18) == 0x18);

// 0x1406908f0: SpaceFreeStoreClass slot 22. Original name unknown.
// Returns 0, 1 or 2 in eax. The first block runs only when either flag byte of A
// is not 0xff: a null ratio owner gives 2, and a ratio from 0x1404914e0 below
// 1.0 gives 1. Otherwise (both flags 0xff, or a ratio of at least 1.0 or NaN),
// C's key is compared with the chain value from B; unequal gives 2, equal gives
// 0. The 1.0 literal is the float constant at 0x1407ffaf8. The helper
// 0x1404914e0 (leaf::Range_Fraction_Of_Global_Clamped) reads only rcx.
std::uint32_t SpaceFreeStoreClass_Classify_Pair(void* self, void* a, void* b, void* c) {
    (void)self;
    auto* pair = static_cast<SpaceFreeStorePairFields*>(a);
    if (pair->Flag_361 != 0xff || pair->Flag_369 != 0xff) {
        if (pair->Ratio_Owner_158 == nullptr) {
            return 2;
        }
        const float ratio = leaf::Range_Fraction_Of_Global_Clamped(pair->Ratio_Owner_158);
        if (1.0f > ratio) {
            return 1;
        }
    }
    auto* chain_a = static_cast<SpaceFreeStoreChainAFields*>(b);
    auto* chain_b = static_cast<SpaceFreeStoreChainBFields*>(chain_a->Ptr_a0);
    auto* chain_c = static_cast<SpaceFreeStoreChainCFields*>(chain_b->Ptr_f0);
    auto* chain_d = static_cast<SpaceFreeStoreChainDFields*>(chain_c->Ptr_88);
    auto* key = static_cast<SpaceFreeStoreKeyFields*>(c);
    if (key->Key_18 != chain_d->Value_68) {
        return 2;
    }
    return 0;
}
REIMPL_REPLACE(0x1406908f0, leaf_ev::SpaceFreeStoreClass_Classify_Pair);

}  // namespace leaf_ev
