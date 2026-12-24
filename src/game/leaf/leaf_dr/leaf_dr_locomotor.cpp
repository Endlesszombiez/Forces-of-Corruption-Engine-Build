#include "game/render/teletype_text.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/scene_object_lists.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/leaf/leaf_dr/leaf_dr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pm/leaf_api_pm.hpp"

// Virtual group leaf_dr: WalkLocomotorBehaviorClass, TeletypeTextClass, alHModel
// and alSimpleSceneIterator methods. Original names are unknown; the names
// describe what each function does.

namespace leaf_dd {
// Defined in leaf_dd.cpp (vtable slot 52 of LocomotorCommonClass). Its header does
// not declare it, so it is declared here.
bool LocomotorCommonClass_Last_Unflagged_Or_Kind_Bit(void* self);
}  // namespace leaf_dd

namespace leaf_dr {
namespace {

// The global at 0x140a16ce8 is the vector that the Add calls below use.
void* Pending_Vector() {
    return &engine::graphics::Queued_Draw_Primitives();
}

// Offset of the secondary base of alHModel (vtable 0x140818e38).
constexpr std::uintptr_t kSecondaryBaseOffset = 0x20;

}  // namespace

// 0x14061e0a0: WalkLocomotorBehaviorClass slot 61 (17 instructions). Writes three
// dwords from the owner (+0x84, +0x88, +0x8c) to out and returns out. When the
// model's flag at +0xd2 is set and the aux record at +0xa8 exists, out[2] is the
// aux dword at +0x270 instead.
std::uint32_t* WalkLocomotorBehaviorClass_Get_Triple(void* self, std::uint32_t* out) {
    LocomotorOwner* owner = static_cast<WalkLocomotorBehaviorClass*>(self)->Owner_28;
    out[0] = owner->Value_84;
    out[1] = owner->Value_88;
    out[2] = owner->Value_8c;
    if (owner->Model_298->Flag_d2 != 0 && owner->Aux_a8 != nullptr) {
        out[2] = owner->Aux_a8->Value_270;
    }
    return out;
}
REIMPL_REPLACE(0x14061e0a0, leaf_dr::WalkLocomotorBehaviorClass_Get_Triple);

// 0x14061e380: WalkLocomotorBehaviorClass slot 52 (22 instructions). Returns bool.
// True when there is no aux record. With kind 0x19 and flag +0x2b3 clear, the
// result tail-calls the LocomotorCommon bool unless the model value at +0x23b0 is
// <= 0. Any other kind except 0x18 also tail-calls. Kind 0x18 returns false. The
// comparison is `comiss`, so NaN takes the tail call (it is not `0 < f`).
bool WalkLocomotorBehaviorClass_Check_Aux_Kind(void* self) {
    LocomotorOwner* owner = static_cast<WalkLocomotorBehaviorClass*>(self)->Owner_28;
    LocomotorAux* aux = owner->Aux_a8;
    if (aux == nullptr) {
        return true;
    }
    if (aux->Kind_48 == 0x19) {
        if (aux->Flag_2b3 == 0 && !(0.0f >= owner->Model_298->Value_23b0)) {
            return leaf_dd::LocomotorCommonClass_Last_Unflagged_Or_Kind_Bit(self);
        }
    } else if (aux->Kind_48 != 0x18) {
        return leaf_dd::LocomotorCommonClass_Last_Unflagged_Or_Kind_Bit(self);
    }
    return false;
}
REIMPL_REPLACE(0x14061e380, leaf_dr::WalkLocomotorBehaviorClass_Check_Aux_Kind);

// 0x14061e660: WalkLocomotorBehaviorClass slot 39 (13 instructions). Calls the
// LocomotorCommon clear helper (rdx passed through, which is `force`), then tail
// jumps to slot 46 of this with the same `force`. Slot 46 returns bool, so this
// returns bool too.
bool WalkLocomotorBehaviorClass_Clear_And_Query(void* self, std::int32_t force) {
    leaf_dd::LocomotorCommonClass_Clear_Queued_If_Marker_Matches(self, force);
    return Call_Virtual_Slot<bool>(self, 0x170, force);
}
REIMPL_REPLACE(0x14061e660, leaf_dr::WalkLocomotorBehaviorClass_Clear_And_Query);

// 0x1402787e0: TeletypeTextClass slot 11 (14 instructions). Calls 0x14025bb00 on
// this. If the flag at +0x160 is set, it adds this+0x120 (by address) to the
// global vector. The result of that add is not returned: the non-taken path
// leaves nothing meaningful in rax.
void TeletypeTextClass_Queue_Self(void* self) {engine::graphics::Queue_Teletype_Text(self);}
REIMPL_REPLACE(0x1402787e0, leaf_dr::TeletypeTextClass_Queue_Self);

// 0x140278e10: TeletypeTextClass slot 24 (12 instructions). Copies a 16-byte value
// from source. If the flag at +0xd0 is set, the value goes to +0xdc and the dword
// at source+0xc goes to +0xac. Otherwise the value goes to +0xa0 and the dword
// goes to +0xe8.
void TeletypeTextClass_Set_Block(void* self, const Dword4* source) {engine::graphics::Set_Teletype_Text_Top(self,source);}
REIMPL_REPLACE(0x140278e10, leaf_dr::TeletypeTextClass_Set_Block);

// 0x14012c6a0: alHModel slot 11 (8 instructions). Calls 0x14013f7c0 with this and
// rdx unchanged (that callee reads rdx as a pointer), then sets bit 0x20 of the
// flags at +0x30.
void alHModel_Set_Flag_20_From_Source(void* self, const void* source) {
    leaf::alBlob_Set_Transform_PM(self, static_cast<const float*>(source));
    static_cast<alHModel*>(self)->Flags_30 |= 0x20;
}


// 0x14012ef30: alHModel secondary vtable slot 1 (10 instructions). `this` is the
// secondary base, 0x20 bytes into the object. Calls 0x14013fc40 on the primary
// object with edx = 0, then returns the address of the secondary field at +0x78.
void* alHModel_Reset_Secondary_Get_Field_78(void* self) {
    void* primary = static_cast<std::uint8_t*>(self) - kSecondaryBaseOffset;
    leaf::Update_Renderable_Bounds_OW(primary, nullptr);
    return &static_cast<alHModelSecondary*>(self)->Field_78;
}


// 0x1401b4910: alSimpleSceneIterator slot 5 (7 instructions). Returns the item
// whose header is 0x10 bytes before the payload of the current node, or null when
// the payload is null.
void* alSimpleSceneIterator_Get_Current(void* self) {return static_cast<engine::graphics::Scene_Object_Iterator*>(self)->Current();}

// 0x1401b4930: alSimpleSceneIterator slot 4 (5 instructions). True when the cursor
// is at the head sentinel (head + 8). A bool result (sete al).
bool alSimpleSceneIterator_Is_At_Sentinel(void* self) {return static_cast<engine::graphics::Scene_Object_Iterator*>(self)->Done();}

}  // namespace leaf_dr
