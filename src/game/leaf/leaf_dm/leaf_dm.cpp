#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group dm: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI; the helper names
// describe what the code does because the original names are unknown.
// Untouched argument registers that flow into a call are passed through as
// parameters, so the callee sees the same values the original gives it.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_qz/leaf_api_qz.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"

namespace leaf_dm {

// ---- layouts ----------------------------------------------------------------

// Four dwords or floats, copied whole by TextureRectClass slot 5.
struct Float4 {
    float V_0;
    float V_4;
    float V_8;
    float V_c;
};
static_assert(sizeof(Float4) == 0x10);

// Result pair written through the out pointer by the BarComponent getters.
struct Float2 {
    float V_0;
    float V_4;
};
static_assert(sizeof(Float2) == 0x8);

// Partial TextureRectClass (rectangle at +0x1c..+0x28).
struct TextureRectObject {
    void* Vtable_00;
    Float4 Block_08;  // 0x08..0x18
    std::uint8_t Pad18[0x4];
    float X_1c;
    float Y_20;
    float W_24;
    float H_28;
    std::uint8_t Pad2c[0x54];
    std::int32_t Int_80;
    std::int32_t Int_84;
    std::int32_t Int_88;
    std::int32_t Int_8c;
};
static_assert(offsetof(TextureRectObject, Block_08) == 0x8);
static_assert(offsetof(TextureRectObject, X_1c) == 0x1c);
static_assert(offsetof(TextureRectObject, Y_20) == 0x20);
static_assert(offsetof(TextureRectObject, W_24) == 0x24);
static_assert(offsetof(TextureRectObject, H_28) == 0x28);
static_assert(offsetof(TextureRectObject, Int_80) == 0x80);
static_assert(offsetof(TextureRectObject, Int_8c) == 0x8c);

// 0x50-byte entry of the BarComponent arrays that begin at +0xc8 and +0xe0.
// The embedded copy at +0x288 has the same layout; the original stores 100 in
// its I_2c dword after copying it there.
struct BarEntry {
    std::uint8_t Pad0[0x14];
    float A_14;
    float B_18;
    std::uint8_t Pad1c[0x10];
    std::int32_t I_2c;
    float C_30;
    std::uint8_t Pad34[0x1c];
};
static_assert(sizeof(BarEntry) == 0x50);
static_assert(offsetof(BarEntry, A_14) == 0x14);
static_assert(offsetof(BarEntry, B_18) == 0x18);
static_assert(offsetof(BarEntry, I_2c) == 0x2c);
static_assert(offsetof(BarEntry, C_30) == 0x30);

// Partial BarComponentClass.
struct BarComponentObject {
    void* Vtable_00;
    std::uint8_t Pad08[0xa4];
    float F_ac;
    std::uint8_t Padb0[0x4];
    std::int32_t I_b4;
    std::uint8_t Padb8[0x8];
    std::uint8_t Flags_c0;  // bit 4 holds the flag passed to slot 36
    std::uint8_t Padc1[0x7];
    BarEntry* Begin_c8;  // {begin, end} pair used as one list object
    BarEntry* End_d0;
    std::uint8_t Padd8[0x8];
    BarEntry* Begin_e0;  // second {begin, end} pair
    BarEntry* End_e8;
    std::uint8_t Padf0[0x15c];
    float F_24c;
    float F_250;
    std::uint8_t Pad254[0x14];
    float F_268;
    std::uint8_t Pad26c[0x1c];
    BarEntry Elem_288;
    std::uint8_t Pad2d8[0x4];
    std::int32_t Index_2dc;
    std::uint8_t Pad2e0[0x8];
    std::int32_t Index_2e8;
};
static_assert(offsetof(BarComponentObject, F_ac) == 0xac);
static_assert(offsetof(BarComponentObject, I_b4) == 0xb4);
static_assert(offsetof(BarComponentObject, Flags_c0) == 0xc0);
static_assert(offsetof(BarComponentObject, Begin_c8) == 0xc8);
static_assert(offsetof(BarComponentObject, End_d0) == 0xd0);
static_assert(offsetof(BarComponentObject, Begin_e0) == 0xe0);
static_assert(offsetof(BarComponentObject, End_e8) == 0xe8);
static_assert(offsetof(BarComponentObject, F_24c) == 0x24c);
static_assert(offsetof(BarComponentObject, F_250) == 0x250);
static_assert(offsetof(BarComponentObject, F_268) == 0x268);
static_assert(offsetof(BarComponentObject, Elem_288) == 0x288);
static_assert(offsetof(BarComponentObject, Index_2dc) == 0x2dc);
static_assert(offsetof(BarComponentObject, Index_2e8) == 0x2e8);

// Partial SpaceModeClass: two sub objects at +0x320 and +0x328, pointer +0x1a0.
struct SpaceModeObject {
    void* Vtable_00;
    std::uint8_t Pad08[0x198];
    void* Ptr_1a0;
    std::uint8_t Pad1a8[0x178];
    void* Sub_320;
    void* Sub_328;
};
static_assert(offsetof(SpaceModeObject, Ptr_1a0) == 0x1a0);
static_assert(offsetof(SpaceModeObject, Sub_320) == 0x320);
static_assert(offsetof(SpaceModeObject, Sub_328) == 0x328);

// Sub object at +0xa8 of a game object: an int at +0x48, a dword pair at
// +0xec/+0xf0 that the original clears with one qword store, and a 64-bit key
// at +0x278.
struct SubA8 {
    std::uint8_t Pad0[0x48];
    std::int32_t I_48;
    std::uint8_t Pad4c[0xa0];
    std::uint32_t Lo_ec;
    std::uint32_t Hi_f0;
    std::uint8_t Padf4[0x184];
    std::uint64_t Key_278;
};
static_assert(offsetof(SubA8, I_48) == 0x48);
static_assert(offsetof(SubA8, Lo_ec) == 0xec);
static_assert(offsetof(SubA8, Hi_f0) == 0xf0);
static_assert(offsetof(SubA8, Key_278) == 0x278);

// Sub object at +0x298 of a game object (combatant owners).
struct CombatantSub {
    std::uint8_t Pad0[0xb8];
    std::uint8_t Flag_b8;
    std::uint8_t Padb9[0x654 - 0xb9];
    std::int32_t Int_654;
    std::uint8_t Pad658[0xdec - 0x658];
    float Float_dec;
};
static_assert(offsetof(CombatantSub, Flag_b8) == 0xb8);
static_assert(offsetof(CombatantSub, Int_654) == 0x654);
static_assert(offsetof(CombatantSub, Float_dec) == 0xdec);

// Partial game object used as a behavior owner.
struct OwnerObject {
    std::uint8_t Pad0[0x78];
    std::uint8_t Pad_78[0x30];  // address taken and passed on; not read here
    SubA8* Sub_a8;
    std::uint8_t Padb0[0x1e8];
    CombatantSub* Sub_298;
    std::uint8_t Pad2a0[0x100];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(OwnerObject, Pad_78) == 0x78);
static_assert(offsetof(OwnerObject, Sub_a8) == 0xa8);
static_assert(offsetof(OwnerObject, Sub_298) == 0x298);
static_assert(offsetof(OwnerObject, Flags_3a0) == 0x3a0);

// Partial behavior: vtable, then the owner object at +0x28.
struct BehaviorPartial {
    void* Vtable_00;
    std::uint8_t Pad08[0x20];
    OwnerObject* Owner_28;
};
static_assert(offsetof(BehaviorPartial, Owner_28) == 0x28);

// ---- helpers ----------------------------------------------------------------

// Virtual-call signatures. Slot N of an object's vtable is entry N, which sits
// at byte offset 8 * N (the original's `call [rax + 8N]`).
using SelfMethod = void (*)(void*);
using SelfArgMethod = void (*)(void*, void*);
using SelfArgRetMethod = std::uint64_t (*)(void*, void*);
using SelfU64Method = std::uint64_t (*)(void*, std::uint64_t);
using SelfBoolMethod = bool (*)(void*, std::uint64_t);

// Thread guard shared by the TextureRect setters. Returns true (run the body)
// unless the current thread is the owner recorded at 0x140a155d0 while the
// byte at 0x140a62740 is set. GetCurrentThreadId comes from the import slot.
bool Thread_Guard_Allows_Body() {
    using GetCurrentThreadIdFn = std::uint32_t (*)();
    const std::uint32_t thread_id = (*reimpl::at<GetCurrentThreadIdFn>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    return !(thread_id == *engine::threading::Main_Id_Field<std::uint32_t>() &&
             *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() != 0);
}

// Writes {c * a, b * c} to out, or {0, 0} when a == 0 (a NaN a takes the
// non-zero path). Returns out.
void* Write_Scaled_Pair(float a, float b, float c, void* out) {
    auto* pair = static_cast<Float2*>(out);
    if (a == 0.0f) {
        pair->V_0 = 0.0f;
        pair->V_4 = 0.0f;
    } else {
        pair->V_4 = b * c;
        pair->V_0 = c * a;
    }
    return out;
}

// ---- 0x1402605a0: TextureRectClass slot 19 ----------------------------------
// Original name unknown. Stores the four int32 fields at +0x80..+0x8c through
// the four out pointers (rdx, r8, r9, and the fifth argument).
void TextureRectClass_Get_Int_Quad_80(void* self, std::int32_t* out0, std::int32_t* out1,
                                      std::int32_t* out2, std::int32_t* out3) {
    auto* object = static_cast<TextureRectObject*>(self);
    *out0 = object->Int_80;
    *out1 = object->Int_84;
    *out2 = object->Int_88;
    *out3 = object->Int_8c;
}
REIMPL_REPLACE(0x1402605a0, leaf_dm::TextureRectClass_Get_Int_Quad_80);

// ---- 0x14026ef50: TextureRectClass slot 20 ----------------------------------
// Original name unknown. Writes the rectangle edges: x, x + w, y, y + h.
void TextureRectClass_Get_Edge_Floats(void* self, float* out0, float* out1, float* out2,
                                      float* out3) {
    auto* object = static_cast<TextureRectObject*>(self);
    *out0 = object->X_1c;
    *out1 = object->X_1c + object->W_24;
    *out2 = object->Y_20;
    *out3 = object->Y_20 + object->H_28;
}
REIMPL_REPLACE(0x14026ef50, leaf_dm::TextureRectClass_Get_Edge_Floats);

// ---- 0x14026f300: TextureRectClass slot 3 -----------------------------------
// Original name unknown. Moves the origin by (dx, dy) when the thread guard
// allows it, then calls slot 9 on the object.
void TextureRectClass_Offset_Position(void* self, float dx, float dy) {
    if (!Thread_Guard_Allows_Body()) {
        return;
    }
    auto* object = static_cast<TextureRectObject*>(self);
    object->X_1c = object->X_1c + dx;
    object->Y_20 = object->Y_20 + dy;
    (*static_cast<SelfMethod**>(self))[9](self);
}
REIMPL_REPLACE(0x14026f300, leaf_dm::TextureRectClass_Offset_Position);

// ---- 0x14026f360: TextureRectClass slot 2 -----------------------------------
// Original name unknown. Sets the origin (+0x1c, +0x20) when the guard allows
// it, then calls slot 9 on the object.
void TextureRectClass_Set_Position(void* self, float x, float y) {
    if (!Thread_Guard_Allows_Body()) {
        return;
    }
    auto* object = static_cast<TextureRectObject*>(self);
    object->X_1c = x;
    object->Y_20 = y;
    (*static_cast<SelfMethod**>(self))[9](self);
}
REIMPL_REPLACE(0x14026f360, leaf_dm::TextureRectClass_Set_Position);

// ---- 0x14026f7d0: TextureRectClass slot 5 -----------------------------------
// Original name unknown. Copies the 16-byte block at *source into +0x08 when
// the guard allows it, then calls slot 9 on the object.
void TextureRectClass_Set_Block_08(void* self, const Float4* source) {
    if (!Thread_Guard_Allows_Body()) {
        return;
    }
    auto* object = static_cast<TextureRectObject*>(self);
    object->Block_08 = *source;
    (*static_cast<SelfMethod**>(self))[9](self);
}
REIMPL_REPLACE(0x14026f7d0, leaf_dm::TextureRectClass_Set_Block_08);

// ---- 0x14026f820: TextureRectClass slot 4 -----------------------------------
// Original name unknown. Sets the extent (+0x24, +0x28) when the guard allows
// it, then calls slot 9 on the object.
void TextureRectClass_Set_Extent(void* self, float w, float h) {
    if (!Thread_Guard_Allows_Body()) {
        return;
    }
    auto* object = static_cast<TextureRectObject*>(self);
    object->W_24 = w;
    object->H_28 = h;
    (*static_cast<SelfMethod**>(self))[9](self);
}
REIMPL_REPLACE(0x14026f820, leaf_dm::TextureRectClass_Set_Extent);

// ---- 0x14034ba50: BarComponentClass slot 36 ---------------------------------
// Original name unknown. Replaces bit 4 of +0xc0 with (flag << 4) using 8-bit
// arithmetic. When the flag is zero it stores the fifth argument at +0xb4 and
// the float at +0xac. Then it copies the entry at +0xe0[index +0x2e8] into
// +0x288 (the copy routine receives the flag in r8 as well, as the original
// leaves it set) and stores 100 in the copied entry's I_2c dword.
// rdx is not read by the original. It keeps the float and flag in their
// argument positions.
void BarComponentClass_Set_Flags_And_Copy_Current(void* self, std::uint64_t unused_rdx,
                                                  std::uint64_t flag_r8, float value,
                                                  std::int32_t extra) {
    (void)unused_rdx;
    auto* object = static_cast<BarComponentObject*>(self);
    const auto flag = static_cast<std::uint8_t>(flag_r8);
    const auto bits = static_cast<std::uint8_t>(flag << 4);
    object->Flags_c0 = static_cast<std::uint8_t>((object->Flags_c0 & 0xef) | bits);
    if (flag == 0) {
        object->I_b4 = extra;
        object->F_ac = value;
    }
    BarEntry* current = &object->Begin_e0[object->Index_2e8];
    leaf::Copy_Component_Style_OQ(&object->Elem_288, current);  // r8 unread
    object->Elem_288.I_2c = 100;
}
REIMPL_REPLACE(0x14034ba50, leaf_dm::BarComponentClass_Set_Flags_And_Copy_Current);
extern "C" void* Owned_Component_Method_14034ba50() noexcept { return reinterpret_cast<void*>(&leaf_dm::BarComponentClass_Set_Flags_And_Copy_Current); }

// ---- 0x14034bd60: BarComponentClass slot 87 ---------------------------------
// Original name unknown. Returns out = {F268 * F24c, F250 * F268}, or {0, 0}
// when F24c == 0.
void* BarComponentClass_Get_Scaled_Pair_From_Floats(void* self, void* out) {
    auto* object = static_cast<BarComponentObject*>(self);
    return Write_Scaled_Pair(object->F_24c, object->F_250, object->F_268, out);
}
REIMPL_REPLACE(0x14034bd60, leaf_dm::BarComponentClass_Get_Scaled_Pair_From_Floats);
extern "C" void* Owned_Component_Method_14034bd60() noexcept { return reinterpret_cast<void*>(&leaf_dm::BarComponentClass_Get_Scaled_Pair_From_Floats); }

// ---- 0x14034c250: BarComponentClass slot 76 ---------------------------------
// Original name unknown. Returns the current entry: the element at the index
// +0x2dc of the first list if that list is non-empty, else of the second list,
// else null.
void* BarComponentClass_Get_Current_Entry_Or_Null(void* self) {
    auto* object = static_cast<BarComponentObject*>(self);
    if (object->Begin_c8 != object->End_d0) {
        return &object->Begin_c8[object->Index_2dc];
    }
    if (object->Begin_e0 != object->End_e8) {
        return &object->Begin_e0[object->Index_2dc];
    }
    return nullptr;
}
REIMPL_REPLACE(0x14034c250, leaf_dm::BarComponentClass_Get_Current_Entry_Or_Null);
extern "C" void* Owned_Component_Method_14034c250() noexcept { return reinterpret_cast<void*>(&leaf_dm::BarComponentClass_Get_Current_Entry_Or_Null); }

// ---- 0x14034c2a0: BarComponentClass slot 85 ---------------------------------
// Original name unknown. Returns out = {C * A, B * C} for the current entry
// of the second list (A at +0x14, B at +0x18, C at +0x30), or {0, 0} when A
// is zero.
void* BarComponentClass_Get_Scaled_Pair_From_Entry(void* self, void* out) {
    auto* object = static_cast<BarComponentObject*>(self);
    const BarEntry& entry = object->Begin_e0[object->Index_2dc];
    return Write_Scaled_Pair(entry.A_14, entry.B_18, entry.C_30, out);
}
REIMPL_REPLACE(0x14034c2a0, leaf_dm::BarComponentClass_Get_Scaled_Pair_From_Entry);
extern "C" void* Owned_Component_Method_14034c2a0() noexcept { return reinterpret_cast<void*>(&leaf_dm::BarComponentClass_Get_Scaled_Pair_From_Entry); }

// ---- 0x140354e50: BarComponentClass slot 0 ----------------------------------
// Original name unknown. Releases the two entry lists by calling 0x140355340
// on the {begin, end} pair at +0xc8, then tail-returns its result for the pair
// at +0xe0. The tail call's rdx/r8/r9 hold what the first call left in them,
// which is not reproduced; 0x140355340 reads only rcx (its first 20
// instructions), so the value is not used.
std::uint64_t BarComponentClass_Release_Entry_Lists(void* self) {
    auto* object = static_cast<BarComponentObject*>(self);
    leaf::Release_Records_Clear(&object->Begin_c8);
    return reinterpret_cast<std::uint64_t>(leaf::Release_Records_Clear(&object->Begin_e0));
}
REIMPL_REPLACE(0x140354e50, leaf_dm::BarComponentClass_Release_Entry_Lists);
extern "C" void* Owned_Component_Method_140354e50() noexcept { return reinterpret_cast<void*>(&leaf_dm::BarComponentClass_Release_Entry_Lists); }

// ---- 0x1404d9710: SpaceModeClass slot 24 -----------------------------------
// Original name unknown. Calls 0x140364ea0(self, arg), then slot 8 of the
// object at +0x328 with arg, then tail-returns slot 8 of the object at +0x320
// with arg.
std::uint64_t SpaceModeClass_Set_Target_And_Forward(void* self, void* arg) {
    statics::Assign_Member_Reference<0x90>(static_cast<std::uint8_t*>(self), arg);  // 0x140364ea0
    auto* object = static_cast<SpaceModeObject*>(self);
    (*static_cast<SelfArgRetMethod**>(object->Sub_328))[8](object->Sub_328, arg);
    return (*static_cast<SelfArgRetMethod**>(object->Sub_320))[8](object->Sub_320, arg);
}
REIMPL_REPLACE(0x1404d9710, leaf_dm::SpaceModeClass_Set_Target_And_Forward);

// ---- 0x1404d9850: SpaceModeClass slot 74 -----------------------------------
// Original name unknown. The low byte of rdx is the flag. When +0x1a0 is set:
// target = 0x1407dac70(+0x1a0); r = slot 15 of +0x320 (rdx passed through);
// slot 22 of r with target. Then it tail-returns 0x140365540(self, flag).
std::uint64_t SpaceModeClass_Forward_Flag_With_Target(void* self, std::uint64_t rdx) {
    auto* object = static_cast<SpaceModeObject*>(self);
    if (object->Ptr_1a0 != nullptr) {
        void* target = static_cast<void*>(leaf::Get_Fog_Record_ACH(object->Ptr_1a0));
        void* sub = object->Sub_320;
        const std::uint64_t result = (*static_cast<SelfU64Method**>(sub))[15](sub, rdx);
        void* next = reinterpret_cast<void*>(result);
        (*static_cast<SelfArgMethod**>(next))[22](next, target);
    }
    const auto flag = static_cast<std::uint32_t>(static_cast<std::uint8_t>(rdx));
    return static_cast<std::uint64_t>(leaf::Clear_Grid_Owner_QZ(self, static_cast<std::uint8_t>(flag)));
}
REIMPL_REPLACE(0x1404d9850, leaf_dm::SpaceModeClass_Forward_Flag_With_Target);

// ---- 0x140639a00: BikeLocomotorBehaviorClass slot 9 -------------------------
// Attach_To_Object override. Calls the base BehaviorClass::Attach_To_Object
// (0x1404c2f90), then slot 95 of this with the owner's +0x78 address (owner
// read before that call), then sets I_48 = 0x25 on the owner's +0xa8 object
// if it is set (owner read again after the call).
void BikeLocomotorBehaviorClass_Attach_To_Object(void* self, void* object) {
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    auto* behavior = static_cast<BehaviorPartial*>(self);
    OwnerObject* before = behavior->Owner_28;
    (*static_cast<SelfArgMethod**>(self))[95](self, &before->Pad_78);
    OwnerObject* owner = behavior->Owner_28;
    if (owner->Sub_a8 != nullptr) {
        owner->Sub_a8->I_48 = 0x25;
    }
}
REIMPL_REPLACE(0x140639a00, leaf_dm::BikeLocomotorBehaviorClass_Attach_To_Object);

// ---- 0x140639a50: BikeLocomotorBehaviorClass slot 40 -----------------------
// Original name unknown. Calls 0x14042c920(self, edx), then slot 46 of self
// with edx. If that returns true it sets I_48 = 0x25 and clears the qword at
// +0xec of the owner's +0xa8 object.
void BikeLocomotorBehaviorClass_Set_Edx_Then_Reset_Entry(void* self, std::uint32_t edx) {
    leaf::Clear_Locomotor_And_Animate_YN(self, edx);
    if (!(*static_cast<SelfBoolMethod**>(self))[46](self, edx)) {
        return;
    }
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    SubA8* sub = owner->Sub_a8;
    sub->I_48 = 0x25;
    sub->Lo_ec = 0;
    sub->Hi_f0 = 0;
}
REIMPL_REPLACE(0x140639a50, leaf_dm::BikeLocomotorBehaviorClass_Set_Edx_Then_Reset_Entry);

// ---- 0x140639b70: BikeLocomotorBehaviorClass slot 44 -----------------------
// Original name unknown. Calls slot 46 of self with rdx (passed through). If
// that returns true and the owner's +0xa8 object is set, clears its I_48.
void BikeLocomotorBehaviorClass_Clear_Entry_If_Active(void* self, std::uint64_t rdx) {
    if (!(*static_cast<SelfBoolMethod**>(self))[46](self, rdx)) {
        return;
    }
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    if (owner->Sub_a8 == nullptr) {
        return;
    }
    owner->Sub_a8->I_48 = 0;
}
REIMPL_REPLACE(0x140639b70, leaf_dm::BikeLocomotorBehaviorClass_Clear_Entry_If_Active);

// ---- 0x14063b900: FlyingLocomotorBehaviorClass slot 16 ----------------------
// Original name unknown. Reads the key at +0x278 of object->+0xa8. If it
// equals key, tail-calls slot 80 of self with (object, key, r9). Otherwise
// returns the +0xa8 pointer itself. r9 is untouched by the original and is
// passed through to the tail call.
std::uint64_t FlyingLocomotorBehaviorClass_Forward_If_Key_Matches(void* self, void* object,
                                                                  std::uint64_t key,
                                                                  std::uint64_t r9) {
    SubA8* sub = static_cast<OwnerObject*>(object)->Sub_a8;
    if (sub->Key_278 != key) {
        return reinterpret_cast<std::uint64_t>(sub);
    }
    using Method = std::uint64_t (*)(void*, void*, std::uint64_t, std::uint64_t);
    return (*static_cast<Method**>(self))[80](self, object, key, r9);
}
REIMPL_REPLACE(0x14063b900, leaf_dm::FlyingLocomotorBehaviorClass_Forward_If_Key_Matches);

// ---- 0x140638710: CombatantBehaviorClass slot 33 ----------------------------
// Original name unknown. Returns 1 when the owner and its +0x298 object are
// set and the dword at +0x654 is nonzero, else 0.
std::uint32_t CombatantBehaviorClass_Owner_Int_654_Nonzero(void* self) {
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    if (owner == nullptr) {
        return 0;
    }
    return owner->Sub_298->Int_654 != 0 ? 1u : 0u;
}
REIMPL_REPLACE(0x140638710, leaf_dm::CombatantBehaviorClass_Owner_Int_654_Nonzero);

// ---- 0x140638770: CombatantBehaviorClass slot 38 ----------------------------
// Original name unknown. Returns the float at +0xdec of the owner's +0x298
// object, or 0.0 when there is no owner.
float CombatantBehaviorClass_Owner_Float_Dec(void* self) {
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    if (owner == nullptr) {
        return 0.0f;
    }
    return owner->Sub_298->Float_dec;
}
REIMPL_REPLACE(0x140638770, leaf_dm::CombatantBehaviorClass_Owner_Float_Dec);

// ---- 0x140638b00: CombatantBehaviorClass slot 26 ----------------------------
// Original name unknown. Returns the inverse of bit 1 of the owner's byte at
// +0x3a0 (no null check, as in the original).
bool CombatantBehaviorClass_Owner_Bit1_Clear(void* self) {
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    return ((owner->Flags_3a0 >> 1) & 1u) == 0;
}
REIMPL_REPLACE(0x140638b00, leaf_dm::CombatantBehaviorClass_Owner_Bit1_Clear);

// ---- 0x140638b20: CombatantBehaviorClass slot 32 ----------------------------
// Original name unknown. Returns true when the owner and its +0x298 object are
// set and the byte at +0xb8 of that object is nonzero.
bool CombatantBehaviorClass_Owner_Flag_B8(void* self) {
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    if (owner == nullptr) {
        return false;
    }
    return owner->Sub_298->Flag_b8 != 0;
}
REIMPL_REPLACE(0x140638b20, leaf_dm::CombatantBehaviorClass_Owner_Flag_B8);

// ---- 0x140638f20: CombatantBehaviorClass slot 41 ----------------------------
// Original name unknown. Returns true when the object gate of the owner
// (0x1403a9760, leaf::Get_Object_Gate) has a zero low byte. The owner is not
// null-checked, as in the original.
bool CombatantBehaviorClass_Owner_Gate_Clear(void* self) {
    OwnerObject* owner = static_cast<BehaviorPartial*>(self)->Owner_28;
    return (leaf::Get_Object_Gate(owner) & 0xffu) == 0;
}
REIMPL_REPLACE(0x140638f20, leaf_dm::CombatantBehaviorClass_Owner_Gate_Clear);

}  // namespace leaf_dm
