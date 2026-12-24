// Leaf group df: virtual methods of TeamTargetingBehaviorClass, ButtonComponentClass
// and alD3dEffectInstance (see ASSIGNMENT.txt and VIRTUAL_ROUND.txt). Each struct
// declares only the fields these routines touch, at the offsets the original uses.
// Original names are unknown unless the RTTI class name is given. Methods that
// tail-jump or call through a vtable of a class whose signature is not confirmed
// are not written here; REPORT.txt lists them with the reason.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"

// Recovered elsewhere (0x140215a30, game/crc32.cpp) and called directly.
namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_df {

// ---- Layouts: TeamTargetingBehaviorClass (0x1408afd90) ----------------------

// Element of the owner's link chain at +0x2b8 -> +0x20 -> +0x10.
struct OwnerLinkLeafObject {
    std::uint8_t Pad_00[0x10];
    std::int32_t Field_10;
};
static_assert(offsetof(OwnerLinkLeafObject, Field_10) == 0x10);

struct OwnerLinkObject {
    std::uint8_t Pad_00[0x20];
    OwnerLinkLeafObject* Leaf_20;
};
static_assert(offsetof(OwnerLinkObject, Leaf_20) == 0x20);

// Target record pointed to by the owner at +0xf0 (original name unknown).
struct TargetRecordObject {
    std::uint8_t Pad_00[0x8];
    std::uint64_t Field_08;
    std::uint8_t Pad_10[0x8];
    std::int32_t Field_18;
    std::uint8_t Pad_1c[0x4];
    std::int32_t Field_20;
};
static_assert(offsetof(TargetRecordObject, Field_08) == 0x8);
static_assert(offsetof(TargetRecordObject, Field_18) == 0x18);
static_assert(offsetof(TargetRecordObject, Field_20) == 0x20);

// The owner object stored at +0x28 of a TeamTargetingBehaviorClass (and passed to
// BehaviorClass::Attach_To_Object). Original name unknown.
struct TargetOwnerObject {
    std::uint8_t Pad_00[0x78];
    float Position_78[3];
    std::uint8_t Pad_84[0x6c];
    TargetRecordObject* Record_f0;
    std::uint8_t Pad_f8[0x2b8 - 0xf8];
    OwnerLinkObject* Link_2b8;
};
static_assert(offsetof(TargetOwnerObject, Position_78) == 0x78);
static_assert(offsetof(TargetOwnerObject, Record_f0) == 0xf0);
static_assert(offsetof(TargetOwnerObject, Link_2b8) == 0x2b8);

struct TeamTargetingBehaviorObject {
    void* Vtable_00;
    std::uint8_t Pad_08[0x20];
    TargetOwnerObject* Owner_28;
};
static_assert(offsetof(TeamTargetingBehaviorObject, Owner_28) == 0x28);

// ---- Layouts: ButtonComponentClass (0x140863b60) ---------------------------

struct ButtonComponentObject {
    std::uint8_t Pad_000[0x284];
    std::int8_t Field_284;          // sign bit tested by 0x14034ca80
    std::uint8_t Pad_285[0x3];
    float Color_Float_288[4];       // RGBA floats copied by 0x140351140
    void** Field_298;               // default-substituted by 0x14034bf60
    std::uint8_t Pad_2a0[0x68];
    std::uint8_t Color_Byte_A_308;  // alpha byte: written from the 4th float
    std::uint8_t Color_Byte_R_309;
    std::uint8_t Color_Byte_G_30a;
    std::uint8_t Color_Byte_B_30b;
    std::uint8_t Pad_30c[0x104];
    std::uint8_t Sub_410[0x50];     // sub-object returned by 0x14034bec0 (selector 0)
    std::uint8_t Sub_460[0xb4];     // sub-object returned by 0x14034bec0 (selector != 0); size not known
    float Field_514;
    float Field_518;
    std::uint8_t Pad_51c[0x14];
    float Field_530;
};
static_assert(offsetof(ButtonComponentObject, Field_284) == 0x284);
static_assert(offsetof(ButtonComponentObject, Color_Float_288) == 0x288);
static_assert(offsetof(ButtonComponentObject, Field_298) == 0x298);
static_assert(offsetof(ButtonComponentObject, Color_Byte_A_308) == 0x308);
static_assert(offsetof(ButtonComponentObject, Color_Byte_R_309) == 0x309);
static_assert(offsetof(ButtonComponentObject, Color_Byte_G_30a) == 0x30a);
static_assert(offsetof(ButtonComponentObject, Color_Byte_B_30b) == 0x30b);
static_assert(offsetof(ButtonComponentObject, Sub_410) == 0x410);
static_assert(offsetof(ButtonComponentObject, Sub_460) == 0x460);
static_assert(offsetof(ButtonComponentObject, Field_514) == 0x514);
static_assert(offsetof(ButtonComponentObject, Field_518) == 0x518);
static_assert(offsetof(ButtonComponentObject, Field_530) == 0x530);

// ---- Layouts: alD3dEffectInstance (0x14081b370) ----------------------------

// Entry of the effect instance's list at +0x38 (8-byte pointers) with an int32 hash at +0x10.
struct NamedEntryObject {
    std::uint8_t Pad_00[0x10];
    std::int32_t Hash_10;
};
static_assert(offsetof(NamedEntryObject, Hash_10) == 0x10);

struct D3dEffectInstanceObject {
    void* Vtable_00;
    std::uint8_t Pad_08[0x28];
    void* Field_30;
    NamedEntryObject** Entries_Begin_38;
    NamedEntryObject** Entries_End_40;
};
static_assert(offsetof(D3dEffectInstanceObject, Field_30) == 0x30);
static_assert(offsetof(D3dEffectInstanceObject, Entries_Begin_38) == 0x38);
static_assert(offsetof(D3dEffectInstanceObject, Entries_End_40) == 0x40);

// ---- TeamTargetingBehaviorClass --------------------------------------------

// 0x140567060 (TeamTargetingBehaviorClass slot 30). Original name unknown.
// Returns the Field_18 id of the owner's target record, or -1 when the owner or the
// record is missing.
std::int32_t TeamTargetingBehaviorClass_Get_Owner_Record_Id(void* self) {
    auto* behavior = static_cast<TeamTargetingBehaviorObject*>(self);
    TargetOwnerObject* owner = behavior->Owner_28;
    if (owner != nullptr && owner->Record_f0 != nullptr) {
        return owner->Record_f0->Field_18;
    }
    return -1;
}

// 0x140567080 (TeamTargetingBehaviorClass slot 28). Original name unknown. True when
// the owner has a target record whose qword at +0x8 is nonzero; false otherwise.
bool TeamTargetingBehaviorClass_Owner_Record_Has_Field08(void* self) {
    auto* behavior = static_cast<TeamTargetingBehaviorObject*>(self);
    TargetOwnerObject* owner = behavior->Owner_28;
    if (owner == nullptr || owner->Record_f0 == nullptr) {
        return false;
    }
    return owner->Record_f0->Field_08 != 0;
}

// 0x1405688c0 (TeamTargetingBehaviorClass slot 45). Original name unknown. Calls this
// object's own slot 46 (0x170 / 8; that function is 0x1405683a0, which returns bool)
// with (this, owner + 0x78, arg2, arg3). The original tail-jumps there, so the bool
// result is returned unchanged. The owner is not null-checked: the address is
// computed from the stored pointer as is.
bool TeamTargetingBehaviorClass_Forward_Slot46_With_Position(void* self, void* arg2, std::uintptr_t arg3) {
    auto* behavior = static_cast<TeamTargetingBehaviorObject*>(self);
    const std::uintptr_t owner_address = reinterpret_cast<std::uintptr_t>(behavior->Owner_28);
    void* position = reinterpret_cast<void*>(owner_address + offsetof(TargetOwnerObject, Position_78));
    using Slot46Fn = bool (*)(void* self, void* position, void* arg2, std::uintptr_t arg3);
    void** vtable = *static_cast<void***>(self);
    return reinterpret_cast<Slot46Fn>(vtable[46])(self, position, arg2, arg3);
}

// ---- ButtonComponentClass --------------------------------------------------

// 0x14034bec0 (ButtonComponentClass slot 80). Original name unknown. Returns the
// address of the sub-object at +0x460 when `selector` is nonzero, else the one at
// +0x410.
void* ButtonComponentClass_Select_Sub_Object(void* self, std::int32_t selector) {
    auto* button = static_cast<ButtonComponentObject*>(self);
    if (selector != 0) {
        return button->Sub_460;
    }
    return button->Sub_410;
}

// 0x14034bf60 (ButtonComponentClass slot 32). Original name unknown. Returns the
// pointer stored at +0x298 when it is set; otherwise the address of the global at
// 0x1407ff8a8 (the address itself, not its contents).
void** ButtonComponentClass_Get_Field_298_Or_Default(void* self) {
    auto* button = static_cast<ButtonComponentObject*>(self);
    void** value = button->Field_298;
    if (value != nullptr) {
        return value;
    }
    return reimpl::at<void*>(0x1407ff8a8);
}

// 0x14034ca80 (ButtonComponentClass slot 88). Original name unknown. Writes a float
// pair to `out` and returns `out`. When the sign bit of the byte at +0x284 is set,
// out[0] = Field_514 * Field_530 and out[1] = Field_518 * Field_530; otherwise both
// are zero (the original stores them as one zero qword).
float* ButtonComponentClass_Get_Scaled_Size_Or_Zero(void* self, float* out) {
    auto* button = static_cast<ButtonComponentObject*>(self);
    if (button->Field_284 < 0) {
        out[1] = button->Field_518 * button->Field_530;
        out[0] = button->Field_514 * button->Field_530;
        return out;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    return out;
}

// 0x140351140 (ButtonComponentClass slot 3). Original name unknown. Does nothing
// when `rgba` is null. Otherwise copies the four floats to +0x288 and stores each
// one scaled by 255 and truncated toward zero (cvttss2si, low byte) as bytes:
// +0x309 = rgba[0], +0x30a = rgba[1], +0x30b = rgba[2], +0x308 = rgba[3].
void ButtonComponentClass_Set_Color(void* self, const float* rgba) {
    if (rgba == nullptr) {
        return;
    }
    auto* button = static_cast<ButtonComponentObject*>(self);
    for (int i = 0; i < 4; ++i) {
        button->Color_Float_288[i] = rgba[i];
    }
    const auto to_byte = [](float value) {
        return static_cast<std::uint8_t>(static_cast<std::int32_t>(value * 255.0f));
    };
    button->Color_Byte_R_309 = to_byte(rgba[0]);
    button->Color_Byte_G_30a = to_byte(rgba[1]);
    button->Color_Byte_B_30b = to_byte(rgba[2]);
    button->Color_Byte_A_308 = to_byte(rgba[3]);
}

// ---- alD3dEffectInstance ---------------------------------------------------

// 0x14018b7d0 (alD3dEffectInstance slot 17). Original name unknown. Hashes the
// C string with game::crc32_bytes (seed 0, length = strlen truncated to 32 bits)
// and returns the index of the first entry in the list at +0x38..+0x40 (8-byte
// pointers) whose int32 at +0x10 equals the hash. Returns 0xffffffff when no entry
// matches or the list is empty. The hash is computed before the list is read.
std::uint32_t alD3dEffectInstance_Find_Entry_Index_By_Name(void* self, const char* name) {
    auto* object = static_cast<D3dEffectInstanceObject*>(self);
    const auto length = static_cast<std::uint32_t>(std::strlen(name));
    const auto hash = static_cast<std::int32_t>(game::crc32_bytes(name, length, 0U));
    const auto begin_address = reinterpret_cast<std::intptr_t>(object->Entries_Begin_38);
    const auto end_address = reinterpret_cast<std::intptr_t>(object->Entries_End_40);
    const auto count = static_cast<std::size_t>((end_address - begin_address) >> 3);
    for (std::size_t index = 0; index < count; ++index) {
        if (object->Entries_Begin_38[index]->Hash_10 == hash) {
            return static_cast<std::uint32_t>(index);
        }
    }
    return 0xffffffffU;
}

}  // namespace leaf_df

REIMPL_REPLACE(0x140567060, leaf_df::TeamTargetingBehaviorClass_Get_Owner_Record_Id);
REIMPL_REPLACE(0x140567080, leaf_df::TeamTargetingBehaviorClass_Owner_Record_Has_Field08);
REIMPL_REPLACE(0x1405688c0, leaf_df::TeamTargetingBehaviorClass_Forward_Slot46_With_Position);
REIMPL_REPLACE(0x14034bec0, leaf_df::ButtonComponentClass_Select_Sub_Object);
extern "C" void* Owned_Component_Method_14034bec0() noexcept { return reinterpret_cast<void*>(&leaf_df::ButtonComponentClass_Select_Sub_Object); }
REIMPL_REPLACE(0x14034bf60, leaf_df::ButtonComponentClass_Get_Field_298_Or_Default);
extern "C" void* Owned_Component_Method_14034bf60() noexcept { return reinterpret_cast<void*>(&leaf_df::ButtonComponentClass_Get_Field_298_Or_Default); }
REIMPL_REPLACE(0x14034ca80, leaf_df::ButtonComponentClass_Get_Scaled_Size_Or_Zero);
extern "C" void* Owned_Component_Method_14034ca80() noexcept { return reinterpret_cast<void*>(&leaf_df::ButtonComponentClass_Get_Scaled_Size_Or_Zero); }
REIMPL_REPLACE(0x140351140, leaf_df::ButtonComponentClass_Set_Color);
extern "C" void* Owned_Component_Method_140351140() noexcept { return reinterpret_cast<void*>(&leaf_df::ButtonComponentClass_Set_Color); }
REIMPL_REPLACE(0x14018b7d0, leaf_df::alD3dEffectInstance_Find_Entry_Index_By_Name);
