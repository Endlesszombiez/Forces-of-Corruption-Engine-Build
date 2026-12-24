// Leaf group et: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original method
// names are unknown, so each function is named <Class>_<What it does>.
// Calls to recovered functions go to their recovered entry points; calls to
// unrecovered original code use reimpl::call with the argument registers as
// they are at that call.
#include <cmath>
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"

namespace leaf_et {

// ---- shared layouts ---------------------------------------------------------

// The game object passed as rdx by the ability slots: owner index at +0x58.
struct OwnerIndexFields {
    std::uint8_t Pad_00[0x58];
    std::int32_t OwnerIndex_58;
};
static_assert(offsetof(OwnerIndexFields, OwnerIndex_58) == 0x58);

// The effect/target object passed as r8 to CancelSpecialAbilityClass.
struct CancelTargetFields {
    std::uint8_t Pad_00[0x100];
    void* Pointer_100;
};
static_assert(offsetof(CancelTargetFields, Pointer_100) == 0x100);

// The effect/target object passed as r8 to DemolitionAbilityClass.
struct DemolitionTargetFields {
    std::uint8_t Pad_00[0x2a0];
    void* Pointer_2a0;
};
static_assert(offsetof(DemolitionTargetFields, Pointer_2a0) == 0x2a0);

// DetectHeroAbilityClass: the scale is Dividend_17c / Divisor_178 (float).
struct DetectHeroFields {
    std::uint8_t Pad_00[0x178];
    float Divisor_178;
    float Dividend_17c;
};
static_assert(offsetof(DetectHeroFields, Divisor_178) == 0x178);
static_assert(offsetof(DetectHeroFields, Dividend_17c) == 0x17c);

// DrawLineSegmentClass: two points stored as (first, second) float pairs and
// the unit normal written back at +0x64 and +0x68.
struct DrawLineSegmentFields {
    std::uint8_t Pad_00[0x54];
    float A_First_54;
    float A_Second_58;
    float B_First_5c;
    float B_Second_60;
    float Normal_First_64;
    float Normal_Second_68;
};
static_assert(offsetof(DrawLineSegmentFields, A_First_54) == 0x54);
static_assert(offsetof(DrawLineSegmentFields, A_Second_58) == 0x58);
static_assert(offsetof(DrawLineSegmentFields, B_First_5c) == 0x5c);
static_assert(offsetof(DrawLineSegmentFields, B_Second_60) == 0x60);
static_assert(offsetof(DrawLineSegmentFields, Normal_First_64) == 0x64);
static_assert(offsetof(DrawLineSegmentFields, Normal_Second_68) == 0x68);

// ---- CancelSpecialAbilityClass --------------------------------------------

// 0x1406f4060: CancelSpecialAbilityClass slot 5. Original name unknown.
// Returns false when a or b is null, or when b's pointer at +0x100 is null.
// Otherwise it looks up the owner at a's owner index (the registry global is
// passed as the manager) and asks 0x14039a2c0 about (b, owner, 0). Returns
// true unless that call returns exactly 1 in al.
bool CancelSpecialAbilityClass_Owner_Check_Not_Matching(void* /*self*/, void* a, void* b) {
    if (a == nullptr || b == nullptr) return false;
    if (static_cast<CancelTargetFields*>(b)->Pointer_100 == nullptr) return false;
    void* owner = collision::Find_Owner_By_Index(collision::Owner_Manager(),
                                                 static_cast<OwnerIndexFields*>(a)->OwnerIndex_58);
    const std::uint8_t result = leaf::Child_Id_Lookup_Then_Flag_Clear(b, owner, std::uint8_t{0});
    return result != 1;
}
REIMPL_REPLACE(0x1406f4060, leaf_et::CancelSpecialAbilityClass_Owner_Check_Not_Matching);

// Virtual slot 5 of a CancelSpecialAbilityClass object (called through its
// vtable, as the original does).
using CancelSlot5Fn = bool (*)(void*, void*, void*);

// 0x1406f40c0: CancelSpecialAbilityClass slot 31. Original name unknown.
// Calls this object's slot 5 with (a, b); on false returns 0. Next, when b's
// +0x100 pointer is set, it asks 0x14037d7f0 (container at that pointer + 8, a)
// and always calls 0x14048e920 (Remove_Named_Object_Effect) with (this, a, b,
// quiet 0), ignoring its result. Returns the 0x14037d7f0 result as a zero-
// extended byte.
std::uint32_t CancelSpecialAbilityClass_Cancel_If_Accepted(void* self, void* a, void* b) {
    void** vtable = *static_cast<void***>(self);
    if (!reinterpret_cast<CancelSlot5Fn>(vtable[5])(self, a, b)) return 0;
    auto* target = static_cast<CancelTargetFields*>(b);
    if (target->Pointer_100 == nullptr) return 0;
    const bool accepted = static_cast<bool>(leaf::Activate_Pending_Events_UP(static_cast<std::uint8_t*>(target->Pointer_100) + 8, a));
    leaf::Remove_Named_Object_Effect(self, a, b, std::uint8_t{0});
    return accepted ? 1u : 0u;
}
REIMPL_REPLACE(0x1406f40c0, leaf_et::CancelSpecialAbilityClass_Cancel_If_Accepted);

// ---- DemolitionAbilityClass -----------------------------------------------

// 0x1406f67d0: DemolitionAbilityClass slot 5. Original name unknown.
// Returns false when a or b is null. Otherwise 0x14039a450 (b, a's owner index,
// 0) must be true, and leaf_h::Test_Object_Against_Owner(this, b) must be true.
// Result: b's pointer at +0x2a0 is not null.
bool DemolitionAbilityClass_Target_Ready_Check(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) return false;
    const bool helper = static_cast<bool>(leaf::Relate_Related_Owner_Pair_Entry(b, static_cast<OwnerIndexFields*>(a)->OwnerIndex_58,
                                           std::uint8_t{0}));
    if (!helper) return false;
    if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self), b)) return false;
    return static_cast<DemolitionTargetFields*>(b)->Pointer_2a0 != nullptr;
}
REIMPL_REPLACE(0x1406f67d0, leaf_et::DemolitionAbilityClass_Target_Ready_Check);

// ---- DetectHeroAbilityClass -----------------------------------------------

// Shared guard of the two DetectHero slots: a must be non-null, and b, when
// given, must equal a.
inline bool DetectHero_Targets_Valid(void* a, void* b) {
    return a != nullptr && (b == nullptr || b == a);
}

// 0x1406f6b70: DetectHeroAbilityClass slot 30. Original name unknown.
// Guarded by DetectHero_Targets_Valid. Sets a's float at +0x8c (through
// 0x1403a7b90) to Dividend_17c / Divisor_178 of this, then applies the named
// effect 0x14048cca0 (this, a, a, quiet 0, skip_visuals 0) and the two-object
// effect 0x14048e4d0 (this, a, nullptr). Returns true when it ran.
bool DetectHeroAbilityClass_Apply_Scaled_Effects(void* self, void* a, void* b) {
    if (!DetectHero_Targets_Valid(a, b)) return false;
    auto* fields = static_cast<DetectHeroFields*>(self);
    const float scale = fields->Dividend_17c / fields->Divisor_178;
    leaf::Set_Float_8c_Of_Child(a, scale);
    leaf::Apply_Named_Object_Effect(self, a, a, std::uint8_t{0}, std::uint8_t{0});
    leaf::Apply_Effect_To_Two_Objects_CG(self, a, nullptr);
    return true;
}
REIMPL_REPLACE(0x1406f6b70, leaf_et::DetectHeroAbilityClass_Apply_Scaled_Effects);

// 0x1406f6dd0: DetectHeroAbilityClass slot 31. Original name unknown.
// Guarded by DetectHero_Targets_Valid. Sets a's float at +0x8c to 0.0 through
// 0x1403a7b90, then removes the named effect with 0x14048e920 (this, a, a,
// quiet 0). Returns true when it ran.
bool DetectHeroAbilityClass_Remove_Effect_On_Object(void* self, void* a, void* b) {
    if (!DetectHero_Targets_Valid(a, b)) return false;
    leaf::Set_Float_8c_Of_Child(a, 0.0f);
    leaf::Remove_Named_Object_Effect(self, a, a, std::uint8_t{0});
    return true;
}
REIMPL_REPLACE(0x1406f6dd0, leaf_et::DetectHeroAbilityClass_Remove_Effect_On_Object);

// ---- DrawLineSegmentClass -------------------------------------------------

// 0x140277f30: DrawLineSegmentClass slot 9. Original name unknown.
// Let d = B - A (per component). It stores the normal (-d.second, d.first) at
// +0x64 and +0x68, then divides both by the length when it is positive (a
// zero or NaN length leaves them unnormalized). After that, if the normalized
// vector's length is zero or NaN, +0x64 is set to 1.0 (so a zero-length segment
// gives the normal (1, 0)). The sign flip is the xorps with 0x80000000 mask at
// 0x140800860 (-0.0 in every lane).
void DrawLineSegmentClass_Update_Unit_Normal(void* self) {
    auto* f = static_cast<DrawLineSegmentFields*>(self);
    const float dy = f->B_Second_60 - f->A_Second_58;
    const float dx = f->B_First_5c - f->A_First_54;
    float nx = -dy;
    f->Normal_First_64 = nx;
    f->Normal_Second_68 = dx;
    const float len = std::sqrt(nx * nx + dx * dx);
    if (len > 0.0f) {
        const float inv = 1.0f / len;
        nx = nx * inv;
        const float ny = dx * inv;
        f->Normal_First_64 = nx;
        f->Normal_Second_68 = ny;
    }
    // Zero or NaN length: ucomiss sets ZF for both, so the store runs for either.
    const float check = std::sqrt(f->Normal_First_64 * f->Normal_First_64 +
                                  f->Normal_Second_68 * f->Normal_Second_68);
    if (!(check > 0.0f) && !(check < 0.0f)) f->Normal_First_64 = 1.0f;
}
REIMPL_REPLACE(0x140277f30, leaf_et::DrawLineSegmentClass_Update_Unit_Normal);

}  // namespace leaf_et
