#include "game/ability/ability_runtime.hpp"
#include "game/ui/combobox.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/audio/lifecycle.hpp"
// Leaf group dq: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI; the helper names
// describe what the code does because the original names are unknown.
// Untouched argument registers that flow into a call are passed through as
// parameters, so the callee sees the same values the original gives it.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"

namespace leaf_dq {

// Vtable slot N of an object is the pointer at byte 8 * N of its vtable.
using SelfArgMethod = void (*)(void*, void*);            // slot 95 (LandTeam locomotors)
using SelfBoolMethod = bool (*)(void*, std::uint64_t);   // slot 46 (LandTeam locomotors)
using SelfFourArgMethod = void (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);  // slot 18 (GUIGadgetTextClass)

// Global registry object at 0x140a619f0 (its value is the registry pointer).
inline void* Gadget_Registry() {
    return engine::ui::Primary_UI_Scene<void*>();
}

// ---- EnhanceDefenseAbilityClass ---------------------------------------------

struct EnhanceDefenseAbilityFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x178 - 0x38];
    float Enhancement_Percentage_178;
};
static_assert(offsetof(EnhanceDefenseAbilityFields, Name_18) == 0x18);
static_assert(offsetof(EnhanceDefenseAbilityFields, Enhancement_Percentage_178) == 0x178);

// 0x1406fb080: EnhanceDefenseAbilityClass slot 29. Original name unknown.
// Calls the base validator 0x14048f2c0 on this first. Then, if the
// enhancement percentage is below zero (ordered compare, so NaN is left
// alone), it formats an error naming the ability, shows it in the warning
// popup and resets the percentage to +0.0.
void EnhanceDefenseAbilityClass_Validate_Enhancement_Percentage(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<EnhanceDefenseAbilityFields*>(self);
    if (!(fields->Enhancement_Percentage_178 < 0.0f)) {
        return;
    }
    const std::string& name = *reinterpret_cast<const std::string*>(fields->Name_18);
    engine::abilities::Warn("Error: (%s) Enhancement_Percentage cannot be less than zero.",name.c_str());
    fields->Enhancement_Percentage_178 = 0.0f;
}
REIMPL_REPLACE(0x1406fb080, leaf_dq::EnhanceDefenseAbilityClass_Validate_Enhancement_Percentage);

// ---- GUIGadgetCheckboxClass -------------------------------------------------

struct GUIGadgetCheckboxFields {
    std::uint8_t Pad_00[0xa0];
    std::uint8_t Child_a0[0x90];   // gadget registered in the global registry (only its address is used)
    std::uint8_t Child_130[0x48];  // second registered gadget; ends at +0x178
};
static_assert(offsetof(GUIGadgetCheckboxFields, Child_a0) == 0xa0);
static_assert(offsetof(GUIGadgetCheckboxFields, Child_130) == 0x130);

// 0x1401f1000: GUIGadgetCheckboxClass slot 24. Original name unknown.
// Removes the children at +0xa0 and +0x130 from the global registry
// (0x14025c490 each), then tail-jumps to the base reset 0x1401e3ed0.
void GUIGadgetCheckboxClass_Unregister_Children_And_Reset(void* self) {
    auto* fields = static_cast<GUIGadgetCheckboxFields*>(self);
    leaf::Remove_From_Six_Render_Lists_CE(Gadget_Registry(), static_cast<void*>(fields->Child_a0));
    leaf::Remove_From_Six_Render_Lists_CE(Gadget_Registry(), static_cast<void*>(fields->Child_130));
    leaf::Reset_File_State_LT(self);
}
REIMPL_REPLACE(0x1401f1000, leaf_dq::GUIGadgetCheckboxClass_Unregister_Children_And_Reset);

// ---- GUIGadgetComboboxClass -------------------------------------------------

struct GUIGadgetComboboxFields {
    std::uint8_t Pad_00[0xf0];
    std::uint8_t Child_f0[0x90];    // registered gadgets (only their addresses are used)
    std::uint8_t Child_180[0x90];
    std::uint8_t Child_210[0x188];  // gadget at +0x210; the field block runs to +0x398
    std::uint8_t Flag_398;
};
static_assert(offsetof(GUIGadgetComboboxFields, Child_f0) == 0xf0);
static_assert(offsetof(GUIGadgetComboboxFields, Child_180) == 0x180);
static_assert(offsetof(GUIGadgetComboboxFields, Child_210) == 0x210);
static_assert(offsetof(GUIGadgetComboboxFields, Flag_398) == 0x398);

// 0x1401e95b0: GUIGadgetComboboxClass slot 24. Original name unknown.
// Removes the gadgets at +0x210, +0xf0 and +0x180 from the global registry
// in that order (0x14025c490), clears the byte at +0x398 and calls the base
// reset 0x1401e3ed0 on this.
void GUIGadgetComboboxClass_Unregister_Children_And_Reset(void* self) {engine::ui::Reset_Combobox(self);}
REIMPL_REPLACE(0x1401e95b0, leaf_dq::GUIGadgetComboboxClass_Unregister_Children_And_Reset);

// ---- GUIGadgetTextClass -----------------------------------------------------

struct GUIGadgetTextFields {
    std::uint8_t Pad_00[0x10];
    std::uint8_t Area_10[0x20];    // embedded object, passed by address
    std::int32_t Int_30;
    std::uint8_t Pad_34[0x80 - 0x34];
    void* Id_Ptr_80;               // points at a uint32 id
    std::uint8_t Pad_88[0xb0 - 0x88];
    std::uint8_t Byte_b0;
    std::uint8_t Pad_b1[0xb8 - 0xb1];
    std::uint8_t Area_b8[1];       // embedded object at +0xb8, passed by address
};
static_assert(offsetof(GUIGadgetTextFields, Area_10) == 0x10);
static_assert(offsetof(GUIGadgetTextFields, Int_30) == 0x30);
static_assert(offsetof(GUIGadgetTextFields, Id_Ptr_80) == 0x80);
static_assert(offsetof(GUIGadgetTextFields, Byte_b0) == 0xb0);
static_assert(offsetof(GUIGadgetTextFields, Area_b8) == 0xb8);

// Record returned by the lookup 0x1401c3140 (the parts the code passes on).
struct TextLookupRecord {
    std::uint8_t Pad_00[0x2c];
    std::uint8_t Area_2c[0x10];
    std::uint8_t Area_3c[1];
};
static_assert(offsetof(TextLookupRecord, Area_2c) == 0x2c);
static_assert(offsetof(TextLookupRecord, Area_3c) == 0x3c);

// 0x1401ee3d0: GUIGadgetTextClass slot 10. Original name unknown. Stores the
// byte argument at +0xb0, then tail-jumps to this object's own slot 18 with
// (this, &+0xb8, 0, 0).


// 0x1401ee3f0: GUIGadgetTextClass slot 20. Original name unknown. Looks up the
// record for the uint32 at *(+0x80) in the global table 0x140a78510 (0x1401c3140,
// with the int at +0x30 as its last argument), then tail-jumps to this
// object's own slot 18 with (this, value, record+0x2c, record+0x3c).


// ---- GalacticModeClass ------------------------------------------------------

struct GalacticSubObject {
    std::uint8_t Pad_00[0x40];
    void* Ptr_40;
};
struct GalacticModeFields {
    std::uint8_t Pad_00[0x90];
    GalacticSubObject* Sub_90;
};
static_assert(offsetof(GalacticSubObject, Ptr_40) == 0x40);
static_assert(offsetof(GalacticModeFields, Sub_90) == 0x90);

// 0x1404b1fb0: GalacticModeClass slot 5. Original name unknown. Calls the base
// 0x14035cfc0 on this, then 0x14021d090 on the global object at 0x140a7d0a0
// with 1.0f, and tail-jumps to 0x14021d0b0 on the same object with 1.0f.
void GalacticModeClass_Reset_Global_Timers(void* self) {
    leaf::Start_Mode_And_Refund_AAJ(self);
    leaf::Set_Enabled_Value_RW(audio::Primary_Audio_Field<void,0x0>(), 1.0f);  // .rdata 0x1407ffaf8
    leaf::Set_Sound3D_Rolloff_Store(audio::Primary_Audio_Field<void,0x0>(), 1.0f);  // .rdata 0x1407ffaf8
}
REIMPL_REPLACE(0x1404b1fb0, leaf_dq::GalacticModeClass_Reset_Global_Timers);

// 0x1404b2330: GalacticModeClass slot 41. Original name unknown. Ignores the
// object. Sets the global object at 0x140a7d0a0 with 0x14021d090 using the
// float at 0x140b30190, then tail-jumps to 0x14021d0b0 with the float at
// 0x140b3019c. Both floats are writable data and are read at run time.
void GalacticModeClass_Set_Global_Timers() {
    leaf::Set_Enabled_Value_RW(audio::Primary_Audio_Field<void,0x0>(),
                       *audio::Audio_Constants_Field<float,0x30>());
    leaf::Set_Sound3D_Rolloff_Store(audio::Primary_Audio_Field<void,0x0>(),
                       *audio::Audio_Constants_Field<float,0x3c>());
}
REIMPL_REPLACE(0x1404b2330, leaf_dq::GalacticModeClass_Set_Global_Timers);

// 0x1404b2bc0: GalacticModeClass slot 21. Original name unknown. Calls 0x14013d820
// with the pointer at [[this+0x90]+0x40], then tail-jumps to 0x140362c30 with
// (this, the float in xmm1).
void GalacticModeClass_Update_Sub_Then_Forward(void* self, float /*value: 0x140362c30 does not read xmm1*/) {
    auto* fields = static_cast<GalacticModeFields*>(self);
    leaf::Apply_Camera_Range_TD(fields->Sub_90->Ptr_40);
    leaf::Draw_Camera_Group_UP(self);
}
REIMPL_REPLACE(0x1404b2bc0, leaf_dq::GalacticModeClass_Update_Sub_Then_Forward);

// ---- IconComponentClass -----------------------------------------------------

struct Float4 {
    float V_0;
    float V_4;
    float V_8;
    float V_c;
};
static_assert(sizeof(Float4) == 0x10);

struct IconConfig {
    std::uint8_t Pad_00[0x3e4];
    std::uint8_t Flags_3e4;  // bit 2 gates the arming in slot 93
};
static_assert(offsetof(IconConfig, Flags_3e4) == 0x3e4);

struct IconComponentFields {
    std::uint8_t Pad_00[0x70];
    Float4 Color_70;             // RGBA copied whole by slot 2
    IconConfig* Config_80;
    std::uint8_t Pad_88[0x180 - 0x88];
    std::uint8_t Alpha_180;      // 0..255 bytes derived from Color_70
    std::uint8_t Red_181;
    std::uint8_t Green_182;
    std::uint8_t Blue_183;
    std::uint8_t Pad_184[0x248 - 0x184];
    std::uint64_t Qword_248;
    std::uint8_t Pad_250[0x258 - 0x250];
    std::uint64_t Qword_258;
    std::uint32_t Dword_260;
    std::uint32_t Dword_264;
    std::uint8_t Pad_268[0x270 - 0x268];
    std::uint8_t Flags_270;
};
static_assert(offsetof(IconComponentFields, Color_70) == 0x70);
static_assert(offsetof(IconComponentFields, Config_80) == 0x80);
static_assert(offsetof(IconComponentFields, Alpha_180) == 0x180);
static_assert(offsetof(IconComponentFields, Red_181) == 0x181);
static_assert(offsetof(IconComponentFields, Qword_248) == 0x248);
static_assert(offsetof(IconComponentFields, Qword_258) == 0x258);
static_assert(offsetof(IconComponentFields, Dword_260) == 0x260);
static_assert(offsetof(IconComponentFields, Dword_264) == 0x264);
static_assert(offsetof(IconComponentFields, Flags_270) == 0x270);

// 0x14034d900: IconComponentClass slot 93. Original name unknown. Does nothing
// unless the config at +0x80 is set and its byte at +0x3e4 has bit 2. Then it
// clears the qword at +0x248, stores value at +0x258, and sets bit 7 of +0x270
// from the flag argument, with bit 6 always set and the low six bits kept.
void IconComponentClass_Arm_Pending_Value(void* self, std::uint8_t flag, std::uint64_t value) {
    auto* fields = static_cast<IconComponentFields*>(self);
    if (fields->Config_80 == nullptr || (fields->Config_80->Flags_3e4 & 4) == 0) {
        return;
    }
    fields->Qword_248 = 0;
    fields->Qword_258 = value;
    fields->Flags_270 = static_cast<std::uint8_t>((fields->Flags_270 & 0x3f) |
                                                  static_cast<std::uint8_t>(flag << 7) | 0x40);
}
REIMPL_REPLACE(0x14034d900, leaf_dq::IconComponentClass_Arm_Pending_Value);
extern "C" void* Owned_Component_Method_14034d900() noexcept { return reinterpret_cast<void*>(&leaf_dq::IconComponentClass_Arm_Pending_Value); }

// Truncating float to int32 as cvttss2si does it: out-of-range and NaN give
// 0x80000000.
std::int32_t Truncate_Float_To_Int32(float value) {
    if (value >= -2147483648.0f && value < 2147483648.0f) {
        return static_cast<std::int32_t>(value);
    }
    return static_cast<std::int32_t>(0x80000000u);
}

// Channel byte: float * 255.0f (constant at .rdata 0x1408054e8), truncated.
std::uint8_t Channel_Byte(float channel) {
    return static_cast<std::uint8_t>(Truncate_Float_To_Int32(channel * 255.0f));
}

// 0x140351930: IconComponentClass slot 2. Original name unknown. A null color
// does nothing. Otherwise it copies the four floats to +0x70..+0x7f, and sets
// the byte bytes +0x181 (from [0]), +0x182 ([1]), +0x183 ([2]) and +0x180
// ([3]), each truncated from float * 255.
void IconComponentClass_Set_Color(void* self, const Float4* color) {
    if (color == nullptr) {
        return;
    }
    auto* fields = static_cast<IconComponentFields*>(self);
    fields->Color_70 = *color;
    fields->Red_181 = Channel_Byte(color->V_0);
    fields->Green_182 = Channel_Byte(color->V_4);
    fields->Blue_183 = Channel_Byte(color->V_8);
    fields->Alpha_180 = Channel_Byte(color->V_c);
}
REIMPL_REPLACE(0x140351930, leaf_dq::IconComponentClass_Set_Color);
extern "C" void* Owned_Component_Method_140351930() noexcept { return reinterpret_cast<void*>(&leaf_dq::IconComponentClass_Set_Color); }

// 0x140353300: IconComponentClass slot 72. Original name unknown. Copies the
// two dwords at the pointer to +0x260 and +0x264; a null pointer zeroes both.
void IconComponentClass_Set_Dword_Pair(void* self, const std::uint32_t* pair) {
    auto* fields = static_cast<IconComponentFields*>(self);
    if (pair == nullptr) {
        fields->Dword_260 = 0;
        fields->Dword_264 = 0;
        return;
    }
    fields->Dword_260 = pair[0];
    fields->Dword_264 = pair[1];
}
REIMPL_REPLACE(0x140353300, leaf_dq::IconComponentClass_Set_Dword_Pair);
extern "C" void* Owned_Component_Method_140353300() noexcept { return reinterpret_cast<void*>(&leaf_dq::IconComponentClass_Set_Dword_Pair); }

// ---- LandTeam locomotor behaviors -------------------------------------------

struct LandTeamSub {
    std::uint8_t Pad_00[0xec];
    std::uint32_t Dword_ec;
    std::uint32_t Dword_f0;
};
static_assert(offsetof(LandTeamSub, Dword_ec) == 0xec);
static_assert(offsetof(LandTeamSub, Dword_f0) == 0xf0);

struct LandTeamOwner {
    std::uint8_t Pad_00[0x78];
    std::uint8_t Area_78[1];  // embedded object at +0x78, passed by address to slot 95
    std::uint8_t Pad_79[0xa8 - 0x79];
    LandTeamSub* Sub_a8;
};
static_assert(offsetof(LandTeamOwner, Area_78) == 0x78);
static_assert(offsetof(LandTeamOwner, Sub_a8) == 0xa8);

struct LandTeamBehaviorFields {
    std::uint8_t Pad_00[0x28];
    LandTeamOwner* Owner_28;
};
static_assert(offsetof(LandTeamBehaviorFields, Owner_28) == 0x28);

// 0x1405ad320: LandTeamContainerLocomotorBehaviorClass slot 40. Original name
// unknown. Calls the base 0x14042c920(this, edx), then slot 46 with edx. If
// slot 46 returns true, the owner's sub-object gets 0x16 through
// Set_Dword_Field<0x48> (0x140559250; not null-checked in the original) and its
// qword at +0xec is cleared.
void LandTeamContainerLocomotorBehaviorClass_Set_Edx_Then_Reset_Entry(void* self, std::uint32_t edx) {
    leaf::Clear_Locomotor_And_Animate_YN(self, edx);
    if (!(*static_cast<SelfBoolMethod**>(self))[46](self, edx)) {
        return;
    }
    LandTeamSub* sub = static_cast<LandTeamBehaviorFields*>(self)->Owner_28->Sub_a8;
    tiny::Set_Dword_Field<0x48>(sub, 0x16);
    sub->Dword_ec = 0;  // the original stores a qword zero: both dwords
    sub->Dword_f0 = 0;
}
REIMPL_REPLACE(0x1405ad320, leaf_dq::LandTeamContainerLocomotorBehaviorClass_Set_Edx_Then_Reset_Entry);

// 0x1405ad3b0: LandTeamContainerLocomotorBehaviorClass slot 44. Original name
// unknown. Calls slot 46 with the rdx it was given. If that returns true and
// the owner's sub-object is set, it tail-calls Set_Dword_Field<0x48>(sub, 0x16).
void LandTeamContainerLocomotorBehaviorClass_Clear_Entry_If_Active(void* self, std::uint64_t rdx) {
    if (!(*static_cast<SelfBoolMethod**>(self))[46](self, rdx)) {
        return;
    }
    LandTeamSub* sub = static_cast<LandTeamBehaviorFields*>(self)->Owner_28->Sub_a8;
    if (sub == nullptr) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(sub, 0x16);
}
REIMPL_REPLACE(0x1405ad3b0, leaf_dq::LandTeamContainerLocomotorBehaviorClass_Clear_Entry_If_Active);

// 0x14062c920: LandTeamInfantryLocomotorBehaviorClass slot 9. Original name
// unknown. Calls the base 0x1404c2f90 with this and the rdx it was given, then
// slot 95 with the owner's +0x78 sub-object. If the owner's +0xa8 sub-object is
// set, it writes 0 through Set_Dword_Field<0x48> and clears its dword at +0xec.
void LandTeamInfantryLocomotorBehaviorClass_Attach_Then_Reset_Entry(void* self, std::uint64_t rdx) {
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(reinterpret_cast<GameObjectClass*>(rdx));
    LandTeamOwner* owner = static_cast<LandTeamBehaviorFields*>(self)->Owner_28;
    (*static_cast<SelfArgMethod**>(self))[95](self, static_cast<void*>(owner->Area_78));
    LandTeamSub* sub = owner->Sub_a8;
    if (sub == nullptr) {
        return;
    }
    tiny::Set_Dword_Field<0x48>(sub, 0);
    sub->Dword_ec = 0;
}
REIMPL_REPLACE(0x14062c920, leaf_dq::LandTeamInfantryLocomotorBehaviorClass_Attach_Then_Reset_Entry);

// 0x14062c9d0: LandTeamInfantryLocomotorBehaviorClass slot 10. Original name
// unknown. Calls the base 0x1404c3000 with this and the rdx it was given. If the
// byte argument (r8b) is nonzero, it calls slot 95 with the owner's +0x78
// sub-object.
void LandTeamInfantryLocomotorBehaviorClass_Reattach_Then_Maybe_Slot95(void* self, std::uint64_t rdx,
                                                                       std::uint8_t flag) {
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Reattach_To_Object(reinterpret_cast<GameObjectClass*>(rdx));
    if (flag == 0) {
        return;
    }
    LandTeamOwner* owner = static_cast<LandTeamBehaviorFields*>(self)->Owner_28;
    (*static_cast<SelfArgMethod**>(self))[95](self, static_cast<void*>(owner->Area_78));
}
REIMPL_REPLACE(0x14062c9d0, leaf_dq::LandTeamInfantryLocomotorBehaviorClass_Reattach_Then_Maybe_Slot95);

}  // namespace leaf_dq
