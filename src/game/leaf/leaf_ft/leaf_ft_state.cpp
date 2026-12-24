#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/texture_loading.hpp"
// Leaf group ft: global level setter, blob texture loaders, and a pointer-field
// resolver. Original names are unknown for all of them; the names describe what
// each routine does.

#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_e.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"

namespace leaf_e {
// Defined in leaf_e.cpp at 0x14013fe60 (external linkage, not declared in its
// leaf_api header). Returns the first chain object whose list holds the global
// node 0x140a12ba0, or null.
VirtualObject* Find_Chain_Owner_Of_Global_Node(FlaggedChainOwner* self);
}  // namespace leaf_e

namespace leaf_ft {
namespace {

// ---- 0x14013ef20 -----------------------------------------------------------
// Original name unknown. Returns true when 0x1401766e0 returns zero. The callee
// takes no arguments (its disassembly reads none of rcx/rdx/r8/r9 on entry), so
// the original's entry registers are not forwarded.
bool Call_1401766e0_Returns_Zero() {
    return leaf::Toggle_Display_Mode_ZP() == 0;
}

// ---- 0x14014e810 -----------------------------------------------------------
// Original name unknown. Loads the shadow blob texture "w_shadow_blob.tga"
// through 0x1401427f0 (bool arguments 1 and 0, int stack argument 0, object from
// the global at 0x140a62700), stores it into `self` with 0x14014e540 kind 3, then
// does the same for "w_light_blob.tga" with kind 1 and returns the callee's int
// (the original tail-jumps to 0x14014e540). The fourth argument of 0x14014e540 is
// 0 (r9 is zeroed before each call).
std::int32_t Set_Shadow_And_Light_Blobs(void* self) { return engine::graphics::Initialize_Shadow_Resources(self); }

// ---- 0x14014e730 -----------------------------------------------------------
// Original name unknown. Calls 0x14014ed50 with `self`, then 0x140136eb0 with no
// arguments (the original does not set rcx again), then tail-jumps to
// Set_Shadow_And_Light_Blobs(self) and returns its result.
std::int32_t Reset_Then_Set_Shadow_And_Light_Blobs(void* self) {
    leaf::Clear_Pair_References_RI(self);
    leaf::Clear_Terrain_Shadows_UP();
    return Set_Shadow_And_Light_Blobs(self);
}

// ---- 0x14014b5b0 -----------------------------------------------------------
// Original name unknown. The object keeps a pointer at +0x120. When that pointer
// is set, the routine calls 0x14014b660(self), resolves an object with
// 0x14013fe60(self) and 0x140199c20(resolved), and tail-calls 0x140136b00 with the
// resolved object and the pointer at +0x120. Each null result returns early.
struct Owner_Pointer_120 {
    std::uint8_t pad_00[0x120];
    void* pointer_120;
};
static_assert(offsetof(Owner_Pointer_120, pointer_120) == 0x120);

void Resolve_And_Apply_Pointer_120(void* self) {
    auto* owner = static_cast<Owner_Pointer_120*>(self);
    if (owner->pointer_120 == nullptr) {
        return;
    }
    leaf::Update_Light_Terrain_Shadow_TZ(self);
    leaf_e::VirtualObject* resolved =
        leaf_e::Find_Chain_Owner_Of_Global_Node(reinterpret_cast<leaf_e::FlaggedChainOwner*>(self));
    if (resolved == nullptr) {
        return;
    }
    // 0x140199c20 is tiny::Get_Qword_Field<0x208> (recovered in statics).
    void* next = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x208>(resolved));
    if (next == nullptr) {
        return;
    }
    // 0x140136b00 is leaf::Append_Child_And_Set_Owner_BS (leaf_bs).
    leaf::Append_Child_And_Set_Owner_BS(next, owner->pointer_120);
}

}  // namespace
}  // namespace leaf_ft

REIMPL_REPLACE(0x14013ef20, leaf_ft::Call_1401766e0_Returns_Zero);
REIMPL_REPLACE(0x14014e810, leaf_ft::Set_Shadow_And_Light_Blobs);
REIMPL_REPLACE(0x14014e730, leaf_ft::Reset_Then_Set_Shadow_And_Light_Blobs);
REIMPL_REPLACE(0x14014b5b0, leaf_ft::Resolve_And_Apply_Pointer_120);
