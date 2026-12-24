#include "game/ability/ability_runtime.hpp"
#include <xmmintrin.h>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/commands.hpp"
// Leaf group eb: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original
// method names are unknown, so each function is named <Class>_<What it does>.
// Untouched argument registers that flow into a call are passed through as
// parameters, so the callee sees the same values as in the original.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"

namespace leaf_eb {

// Vtable slot N of an object is the pointer at byte 8 * N of its vtable.
template <class Fn>
Fn Virtual_Slot(void* self, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(self))[slot]);
}

// ---- CompanyCombatantClass --------------------------------------------------

struct CompanyCombatantFields {
    std::uint8_t Pad_00[0x5c];
    float Float_5c;
};
static_assert(offsetof(CompanyCombatantFields, Float_5c) == 0x5c);

// 0x1406cc0d0: CompanyCombatantClass slot 26. Original name unknown.
// Returns true when the float at +0x5c is greater than zero. The compare is
// ordered, so a NaN gives false.
bool CompanyCombatantClass_Field_5c_Is_Positive(void* self) {
    return static_cast<CompanyCombatantFields*>(self)->Float_5c > 0.0f;
}
REIMPL_REPLACE(0x1406cc0d0, leaf_eb::CompanyCombatantClass_Field_5c_Is_Positive);

// ---- ConcentrateFireAttackAbilityClass --------------------------------------

// 0x1406f5410: ConcentrateFireAttackAbilityClass slot 13. Original name unknown.
// rcx, rdx and r8 all reach 0x14048df60, which returns a bool in al. When it is
// false the result is false. Otherwise the object's own slot 31 is tail-called
// with the same rdx and r8 and its bool result is returned.
bool ConcentrateFireAttackAbilityClass_Check_Then_Slot31(void* self, std::uintptr_t a2,
                                                         std::uintptr_t a3) {
    if (!static_cast<bool>(leaf::Named_List_Contains_Object_UB(self, reinterpret_cast<void *>(a2), reinterpret_cast<void *>(a3)))) {
        return false;
    }
    auto slot31 = Virtual_Slot<bool (*)(void*, std::uintptr_t, std::uintptr_t)>(self, 31);
    return slot31(self, a2, a3);
}
REIMPL_REPLACE(0x1406f5410, leaf_eb::ConcentrateFireAttackAbilityClass_Check_Then_Slot31);

// ---- ConsoleCommand ---------------------------------------------------------

// The string the caller receives is written through the hidden pointer, which
// the caller passes in rdx. This is the MSVC std::string layout: 16 bytes of
// buffer, then size at +0x10 and capacity at +0x18.
struct EmptyStringFields {
    std::uint64_t Buffer_Head;  // only the first qword is written (the terminator)
    std::uint8_t Buffer_Tail[8];
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(offsetof(EmptyStringFields, Size) == 0x10);
static_assert(offsetof(EmptyStringFields, Capacity) == 0x18);

// 0x14001f9f0: ConsoleCommand slot 4. Original name unknown. Writes an empty
// string (capacity 15, so it uses the small buffer) into the hidden return
// pointer and returns that pointer in rax. rcx (this) is not read.
void* ConsoleCommand_Return_Empty_String(void* /*self*/, void* out) {
 return engine::console::Empty_Description(nullptr,out);
}
REIMPL_REPLACE(0x14001f9f0, leaf_eb::ConsoleCommand_Return_Empty_String);

// ---- CorruptPlanetAbilityClass ----------------------------------------------

struct CorruptPlanetFields {
    std::uint8_t Pad_00[0x178];
    std::int32_t Int_178;
    float Float_17c;
};
static_assert(offsetof(CorruptPlanetFields, Int_178) == 0x178);
static_assert(offsetof(CorruptPlanetFields, Float_17c) == 0x17c);

// 0x1406f64b0: CorruptPlanetAbilityClass slot 29. Original name unknown.
// Calls the base validator 0x14048f2c0 on this. Then the int at +0x178 is
// clamped to zero when negative, and the float at +0x17c is set to 1.0 when it
// is <= 0. The float test is ordered, so NaN is left alone.
void CorruptPlanetAbilityClass_Clamp_Int_178_And_Float_17c(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* f = static_cast<CorruptPlanetFields*>(self);
    if (f->Int_178 < 0) {
        f->Int_178 = 0;
    }
    if (f->Float_17c <= 0.0f) {
        f->Float_17c = 1.0f;
    }
}
REIMPL_REPLACE(0x1406f64b0, leaf_eb::CorruptPlanetAbilityClass_Clamp_Int_178_And_Float_17c);

// ---- DatabaseObjectManagerClass<FactionClass> and <TargetingPrioritySetClass>

// 0x140332b20: DatabaseObjectManagerClass<FactionClass> slot 1. Original name
// unknown. Looks the key up through 0x140331c40 (this, key). The callee does
// not read r8, which still holds the out pointer. A non-null result is stored
// at *out and the method returns true. A null result returns false, with *out
// untouched.
bool DatabaseObjectManagerClass_Faction_Find_Into(void* self, std::uintptr_t key,
                                                  void** out) {
    void* found = reinterpret_cast<void*>(
        leaf::Tree_Find_Value_Or_Zero(self, reinterpret_cast<const void*>(key)));
    if (found == nullptr) {
        return false;
    }
    *out = found;
    return true;
}
REIMPL_REPLACE(0x140332b20, leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into);

// 0x140483ee0: DatabaseObjectManagerClass<TargetingPrioritySetClass> slot 1.
// Same shape as the faction version, using the lookup helper 0x140380990.
bool DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into(void* self, std::uintptr_t key,
                                                               void** out) {
    void* found = static_cast<void*>(leaf::Find_Uppercase_Name_UU(self, reinterpret_cast<const void *>(key)));
    if (found == nullptr) {
        return false;
    }
    *out = found;
    return true;
}
REIMPL_REPLACE(0x140483ee0, leaf_eb::DatabaseObjectManagerClass_TargetingPrioritySet_Find_Into);

// ---- DetectHeroAbilityClass -------------------------------------------------

struct DetectHeroFields {
    std::uint8_t Pad_00[0x178];
    float Float_178;
};
static_assert(offsetof(DetectHeroFields, Float_178) == 0x178);

// 0x1406f6bf0: DetectHeroAbilityClass slot 3. Original name unknown. Returns 0
// when the float at +0x178 is <= 0. Otherwise it returns the int that
// truncation gives for (float(global int at 0x140b0a340) * value + 0.5f).
std::int32_t DetectHeroAbilityClass_Scaled_Global_Truncated(void* self) {
    float value = static_cast<DetectHeroFields*>(self)->Float_178;
    if (value <= 0.0f) {
        return 0;
    }
    float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    float product = scale * value;
    return static_cast<std::int32_t>(product + 0.5f);
}
REIMPL_REPLACE(0x1406f6bf0, leaf_eb::DetectHeroAbilityClass_Scaled_Global_Truncated);

// ---- DrawLineSegmentClass ---------------------------------------------------

struct DrawLineSegmentFields {
    std::uint8_t Pad_00[0x54];
    float Float_54;
    float Float_58;
    float Float_5c;
    float Float_60;
};
static_assert(offsetof(DrawLineSegmentFields, Float_54) == 0x54);
static_assert(offsetof(DrawLineSegmentFields, Float_60) == 0x60);

// 0x140277fc0: DrawLineSegmentClass slot 3. Original name unknown. Adds a to
// the +0x54 and +0x5c floats and subtracts b from the +0x58 and +0x60 floats.
// xmm0 holds the new +0x60 value at the ret; it is returned.
float DrawLineSegmentClass_Add_A_Subtract_B(void* self, float a, float b) {
    auto* f = static_cast<DrawLineSegmentFields*>(self);
    f->Float_54 = a + f->Float_54;
    f->Float_58 = f->Float_58 - b;
    f->Float_5c = a + f->Float_5c;
    f->Float_60 = f->Float_60 - b;
    return f->Float_60;
}
REIMPL_REPLACE(0x140277fc0, leaf_eb::DrawLineSegmentClass_Add_A_Subtract_B);

// ---- FindWeaknessAbilityClass -----------------------------------------------

// 0x1406fb190: FindWeaknessAbilityClass slot 3. Original name unknown. Returns
// the truncated int of (float(global int at 0x140b0a340) + 0.5f). rcx is not
// read.
std::int32_t FindWeaknessAbilityClass_Global_Plus_Half_Truncated(void* /*self*/) {
    float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return _mm_cvttss_si32(_mm_set_ss(scale + 0.5f));
}
REIMPL_REPLACE(0x1406fb190, leaf_eb::FindWeaknessAbilityClass_Global_Plus_Half_Truncated);

// ---- Activation-style validators (EliminateHero and ForceSight) -------------

// statics::GameString (0x20 bytes) at +0x18 holds the ability name for the
// error messages.
struct EliminateHeroFields {
    std::uint8_t Pad_00[0x18];
    statics::GameString Name_18;
    std::uint8_t Pad_38[0x3c - 0x38];
    std::int32_t Int_3c;
};
static_assert(offsetof(EliminateHeroFields, Name_18) == 0x18);
static_assert(offsetof(EliminateHeroFields, Int_3c) == 0x3c);

// 0x1406f8e00: EliminateHeroAbilityClass slot 29. Original name unknown. Calls
// the base validator 0x14048f2c0 on this. If the int at +0x3c is not 7 (the
// only supported Activation_Style), it formats an error naming the ability,
// shows it in the warning popup, and sets the int to 7.
void EliminateHeroAbilityClass_Validate_Activation_Style(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* f = static_cast<EliminateHeroFields*>(self);
    if (f->Int_3c != 7) {
        char buffer[256];
        static_cast<std::int32_t>(leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,
                                   "Error: (%s) The only currently supported Activation_Style is Hero_Detected.", f->Name_18.c_str()));
        leaf::Log_Warn_Message_Popup(buffer);
        f->Int_3c = 7;
    }
}
REIMPL_REPLACE(0x1406f8e00, leaf_eb::EliminateHeroAbilityClass_Validate_Activation_Style);

struct ForceSightFields {
    std::uint8_t Pad_00[0x18];
    statics::GameString Name_18;
    std::uint8_t Pad_38[0x178 - 0x38];
    float Float_178;
};
static_assert(offsetof(ForceSightFields, Name_18) == 0x18);
static_assert(offsetof(ForceSightFields, Float_178) == 0x178);

// 0x140713e80: ForceSightAbilityClass slot 29. Original name unknown. Calls the
// base validator 0x14048f2c0 on this. If the float at +0x178 is <= 0 (ordered
// compare, so NaN is left alone), it formats an error naming the ability, shows
// it in the warning popup and sets the float to 1.0.
void ForceSightAbilityClass_Validate_Duration(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* f = static_cast<ForceSightFields*>(self);
    if (f->Float_178 <= 0.0f) {
        engine::abilities::Warn("Error: (%s) Force_Sight_Duration_In_Secs cannot be less than or equal to zero.",f->Name_18.c_str());
        f->Float_178 = 1.0f;
    }
}
REIMPL_REPLACE(0x140713e80, leaf_eb::ForceSightAbilityClass_Validate_Duration);

// ---- ForceCloakAbilityClass -------------------------------------------------

// 0x140714b00: ForceCloakAbilityClass slot 5. Original name unknown. Returns
// false only when r8 is non-zero and differs from rdx. Otherwise true.
bool ForceCloakAbilityClass_Pointer_Pair_Is_Null_Or_Equal(void* /*self*/, std::uintptr_t a2,
                                                          std::uintptr_t a3) {
    return a3 == 0 || a3 == a2;
}
REIMPL_REPLACE(0x140714b00, leaf_eb::ForceCloakAbilityClass_Pointer_Pair_Is_Null_Or_Equal);

// ---- GUI gadget hit tests (GUIGadgetTrackbarSliderClass and VScrollbar) -----

// Hit test used by both gadgets. A point is inside when x >= left, y >= top,
// x <= left + width and y <= top + height. The lower bounds are written as
// negated ordered compares, so a NaN coordinate is rejected, as in the original.
inline bool Point_Inside_Box(float x, float y, float left, float top, float width, float height) {
    if (!(x >= left)) {
        return false;
    }
    if (!(y >= top)) {
        return false;
    }
    if (x > left + width) {
        return false;
    }
    if (y > top + height) {
        return false;
    }
    return true;
}

struct TrackbarSliderFields {
    std::uint8_t Pad_00[0xb0];
    float Float_b0;
    float Float_b4;
    float Float_b8;
    float Float_bc;
};
static_assert(offsetof(TrackbarSliderFields, Float_b0) == 0xb0);
static_assert(offsetof(TrackbarSliderFields, Float_bc) == 0xbc);

// 0x1401d5ed0: GUIGadgetTrackbarSliderClass slot 16. Original name unknown.
// rdx points to two floats (x, y). Returns true when the point is inside the box
// at +0xb0 (left), +0xb4 (top), +0xb8 (width) and +0xbc (height).
bool GUIGadgetTrackbarSliderClass_Point_In_Box(void* self, const float* point) {
    auto* f = static_cast<TrackbarSliderFields*>(self);
    return Point_Inside_Box(point[0], point[1], f->Float_b0, f->Float_b4, f->Float_b8,
                            f->Float_bc);
}
REIMPL_REPLACE(0x1401d5ed0, leaf_eb::GUIGadgetTrackbarSliderClass_Point_In_Box);

struct VScrollbarFields {
    std::uint8_t Pad_00[0x338];
    float Float_338;
    float Float_33c;
    float Float_340;
    float Float_344;
};
static_assert(offsetof(VScrollbarFields, Float_338) == 0x338);
static_assert(offsetof(VScrollbarFields, Float_344) == 0x344);

// 0x1401ec7e0: GUIGadgetVScrollbarClass slot 16. Same hit test as the trackbar,
// with the box at +0x338, +0x33c, +0x340 and +0x344.
bool GUIGadgetVScrollbarClass_Point_In_Box(void* self, const float* point) {
    auto* f = static_cast<VScrollbarFields*>(self);
    return Point_Inside_Box(point[0], point[1], f->Float_338, f->Float_33c, f->Float_340,
                            f->Float_344);
}
REIMPL_REPLACE(0x1401ec7e0, leaf_eb::GUIGadgetVScrollbarClass_Point_In_Box);

}  // namespace leaf_eb
