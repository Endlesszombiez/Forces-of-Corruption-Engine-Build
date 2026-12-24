#include "game/gameobject/definition_scale.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
// Leaf group ge: field readers and scaled-value routines that are same-shape
// twins of recovered functions in other groups. The differing field offsets
// and the object layouts they imply are named here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"

namespace {

// Mode sub-object: byte +1 holds the flags that suppress the mode factor.
struct ModeSubGe {
    std::uint8_t Pad0[0x1];
    std::uint8_t Flags_1;
};
static_assert(offsetof(ModeSubGe, Flags_1) == 0x1);

// Owners of the scaled float at +0x390 (0x14037xxxx twin of 0x14037..3a0) and
// at +0x38c. Both keep the mode sub-object pointer at +0x790.
struct ModeOwnerGe390 {
    std::uint8_t Pad0[0x390];
    float Value_390;
    std::uint8_t Pad394[0x790 - 0x394];
    ModeSubGe* Sub_790;
};
static_assert(offsetof(ModeOwnerGe390, Value_390) == 0x390);
static_assert(offsetof(ModeOwnerGe390, Sub_790) == 0x790);

struct ModeOwnerGe38c {
    std::uint8_t Pad0[0x38c];
    float Value_38c;
    std::uint8_t Pad390[0x790 - 0x390];
    ModeSubGe* Sub_790;
};
static_assert(offsetof(ModeOwnerGe38c, Value_38c) == 0x38c);
static_assert(offsetof(ModeOwnerGe38c, Sub_790) == 0x790);

// Scaled_Offset_B layout for the owner whose embedded objects sit at +0xc8 and
// +0x158 and whose floats are at +0x98, +0x33c and +0x344.
struct ScaleOwnerGe {
    std::uint8_t Pad0[0x98];
    float F98;
    std::uint8_t Pad9c[0xc8 - 0x9c];
    std::uint8_t Obj_c8[1];  // embedded object; only its address is used
    std::uint8_t Pad_c9[0x158 - 0xc9];
    std::uint8_t Obj_158[1];  // embedded object; only its address is used
    std::uint8_t Pad159[0x33c - 0x159];
    float Fb4_33c;
    std::uint8_t Pad340[0x344 - 0x340];
    float Fbc_344;
};
static_assert(offsetof(ScaleOwnerGe, F98) == 0x98);
static_assert(offsetof(ScaleOwnerGe, Obj_c8) == 0xc8);
static_assert(offsetof(ScaleOwnerGe, Obj_158) == 0x158);
static_assert(offsetof(ScaleOwnerGe, Fb4_33c) == 0x33c);
static_assert(offsetof(ScaleOwnerGe, Fbc_344) == 0x344);

// Sound type with DefaultSound at +0xf90 and AbilitySound at +0x14c0; the
// special sound stays at +0xfa0.
struct SoundTypeCIGe {
    std::uint8_t Pad0[0xf90];
    void* DefaultSound;
    std::uint8_t Pad_f98[0xfa0 - 0xf98];
    void* SpecialSound;
    std::uint8_t Pad_fa8[0x14c0 - 0xfa8];
    void* AbilitySound;
};
static_assert(offsetof(SoundTypeCIGe, DefaultSound) == 0xf90);
static_assert(offsetof(SoundTypeCIGe, SpecialSound) == 0xfa0);
static_assert(offsetof(SoundTypeCIGe, AbilitySound) == 0x14c0);

struct SoundObjectCIGe {
    std::uint8_t Pad0[0x110];
    void* Children;
    std::uint8_t Pad118[0x298 - 0x118];
    SoundTypeCIGe* Type;
    std::uint8_t Pad2a0[0x2b0 - 0x2a0];
    SoundObjectCIGe* Parent;
    std::uint8_t Pad2b8[0x348 - 0x2b8];
    std::int8_t ChildTag;
    std::uint8_t Pad349[0x35b - 0x349];
    std::int8_t ParentTag;
    std::uint8_t Pad35c[0x391 - 0x35c];
    std::int8_t Tag391;
    std::int8_t Tag392;
    std::uint8_t Pad393[0x3a2 - 0x393];
    std::uint8_t Flags;
};
static_assert(offsetof(SoundObjectCIGe, Children) == 0x110);
static_assert(offsetof(SoundObjectCIGe, Type) == 0x298);
static_assert(offsetof(SoundObjectCIGe, Parent) == 0x2b0);
static_assert(offsetof(SoundObjectCIGe, ChildTag) == 0x348);
static_assert(offsetof(SoundObjectCIGe, ParentTag) == 0x35b);
static_assert(offsetof(SoundObjectCIGe, Tag391) == 0x391);
static_assert(offsetof(SoundObjectCIGe, Tag392) == 0x392);
static_assert(offsetof(SoundObjectCIGe, Flags) == 0x3a2);

// Calls virtual slot `slot` of the object, which returns float in xmm0 and
// takes only the object.
float Call_Float_Vslot_Ge(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<float (*)(void*)>(vtable[slot])(object);
}

// Mode factor applied to the scaled values: 1.0 when the flag bit 0 of the
// sub-object is set; otherwise a value chosen by the manager (or the global
// mode) times the global at 0x140a28568.
float Mode_Scale_Factor_Ge(const ModeSubGe* sub) {
    float factor = 1.0f;  // .rdata 0x1407ffaf8
    if ((sub->Flags_1 & 1) == 0) {
        void* manager = *engine::modes::Manager_Field<void*,0x38>();
        std::int32_t mode;
        if (manager != nullptr) {
            using ModeFn = std::int32_t (*)(void*);
            void** vtable = *static_cast<void***>(manager);
            mode = reinterpret_cast<ModeFn>(vtable[0xe0 / 8])(manager);
        } else {
            mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
        }
        if (mode == 2) {
            factor = *engine::config::Game_Constants_Field<float,0x15c0>();
        } else if (mode == 1) {
            factor = *engine::config::Game_Constants_Field<float,0x15c4>();
        } else if (mode == 0) {
            factor = *engine::config::Game_Constants_Field<float,0x15bc>();
        }
        factor *= *(&engine::gameobject::Definition_Scale());
    }
    return factor;
}

}  // namespace

namespace leaf_ge {

// 0x140370fd0. Original name unknown. Returns the mode factor times the float
// at +0x390 (the same routine as Scaled_Field_3A0_By_Mode, 0x140372440, with
// a different field).
float Scaled_Field_390_By_Mode(void* self) {
    auto* owner = static_cast<ModeOwnerGe390*>(self);
    return Mode_Scale_Factor_Ge(owner->Sub_790) * owner->Value_390;
}
REIMPL_REPLACE(0x140370fd0, leaf_ge::Scaled_Field_390_By_Mode);

// 0x1401ec730. Original name unknown. Same as Scaled_Offset_B (0x1401d5e20) on
// this owner's layout: slot 17 on the object at +0xc8, slot 15 on the one at
// +0x158, and the floats at +0x98, +0x344 and +0x33c.
float Scaled_Offset_B_Variant(void* self) {
    auto* owner = static_cast<ScaleOwnerGe*>(self);
    const float v1 = Call_Float_Vslot_Ge(owner->Obj_c8, 17);
    float product = (owner->Fbc_344 - v1) * owner->F98;
    if (!(product > 0.0f)) {
        product = 0.0f;
    }
    const float v2 = Call_Float_Vslot_Ge(owner->Obj_c8, 17);
    const float limit = owner->Fbc_344 - v2;
    if (limit <= product) {
        const float v3 = Call_Float_Vslot_Ge(owner->Obj_c8, 17);
        product = owner->Fbc_344 - v3;
    }
    const float v4 = Call_Float_Vslot_Ge(owner->Obj_158, 15);
    return (v4 + owner->Fb4_33c) + product;
}
REIMPL_REPLACE(0x1401ec730, leaf_ge::Scaled_Offset_B_Variant);

}  // namespace leaf_ge

namespace leaf {

// 0x140372560. Original name unknown. As above, with the float at +0x38c.
float Scaled_Field_38C_By_Mode(void* self) {
    auto* owner = static_cast<ModeOwnerGe38c*>(self);
    return Mode_Scale_Factor_Ge(owner->Sub_790) * owner->Value_38c;
}
REIMPL_REPLACE(0x140372560, leaf::Scaled_Field_38C_By_Mode);

// 0x1403739a0. Original name unknown. Same as Select_Type_Sound_CI (0x140373700)
// on the type layout above: default sound at +0xf90 and ability sound at +0x14c0.
void* Select_Type_Sound_CI_Variant(void* type, void* object) {
    auto* self = static_cast<SoundTypeCIGe*>(type);
    auto* target = static_cast<SoundObjectCIGe*>(object);
    if (!target) return self->DefaultSound;
    if (target->Tag391 != -1 || target->Tag392 != -1) return self->DefaultSound;
    auto* parent = target->Parent;
    if (parent) {
        if (parent->ParentTag != -1) return self->DefaultSound;
        if (parent->Flags & 8) return self->SpecialSound;
        target = parent;
    }
    if (target->ChildTag != -1) {
        if (!target->Children) return nullptr;
        target = static_cast<SoundObjectCIGe*>(leaf::Get_First_Node_Link(target->Children));
    }
    std::uint32_t ability = 0;
    if (static_cast<bool>(leaf::Find_Active_Type_Ability_CL(target, &ability)) && self->AbilitySound) {
        return self->AbilitySound;
    }
    if (target && target->Type->DefaultSound) return target->Type->DefaultSound;
    return self->DefaultSound;
}
REIMPL_REPLACE(0x1403739a0, leaf::Select_Type_Sound_CI_Variant);

}  // namespace leaf
