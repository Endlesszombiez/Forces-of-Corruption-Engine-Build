#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/lifecycle.hpp"
// Leaf group leaf_de: virtual methods of LandModeClass and
// TeamTargetingBehaviorClass. Original names are unknown for the globals and
// for the helpers; the method names describe what each routine does. Each
// struct declares only the fields these routines touch, at their verified
// offsets.

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

namespace leaf_de {

// ---- layouts ----------------------------------------------------------------

// LandModeClass fields used here: a byte flag at +0x99 and the terrain pointer
// at +0x338 (the object the terrain bounds routine reads).
struct LandModeObject {
    std::uint8_t Pad0[0x99];
    std::uint8_t Flag_99;
    std::uint8_t Pad1[0x338 - 0x9a];
    void* Terrain_338;
};
static_assert(offsetof(LandModeObject, Flag_99) == 0x99);
static_assert(offsetof(LandModeObject, Terrain_338) == 0x338);

// TeamTargetingBehaviorClass: the owner object at +0x28.
struct TeamTargetingObject {
    std::uint8_t Pad0[0x28];
    struct OwnerObject* Owner_28;
};
static_assert(offsetof(TeamTargetingObject, Owner_28) == 0x28);

// Owner object: the combatant data pack at +0xf0 and a component at +0x298.
struct ComponentObject;
struct OwnerObject {
    std::uint8_t Pad0[0xf0];
    struct CombatantPack* Pack_f0;
    std::uint8_t Pad1[0x298 - 0xf8];
    ComponentObject* Component_298;
};
static_assert(offsetof(OwnerObject, Pack_f0) == 0xf0);
static_assert(offsetof(OwnerObject, Component_298) == 0x298);

// Component whose float at +0x504 is read by the team targeting getter.
struct ComponentObject {
    std::uint8_t Pad0[0x504];
    float Float_504;
};
static_assert(offsetof(ComponentObject, Float_504) == 0x504);

// Combatant data pack (the TacticalCombatantDataPackClass the object creator
// at 0x140390fc0 fills in go_c). Only the fields read here are named.
struct CombatantPack {
    std::uint8_t Pad0[0x8];
    void* Field_08;
    std::uint8_t Pad1[0x10];  // 0x10..0x1f
    std::uint32_t Dword_20;
    std::uint8_t Pad2[0xf4 - 0x24];
    std::uint8_t Byte_f4;
    std::uint8_t Pad3[0x140 - 0xf5];
    std::uint8_t Byte_140;
};
static_assert(offsetof(CombatantPack, Field_08) == 0x8);
static_assert(offsetof(CombatantPack, Dword_20) == 0x20);
static_assert(offsetof(CombatantPack, Byte_f4) == 0xf4);
static_assert(offsetof(CombatantPack, Byte_140) == 0x140);

// ---- LandModeClass ----------------------------------------------------------

// 0x1403b8020 (LandModeClass slot 63). Original name unknown. Fills the 24-byte
// bounds at out from the terrain at +0x338 through 0x1401320d0 (six floats, as
// the terrain bounds fixture in leaf_bh shows). With no terrain it writes three
// zero qwords instead. Returns out on both paths (the original's rax is rdx).
void* LandModeClass_Get_Terrain_Bounds(LandModeObject* self, void* out) {
    if (self->Terrain_338 != nullptr) {
        leaf::Terrain_Height_Bounds_CE(self->Terrain_338, static_cast<float*>(out));
        return out;
    }
    auto* words = static_cast<std::uint64_t*>(out);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    return out;
}
REIMPL_REPLACE(0x1403b8020, LandModeClass_Get_Terrain_Bounds);

// 0x1403ba3b0 (LandModeClass slot 7). Original name unknown. Claims the global
// flag pair. It returns at once when leaf_c's Kind test (Kind 1, 2 or 4) passes
// for the object at 0x140b153e0, when the object's +0x99 byte is already set, or
// when the global byte at 0x140b153d0 is already set. Otherwise it sets +0x99
// and 0x140b153d0 and writes 0 to 0x140b153d5 (the Kind test's result, which is
// false on this path).
void LandModeClass_Claim_Global_Flag(LandModeObject* self) {
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        return;
    }
    if (self->Flag_99 != 0) {
        return;
    }
    self->Flag_99 = 1;
    if (*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() != 0) {
        return;
    }
    *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() = 1;
    *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 0;
}
REIMPL_REPLACE(0x1403ba3b0, LandModeClass_Claim_Global_Flag);

// 0x1403baed0 (LandModeClass slot 8). Original name unknown. Undoes
// LandModeClass_Claim_Global_Flag. When +0x99 is set it clears it, clears the
// global pair 0x140b153d0 / 0x140b153d5 if the byte at 0x140b153d0 is exactly 1,
// clears +0x99 again (the original stores it twice), and then tail-calls the
// recovered leaf::Release_Pending_Entries on the global at 0x140a7d530. The
// method returns nothing meaningful.
void LandModeClass_Release_Global_Flag(LandModeObject* self) {
    if (self->Flag_99 == 0) {
        return;
    }
    self->Flag_99 = 0;
    if (*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() == 1) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() = 0;
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 0;
    }
    self->Flag_99 = 0;
    leaf::Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>());
}
REIMPL_REPLACE(0x1403baed0, LandModeClass_Release_Global_Flag);

// 0x1403b86c0 (LandModeClass slot 41). Original name unknown. Ignores the object
// and sets the timer pair of the global object at 0x140a7d0a0: 0x14021d090 gets
// the float at 0x140b30198 (it stores it when the global's first byte is set),
// then the original tail-jumps to 0x14021d0b0 with the float at 0x140b301a4.
// Both floats are writable data, so they are read at run time.
void LandModeClass_Set_Global_Timers(LandModeObject*) {
    leaf::Set_Enabled_Value_RW(audio::Primary_Audio_Field<void,0x0>(),
                       *audio::Audio_Constants_Field<float,0x38>());
    leaf::Set_Sound3D_Rolloff_Store(audio::Primary_Audio_Field<void,0x0>(),
                       *audio::Audio_Constants_Field<float,0x44>());
}
REIMPL_REPLACE(0x1403b86c0, LandModeClass_Set_Global_Timers);

// ---- TeamTargetingBehaviorClass ---------------------------------------------

// 0x140566b20 (TeamTargetingBehaviorClass slot 29). Original name unknown.
// Returns the pack's field at +8 for the owner's pack (owner +0xf0), or null
// when there is no owner or no pack.
void* TeamTargetingBehaviorClass_Get_Pack_Field_08(TeamTargetingObject* self) {
    OwnerObject* owner = self->Owner_28;
    if (owner == nullptr) {
        return nullptr;
    }
    CombatantPack* pack = owner->Pack_f0;
    if (pack == nullptr) {
        return nullptr;
    }
    return pack->Field_08;
}
REIMPL_REPLACE(0x140566b20, TeamTargetingBehaviorClass_Get_Pack_Field_08);

// 0x140566b40 (TeamTargetingBehaviorClass slot 33). Original name unknown.
// Returns the pack's byte at +0xf4, zero-extended (movzx), or 0 with no owner
// or pack.
std::uint32_t TeamTargetingBehaviorClass_Get_Pack_Byte_F4(TeamTargetingObject* self) {
    OwnerObject* owner = self->Owner_28;
    if (owner == nullptr) {
        return 0;
    }
    CombatantPack* pack = owner->Pack_f0;
    if (pack == nullptr) {
        return 0;
    }
    return pack->Byte_f4;
}
REIMPL_REPLACE(0x140566b40, TeamTargetingBehaviorClass_Get_Pack_Byte_F4);

// 0x140566b80 (TeamTargetingBehaviorClass slot 34). Original name unknown.
// Returns the pack's dword at +0x20 (loaded with mov eax, so it is returned at
// 32 bits; its signedness is not known), or 0 with no owner or pack.
std::uint32_t TeamTargetingBehaviorClass_Get_Pack_Dword_20(TeamTargetingObject* self) {
    OwnerObject* owner = self->Owner_28;
    if (owner == nullptr) {
        return 0;
    }
    CombatantPack* pack = owner->Pack_f0;
    if (pack == nullptr) {
        return 0;
    }
    return pack->Dword_20;
}
REIMPL_REPLACE(0x140566b80, TeamTargetingBehaviorClass_Get_Pack_Dword_20);

// 0x140566b60 (TeamTargetingBehaviorClass slot 39). Original name unknown.
// Returns the pack's byte at +0x140, zero-extended, or 0 with no owner or pack.
std::uint32_t TeamTargetingBehaviorClass_Get_Pack_Byte_140(TeamTargetingObject* self) {
    OwnerObject* owner = self->Owner_28;
    if (owner == nullptr) {
        return 0;
    }
    CombatantPack* pack = owner->Pack_f0;
    if (pack == nullptr) {
        return 0;
    }
    return pack->Byte_140;
}
REIMPL_REPLACE(0x140566b60, TeamTargetingBehaviorClass_Get_Pack_Byte_140);

// 0x140566eb0 (TeamTargetingBehaviorClass slot 41). Original name unknown.
// Returns the float at +0x504 of the owner's component at +0x298, or 0.0 when
// there is no owner. The component is not null-checked, as in the original.
float TeamTargetingBehaviorClass_Get_Component_Float_504(TeamTargetingObject* self) {
    OwnerObject* owner = self->Owner_28;
    if (owner == nullptr) {
        return 0.0f;
    }
    return owner->Component_298->Float_504;
}
REIMPL_REPLACE(0x140566eb0, TeamTargetingBehaviorClass_Get_Component_Float_504);

}  // namespace leaf_de
