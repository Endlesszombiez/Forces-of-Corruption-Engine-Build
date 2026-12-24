#include "game/render/terrain_shadow_resources.hpp"
// Virtual group leaf_dn: methods of FlyingLocomotorBehaviorClass,
// JetPackLocomotorBehaviorClass, SimpleSpaceLocomotorBehaviorClass,
// ModelClass, TextComponentClass and alD3dTerrainRender. Original names are
// unknown for the callees; the names below describe what each function does.
// Functions that could not be reproduced exactly are listed in REPORT.txt.
#include <cmath>
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"

namespace leaf_dn {

// Three dwords copied as a unit (the original copies each dword separately).
struct Dword3 {
    std::uint32_t A;
    std::uint32_t B;
    std::uint32_t C;
};
static_assert(sizeof(Dword3) == 0xc);

// Game object reached from a locomotor behavior at +0x28.
struct GameObjectDn {
    std::uint8_t Pad0[0x78];
    std::uint8_t Sub_78;   // sub-object whose address is passed to vtable slot 95
    std::uint8_t Pad79[0x90 - 0x79];
    Dword3 Triple_90;      // +0x90: three dwords copied by slot 61
    std::uint8_t Pad9c[0xa8 - 0x9c];
    void* Pack_a8;         // locomotor data pack (LocomotorDataPackClass)
    std::uint8_t Padb0[0x298 - 0xb0];
    void* Type_298;        // object type (read by the collision speed helpers)
};
static_assert(offsetof(GameObjectDn, Sub_78) == 0x78);
static_assert(offsetof(GameObjectDn, Triple_90) == 0x90);
static_assert(offsetof(GameObjectDn, Pack_a8) == 0xa8);
static_assert(offsetof(GameObjectDn, Type_298) == 0x298);

// Locomotor behavior object: the game object it is attached to at +0x28.
struct LocomotorBehaviorDn {
    std::uint8_t Pad0[0x28];
    GameObjectDn* Owner_28;
};
static_assert(offsetof(LocomotorBehaviorDn, Owner_28) == 0x28);

// Locomotor data pack at game object +0xa8. +0x48 is the locomotor kind
// (written by tiny::Set_Dword_Field<0x48>, read as Kind_48 by the callers).
struct LocomotorPackDn {
    std::uint8_t Pad0[0x48];
    std::int32_t Kind_48;
    std::uint8_t Pad4c[0x28d - 0x4c];
    std::uint8_t Flag_28d;  // set to 1 by the JetPack slot 9 method
};
static_assert(offsetof(LocomotorPackDn, Kind_48) == 0x48);
static_assert(offsetof(LocomotorPackDn, Flag_28d) == 0x28d);

// Source object of ModelClass slot 8: three dwords at +0xc, +0x1c and +0x2c.
struct ModelSourceDn {
    std::uint8_t Pad0[0xc];
    std::uint32_t Dword_c;
    std::uint8_t Pad10[0x1c - 0x10];
    std::uint32_t Dword_1c;
    std::uint8_t Pad20[0x2c - 0x20];
    std::uint32_t Dword_2c;
};
static_assert(offsetof(ModelSourceDn, Dword_c) == 0xc);
static_assert(offsetof(ModelSourceDn, Dword_1c) == 0x1c);
static_assert(offsetof(ModelSourceDn, Dword_2c) == 0x2c);

// TextComponentClass fields touched by slots 36 and 45.
struct TextComponentDn {
    std::uint8_t Pad0[0xac];
    float Float_ac;
    std::uint8_t Padb0[0xb4 - 0xb0];
    std::int32_t Int_b4;
    std::uint8_t Padb8[0xc0 - 0xb8];
    std::uint8_t Byte_c0;
    std::uint8_t Pad_c1[0x174 - 0xc1];
    std::int32_t Int_174;
    std::int32_t Int_178;
};
static_assert(offsetof(TextComponentDn, Float_ac) == 0xac);
static_assert(offsetof(TextComponentDn, Int_b4) == 0xb4);
static_assert(offsetof(TextComponentDn, Byte_c0) == 0xc0);
static_assert(offsetof(TextComponentDn, Int_174) == 0x174);
static_assert(offsetof(TextComponentDn, Int_178) == 0x178);

// Two dwords read by TextComponentClass slot 45.
struct DwordPairDn {
    std::int32_t First;
    std::int32_t Second;
};
static_assert(sizeof(DwordPairDn) == 8);

// alD3dTerrainRender: a width x height grid of cell pointers.
struct TerrainGridDn {
    std::uint8_t Pad0[0x10];
    std::int32_t Width_10;
    std::int32_t Height_14;
    std::uint8_t Pad18[0x20 - 0x18];
    void** Cells_20;
};
static_assert(offsetof(TerrainGridDn, Width_10) == 0x10);
static_assert(offsetof(TerrainGridDn, Height_14) == 0x14);
static_assert(offsetof(TerrainGridDn, Cells_20) == 0x20);

struct TerrainCellDn {
    std::uint8_t Pad0[0xd8];
    std::uint8_t Flag_d8;
};
static_assert(offsetof(TerrainCellDn, Flag_d8) == 0xd8);

// Calls the virtual slot of the object's vtable (slot = byte offset / 8).
template <class Fn>
Fn Vtable_Slot(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}

// Kind value the locomotor code compares against (0x16 is the idle kind).
constexpr std::int32_t kKindIdle = 0x16;

// ---- 0x14063bed0 ------------------------------------------------------------
// FlyingLocomotorBehaviorClass slot 9. Attaches the behavior to the game object
// passed in rdx (BehaviorClass::Attach_To_Object, 0x1404c2f90), calls vtable
// slot 95 with the object's sub-object at +0x78, then sets the pack's kind to
// 0x16 when the pack exists. The owner is re-read after the virtual call.
void FlyingLocomotorBehaviorClass_Attach_Then_Set_Kind_16(void* self, void* game_object) {
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(game_object));
    auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
    GameObjectDn* owner = behavior->Owner_28;
    Vtable_Slot<void (*)(void*, void*)>(self, 0x2f8 / 8)(self, &owner->Sub_78);
    owner = behavior->Owner_28;
    auto* pack = static_cast<LocomotorPackDn*>(owner->Pack_a8);
    if (pack != nullptr) {
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{kKindIdle});
    }
}
REIMPL_REPLACE(0x14063bed0, FlyingLocomotorBehaviorClass_Attach_Then_Set_Kind_16);

// ---- 0x14063c210 ------------------------------------------------------------
// FlyingLocomotorBehaviorClass slot 40. Calls 0x14042c920 with edx, then the
// object's vtable slot 46 with edx. When that returns true, the pack's kind
// becomes 0x27 unless it is already 0x16. The pack is not null-checked.
void FlyingLocomotorBehaviorClass_Notify_Then_Set_Kind_27(void* self, std::uint32_t value) {
    leaf::Clear_Locomotor_And_Animate_YN(self, value);
    if (Vtable_Slot<bool (*)(void*, std::uint32_t)>(self, 0x170 / 8)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
        auto* pack = static_cast<LocomotorPackDn*>(behavior->Owner_28->Pack_a8);
        if (pack->Kind_48 != kKindIdle) {
            tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{0x27});
        }
    }
}
REIMPL_REPLACE(0x14063c210, FlyingLocomotorBehaviorClass_Notify_Then_Set_Kind_27);

// ---- 0x14063c260 ------------------------------------------------------------
// FlyingLocomotorBehaviorClass slot 61. Copies the owner's three dwords at
// +0x90 into out and returns out.
Dword3* FlyingLocomotorBehaviorClass_Copy_Triple_90(void* self, Dword3* out) {
    const GameObjectDn* owner = static_cast<LocomotorBehaviorDn*>(self)->Owner_28;
    out->A = owner->Triple_90.A;
    out->B = owner->Triple_90.B;
    out->C = owner->Triple_90.C;
    return out;
}
REIMPL_REPLACE(0x14063c260, FlyingLocomotorBehaviorClass_Copy_Triple_90);

// ---- 0x14063c2f0 ------------------------------------------------------------
// FlyingLocomotorBehaviorClass slot 43. Calls leaf_dd's
// LocomotorCommonClass_Pop_Queued_If_Marker_Matches (0x14042ce30) with edx,
// then vtable slot 46 with edx; on true the pack's kind becomes 0x16. The
// pack is not null-checked.
void FlyingLocomotorBehaviorClass_Pop_Then_Set_Kind_16(void* self, std::uint32_t value) {
    leaf_dd::LocomotorCommonClass_Pop_Queued_If_Marker_Matches(self, value);
    if (Vtable_Slot<bool (*)(void*, std::uint32_t)>(self, 0x170 / 8)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
        auto* pack = static_cast<LocomotorPackDn*>(behavior->Owner_28->Pack_a8);
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{kKindIdle});
    }
}
REIMPL_REPLACE(0x14063c2f0, FlyingLocomotorBehaviorClass_Pop_Then_Set_Kind_16);

// ---- 0x140640ef0 ------------------------------------------------------------
// JetPackLocomotorBehaviorClass slot 9. Same attach and slot 95 call as the
// flying version. The pack's kind is then cleared to 0 and its byte at +0x28d
// is set to 1 (when the pack exists).
void JetPackLocomotorBehaviorClass_Attach_Clear_Kind_Set_Flag(void* self, void* game_object) {
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(game_object));
    auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
    GameObjectDn* owner = behavior->Owner_28;
    Vtable_Slot<void (*)(void*, void*)>(self, 0x2f8 / 8)(self, &owner->Sub_78);
    owner = behavior->Owner_28;
    auto* pack = static_cast<LocomotorPackDn*>(owner->Pack_a8);
    if (pack != nullptr) {
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{0});
        pack->Flag_28d = 1;
    }
}
REIMPL_REPLACE(0x140640ef0, JetPackLocomotorBehaviorClass_Attach_Clear_Kind_Set_Flag);

// ---- 0x140640f40 ------------------------------------------------------------
// JetPackLocomotorBehaviorClass slot 40. Calls 0x14042c920 with edx, then vtable
// slot 46 with edx; on true the pack's kind becomes 0x16. Not null-checked.
void JetPackLocomotorBehaviorClass_Notify_Then_Set_Kind_16(void* self, std::uint32_t value) {
    leaf::Clear_Locomotor_And_Animate_YN(self, value);
    if (Vtable_Slot<bool (*)(void*, std::uint32_t)>(self, 0x170 / 8)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
        auto* pack = static_cast<LocomotorPackDn*>(behavior->Owner_28->Pack_a8);
        tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{kKindIdle});
    }
}
REIMPL_REPLACE(0x140640f40, JetPackLocomotorBehaviorClass_Notify_Then_Set_Kind_16);

// ---- 0x140640ff0 ------------------------------------------------------------
// JetPackLocomotorBehaviorClass slot 56. True when the owner has a pack whose
// kind is not 0x16.
bool JetPackLocomotorBehaviorClass_Pack_Kind_Not_Idle(void* self) {
    auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
    const auto* pack = static_cast<const LocomotorPackDn*>(behavior->Owner_28->Pack_a8);
    if (pack == nullptr) {
        return false;
    }
    return pack->Kind_48 != kKindIdle;
}
REIMPL_REPLACE(0x140640ff0, JetPackLocomotorBehaviorClass_Pack_Kind_Not_Idle);

// ---- 0x1406418f0 ------------------------------------------------------------
// JetPackLocomotorBehaviorClass slot 76. True when the owner is set and the
// pointer argument is null (the original tests rdx, which it never writes).
bool JetPackLocomotorBehaviorClass_Owner_Set_And_Arg_Null(void* self, void* arg) {
    auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
    if (behavior->Owner_28 == nullptr) {
        return false;
    }
    return arg == nullptr;
}
REIMPL_REPLACE(0x1406418f0, JetPackLocomotorBehaviorClass_Owner_Set_And_Arg_Null);

// ---- 0x140264a80 ------------------------------------------------------------
// ModelClass slot 8. Calls vtable slot 7 (rdx is passed through as the second
// argument), then copies dwords +0xc, +0x1c and +0x2c of the returned object to
// out[0..2]. Returns out.

// ---- 0x140624fe0 ------------------------------------------------------------
// SimpleSpaceLocomotorBehaviorClass slot 91. Zero when the owner is missing.
// Otherwise the type scalar (0x140372fe0, given the type and owner). When that
// scalar is zero (and not NaN) the result is the collision type speed
// (0x140370f00); otherwise the scalar itself.
float SimpleSpaceLocomotorBehaviorClass_Type_Scalar_Or_Speed(void* self) {
    auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
    GameObjectDn* owner = behavior->Owner_28;
    if (owner == nullptr) {
        return 0.0f;
    }
    void* type = owner->Type_298;
    const float scalar = static_cast<float>(leaf::Scaled_Movement_Speed_PS(type, static_cast<void*>(owner)));
    if (scalar != 0.0f || std::isnan(scalar)) {
        return scalar;
    }
    return collision::Collision_Type_Speed(type, owner);
}
REIMPL_REPLACE(0x140624fe0, SimpleSpaceLocomotorBehaviorClass_Type_Scalar_Or_Speed);

// ---- 0x140625410 ------------------------------------------------------------
// SimpleSpaceLocomotorBehaviorClass slot 40. Calls 0x14042c920 with edx, then
// vtable slot 46 with edx; on true sets the pack's kind to 0x16 when the pack
// exists.
void SimpleSpaceLocomotorBehaviorClass_Notify_Then_Set_Kind_16(void* self, std::uint32_t value) {
    leaf::Clear_Locomotor_And_Animate_YN(self, value);
    if (Vtable_Slot<bool (*)(void*, std::uint32_t)>(self, 0x170 / 8)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
        void* pack = behavior->Owner_28->Pack_a8;
        if (pack != nullptr) {
            tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{kKindIdle});
        }
    }
}
REIMPL_REPLACE(0x140625410, SimpleSpaceLocomotorBehaviorClass_Notify_Then_Set_Kind_16);

// ---- 0x1406255d0 ------------------------------------------------------------
// SimpleSpaceLocomotorBehaviorClass slot 43. Calls leaf_dd's
// LocomotorCommonClass_Pop_Queued_If_Marker_Matches (0x14042ce30) with edx,
// then vtable slot 46 with edx; on true sets the pack's kind to 0x16 when the
// pack exists.
void SimpleSpaceLocomotorBehaviorClass_Pop_Then_Set_Kind_16(void* self, std::uint32_t value) {
    leaf_dd::LocomotorCommonClass_Pop_Queued_If_Marker_Matches(self, value);
    if (Vtable_Slot<bool (*)(void*, std::uint32_t)>(self, 0x170 / 8)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
        void* pack = behavior->Owner_28->Pack_a8;
        if (pack != nullptr) {
            tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{kKindIdle});
        }
    }
}
REIMPL_REPLACE(0x1406255d0, SimpleSpaceLocomotorBehaviorClass_Pop_Then_Set_Kind_16);

// ---- 0x140626330 ------------------------------------------------------------
// SimpleSpaceLocomotorBehaviorClass slot 39. Calls leaf_dd's
// LocomotorCommonClass_Clear_Queued_If_Marker_Matches (0x14042cfc0) with edx,
// then vtable slot 46 with edx. On true, when the pack has no last element
// (collision::Collision_Last_Ticket returns null) the pack's kind becomes 0x16.
void SimpleSpaceLocomotorBehaviorClass_Clear_Then_Set_Kind_16_If_Empty(void* self,
                                                                       std::uint32_t value) {
    leaf_dd::LocomotorCommonClass_Clear_Queued_If_Marker_Matches(self, value);
    if (Vtable_Slot<bool (*)(void*, std::uint32_t)>(self, 0x170 / 8)(self, value)) {
        auto* behavior = static_cast<LocomotorBehaviorDn*>(self);
        void* pack = behavior->Owner_28->Pack_a8;
        if (collision::Collision_Last_Ticket(pack) == nullptr) {
            tiny::Set_Dword_Field<0x48>(pack, std::uint32_t{kKindIdle});
        }
    }
}
REIMPL_REPLACE(0x140626330, SimpleSpaceLocomotorBehaviorClass_Clear_Then_Set_Kind_16_If_Empty);

// ---- 0x14034bd20 ------------------------------------------------------------
// TextComponentClass slot 36. The second argument (rdx) is never read. When the
// flag byte is zero, stores the stack dword at +0xb4 and the float at +0xac.
// Always replaces bit 4 of the byte at +0xc0 with the flag (flag << 4).
void TextComponentClass_Set_Float_Int_And_Flag_Bit4(void* self,
                                                    [[maybe_unused]] std::uintptr_t unused_rdx,
                                                    std::uint8_t flag, float value_ac,
                                                    std::int32_t value_b4) {
    auto* text = static_cast<TextComponentDn*>(self);
    if (flag == 0) {
        text->Int_b4 = value_b4;
        text->Float_ac = value_ac;
    }
    const auto shifted = static_cast<std::uint8_t>(flag << 4);
    text->Byte_c0 = static_cast<std::uint8_t>((text->Byte_c0 & 0xef) | shifted);
}
REIMPL_REPLACE(0x14034bd20, TextComponentClass_Set_Float_Int_And_Flag_Bit4);
extern "C" void* Owned_Component_Method_14034bd20() noexcept { return reinterpret_cast<void*>(&TextComponentClass_Set_Float_Int_And_Flag_Bit4); }

// ---- 0x140354b20 ------------------------------------------------------------
// TextComponentClass slot 45. Copies the two dwords of src to +0x174 and +0x178.
void TextComponentClass_Copy_Pair_174(void* self, const DwordPairDn* src) {
    auto* text = static_cast<TextComponentDn*>(self);
    text->Int_174 = src->First;
    text->Int_178 = src->Second;
}
REIMPL_REPLACE(0x140354b20, TextComponentClass_Copy_Pair_174);
extern "C" void* Owned_Component_Method_140354b20() noexcept { return reinterpret_cast<void*>(&TextComponentClass_Copy_Pair_174); }

// ---- 0x14018fd50 ------------------------------------------------------------
// alD3dTerrainRender slot 9. Returns the byte at +0xd8 of the cell at (x, y).
// Cells are stored row-major: index = y * width + x. Returns 0 when x or y is
// outside the grid (the original's bool path zero-fills al only; 0 is returned
// as a full value here, which the callers read the same way).
std::uint32_t alD3dTerrainRender_Get_Cell_Flag_D8(void* self, std::int32_t x, std::int32_t y) {
    return engine::graphics::Terrain_Patch_Visibility(self,x,y);
}
REIMPL_REPLACE(0x14018fd50, alD3dTerrainRender_Get_Cell_Flag_D8);

}  // namespace leaf_dn
