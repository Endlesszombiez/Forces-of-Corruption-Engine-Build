#include "game/ability/repair_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group gg: small object routines. Original names are unknown; the names
// describe what each routine does. Each routine has the same instruction shape as
// the recovered sibling named in ASSIGNMENT.txt; the differences come from the
// target's disassembly.
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>

#include <xmmintrin.h>

#include "core/hook.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"

namespace leaf_gg {
namespace {

// Virtual slot N of an object is the pointer at byte 8 * N of its vtable.
template <class Fn>
Fn Vtable_Slot_Gg(void* object, std::size_t byte_offset) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[byte_offset / sizeof(void*)]);
}

// Game object at a locomotor behavior +0x28; its locomotor data pack is at +0xa8.
struct GameObjectGg {
    std::uint8_t Pad0[0xa8];
    void* Pack_a8;
};
static_assert(offsetof(GameObjectGg, Pack_a8) == 0xa8);

struct LocomotorBehaviorGg {
    std::uint8_t Pad0[0x28];
    GameObjectGg* Owner_28;
};
static_assert(offsetof(LocomotorBehaviorGg, Owner_28) == 0x28);

// Two-level layout of the object whose +0x178 float is validated: a game string
// at +0x18 (read-only here) and the float at +0x178.
struct NeutralizationFieldsGg {
    std::uint8_t Pad0[0x18];
    std::uint8_t Name_18[0x20];
    std::uint8_t Pad38[0x178 - 0x38];
    float Multiplier_178;
};
static_assert(offsetof(NeutralizationFieldsGg, Name_18) == 0x18);
static_assert(offsetof(NeutralizationFieldsGg, Multiplier_178) == 0x178);

// Land-retreat style object: an int at +0x28 (see Store_Scaled below).
struct RetreatFieldsGg {
    std::uint8_t Pad_0[0x28];
    std::int32_t Int_28;
};
static_assert(offsetof(RetreatFieldsGg, Int_28) == 0x28);

// Object with the special-ability header and the hack-style tail (sibling:
// leaf_cx Construct_Hack_CX, whose helpers are in an anonymous namespace there).
struct HeaderGg {
    void* Primary;
    void* Secondary;
    std::uint8_t Gap10[0x2c];
    std::uint32_t Kind;
    std::uint16_t Enabled;
    std::uint8_t Gap42[0x136];
};
static_assert(sizeof(HeaderGg) == 0x178);

struct InlineStringGg {
    std::uint8_t Storage[16];
    std::uint64_t Length, Capacity;
};
struct PairGg {
    std::uint64_t First, Second;
};
struct HackTailGg {
    std::uint64_t First;
    std::string Effect;
    InlineStringGg OtherEffect, Bone;
    std::uint32_t Count, Scale;
    PairGg Pair;
};
static_assert(offsetof(HackTailGg, Effect) == 8 && offsetof(HackTailGg, OtherEffect) == 0x28 &&
              offsetof(HackTailGg, Bone) == 0x48 && offsetof(HackTailGg, Pair) == 0x70);

template <class Tail>
struct MoreAbilityGg {
    HeaderGg Header;
    Tail Data;
};

template <class Tail, std::uintptr_t Primary, std::uintptr_t Secondary>
MoreAbilityGg<Tail>* Start_Ability_Gg(void* self) {
    game::Construct_Special_Ability(self);
    auto* result = static_cast<MoreAbilityGg<Tail>*>(self);
    result->Header.Primary = reimpl::at<void>(Primary);
    result->Header.Secondary = reimpl::at<void>(Secondary);
    return result;
}

void Empty_String_Gg(InlineStringGg& text) {
    std::memset(text.Storage, 0, 8);
    text.Length = 0;
    text.Capacity = 15;
}

}  // namespace

// ---- 0x1405334a0 ------------------------------------------------------------
// Original name unknown. Resets the object through 0x140340080 (passing the int
// argument in edx), then stores at +0x28 the sum of the argument and the global int
// at 0x140b0a340 scaled by the float at 0x140b16db0 (converted with truncation).
// Returns the stored value. Sibling: LandRetreatCoordinatorClass_Store_Scaled_Global_Plus_Arg
// (0x140535490), which scales by the float at 0x140b16db4.
std::int32_t Store_Scaled_Global_Plus_Arg_Float_B0(void* self, std::int32_t arg) {
    leaf::Reset_Retreat_Owner_ABS(self, static_cast<std::uint32_t>(arg));
    float scaled = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    scaled *= *engine::config::Game_Constants_Field<float,0x15b0>();
    const std::uint32_t sum = static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(scaled))) +
                              static_cast<std::uint32_t>(arg);
    auto* fields = static_cast<RetreatFieldsGg*>(self);
    fields->Int_28 = static_cast<std::int32_t>(sum);
    return fields->Int_28;
}
REIMPL_REPLACE(0x1405334a0, leaf_gg::Store_Scaled_Global_Plus_Arg_Float_B0);

// ---- 0x1406fe4f0 ------------------------------------------------------------
// Original name unknown: an ability-style predicate. Returns false for a null
// object. Otherwise the manager at 0x140b15418 reports a state (vtable slot 0xe0,
// no null check in the original); only state 1 goes on to test the object's type
// (Get_Unknown2A0) in the range 0x21..0x23. Sibling:
// EarthquakeAttackAbilityClass_Object_State_1_And_Type_25_To_27 (0x1406f75e0),
// which tests 0x25..0x27.
bool Object_State_1_And_Type_33_To_35(void* /*rcx: not read*/, void* object) {
    if (object == nullptr) {
        return false;
    }
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    auto state_of = Vtable_Slot_Gg<std::int32_t (*)(void*)>(manager, 0xe0);
    if (state_of(manager) != 1) {
        return false;
    }
    const std::int32_t type = gameobject::Get_Unknown2A0_Int_Or_Minus_One(
        reinterpret_cast<GameObjectClass*>(object));
    return static_cast<std::uint32_t>(type - 0x21) <= 2;
}
REIMPL_REPLACE(0x1406fe4f0, leaf_gg::Object_State_1_And_Type_33_To_35);

// ---- 0x140703770 ------------------------------------------------------------
// Original name unknown. Calls the base validator 0x14048f2c0 on this first. Then,
// if the multiplier at +0x178 is below zero (ordered compare, so NaN is left alone),
// it formats an error naming the object (format string at 0x1408c8c90, which
// reads "Neutralization_Cost_Multiplier must be a positive value!"), shows it in the
// warning popup and resets the multiplier to +1.0. Sibling:
// EnhanceDefenseAbilityClass_Validate_Enhancement_Percentage (0x1406fb080), which
// resets to +0.0 and uses another message.
void Validate_Neutralization_Cost_Multiplier(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<NeutralizationFieldsGg*>(self);
    if (!(fields->Multiplier_178 < 0.0f)) {
        return;
    }
    const std::string& name = *reinterpret_cast<const std::string*>(fields->Name_18);
    engine::abilities::Warn("Error: (%s) Neutralization_Cost_Multiplier must be a positive value!",name.c_str());
    fields->Multiplier_178 = 1.0f;
}
REIMPL_REPLACE(0x140703770, leaf_gg::Validate_Neutralization_Cost_Multiplier);

// ---- 0x140639b20 ------------------------------------------------------------
// Original name unknown (locomotor behavior, virtual slot 43 shape). Calls
// LocomotorCommonClass_Pop_Queued_If_Marker_Matches (0x14042ce30) with the value,
// then vtable slot 46 with the value; on true the pack's kind becomes 0x25 (through
// the dword setter at +0x48 of the pack at owner +0xa8). The owner is not null-checked.
// Sibling: FlyingLocomotorBehaviorClass_Pop_Then_Set_Kind_16 (0x14063c2f0), which
// sets 0x16.
void Locomotor_Pop_Then_Set_Kind_37(void* self, std::uint32_t value) {
    leaf_dd::LocomotorCommonClass_Pop_Queued_If_Marker_Matches(self, value);
    if (Vtable_Slot_Gg<bool (*)(void*, std::uint32_t)>(self, 0x170)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorGg*>(self);
        void* pack = behavior->Owner_28->Pack_a8;
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{0x25});
    }
}
REIMPL_REPLACE(0x140639b20, leaf_gg::Locomotor_Pop_Then_Set_Kind_37);

// ---- 0x14070c300 ------------------------------------------------------------
// Constructor of a repair-style special ability (RTTI RepairAbilityClass). Same
// body as leaf_cx Construct_Hack_CX (0x140701150) with the repair vtables and the
// effect name "Repair_Electicity_Zaps" (22 characters) in place of "Hack_..." (20).
void* Construct_Repair_Zaps_CX(void* self) {
    game::Construct_Special_Ability(self);engine::abilities::Install_Repair_Table(self);auto* result = static_cast<MoreAbilityGg<HackTailGg>*>(self);
    auto& data = result->Data;
    data.First = 0;
    // Game string, assigned through the game's own assign (0x140022730).
    auto* effect = reinterpret_cast<statics::GameString*>(&data.Effect);
    effect->Pointer = nullptr;
    effect->Size = 0;
    effect->Capacity = 0xf;
    try{leaf::Assign_String_TA(static_cast<void*>(effect),"Repair_Electicity_Zaps",22);}catch(...){game_stl::Tidy(reinterpret_cast<game_stl::String*>(effect));game::Destroy_Special_Ability(self);throw;}
    Empty_String_Gg(data.OtherEffect);
    data.Bone.Capacity = 15;
    data.Bone.Length = 8;
    const std::uint64_t bone = 0x7465727275545f42;
    std::memcpy(data.Bone.Storage, &bone, 8);
    data.Bone.Storage[8] = 0;
    data.Count = 1;
    data.Scale = 0x3f800000;
    leaf::Clear_Pair16_Base(&data.Pair);
    result->Header.Enabled = 1;
    result->Header.Kind = 11;
    return result;
}
REIMPL_REPLACE(0x14070c300, leaf_gg::Construct_Repair_Zaps_CX);

}  // namespace leaf_gg
