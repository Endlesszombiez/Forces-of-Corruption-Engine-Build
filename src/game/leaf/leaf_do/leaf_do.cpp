#include "game/ui/radio.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/scene.hpp"
#include "game/render/terrain_renderer.hpp"
#include "game/render/terrain_rendering.hpp"
#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"

// Virtual-method recoveries for leaf group leaf_do. Each function is a plain
// free function taking the vtable's `this` first. Struct layouts declare only
// the fields these functions touch; names for fields of unknown meaning are
// unk-style placeholders and their original names are unknown.

namespace leaf_do {

// ---------------------------------------------------------------------------
// alD3dTerrainRender (vtable 0x14081b610)
// ---------------------------------------------------------------------------

// Object at this+0x08; its int32 at +0x204 is a mode value (1 or 3 are used).
struct TerrainOwnerDo {
    std::uint8_t pad_000[0x204];
    std::int32_t mode_204;
};
static_assert(offsetof(TerrainOwnerDo, mode_204) == 0x204);

// Target objects found at this+0x60 and this+0xa8. Both fields are read here
// at +0x168 and +0x16c; the original type of these objects is unknown.
struct TerrainTargetDo {
    std::uint8_t pad_000[0x168];
    std::int32_t value_168;
    std::int32_t value_16c;
};
static_assert(offsetof(TerrainTargetDo, value_168) == 0x168);
static_assert(offsetof(TerrainTargetDo, value_16c) == 0x16c);

struct TerrainChainDo {
    std::uint8_t pad_000[0x18];
    void* inner_18;
};
static_assert(offsetof(TerrainChainDo, inner_18) == 0x18);

struct TerrainRenderDo {
    void* vtable;
    TerrainOwnerDo* owner_08;
    std::uint8_t pad_010[0x20 - 0x10];
    TerrainChainDo* chain_20;
    std::uint8_t pad_028[0x60 - 0x28];
    TerrainTargetDo* target_60;
    std::uint8_t pad_068[0xa8 - 0x68];
    TerrainTargetDo* target_a8;
};
static_assert(offsetof(TerrainRenderDo, owner_08) == 0x08);
static_assert(offsetof(TerrainRenderDo, chain_20) == 0x20);
static_assert(offsetof(TerrainRenderDo, target_60) == 0x60);
static_assert(offsetof(TerrainRenderDo, target_a8) == 0xa8);

// Slot 10 (0x14018fd90). Original name unknown. Mode 1 checks the target at
// +0x60, mode 3 the target at +0xa8; any other mode returns false.
bool alD3dTerrainRender_Is_Target_Set(void* self) {
    return engine::graphics::Terrain_Uses_Reflection(self);
}
REIMPL_REPLACE(0x14018fd90, alD3dTerrainRender_Is_Target_Set);

// Slot 11 (0x14018fde0). Original name unknown. Mode 1 only; signed > 0 test.
bool alD3dTerrainRender_Is_Mode1_Target_Positive(void* self) {
    return engine::graphics::Terrain_Uses_Refraction(self);
}
REIMPL_REPLACE(0x14018fde0, alD3dTerrainRender_Is_Mode1_Target_Positive);

// Slot 12 (0x14018fe10). Original name unknown. Mode 1 calls 0x14013f200 with
// no arguments and returns whether its result equals 2. 0x14013f200 is a jump
// to the global-dword getter 0x140178a60, so the template is called directly.
// The original loads the mode into rcx before the test, but the callee takes
// no parameters, so nothing is forwarded.
bool alD3dTerrainRender_Mode1_Probe_Equals_Two(void* self) {
    return engine::graphics::Terrain_High_Quality_Water_From_Shared_Settings(self);
}
REIMPL_REPLACE(0x14018fe10, alD3dTerrainRender_Mode1_Probe_Equals_Two);

// Slot 13 (0x14018fe40). Thunk: this->chain_20->inner_18 is passed to
// 0x1401b7690, whose 64-bit result is returned unchanged.
std::uint64_t alD3dTerrainRender_Forward_Chain_Inner(void* self) {
    return engine::graphics::Bake_Terrain_Renderer_Fourth_Patch(self);
}
REIMPL_REPLACE(0x14018fe40, alD3dTerrainRender_Forward_Chain_Inner);

// ---------------------------------------------------------------------------
// alScene (vtable 0x14081bbf0)
// ---------------------------------------------------------------------------

// Fixed-size entries (72 bytes each) start at +0xc8; the index is signed.
struct AlSceneEntryDo {
    std::uint8_t pad_00[72];
};
static_assert(sizeof(AlSceneEntryDo) == 72);

struct AlSceneDo {
    std::uint8_t pad_000[0x38];
    float reset_38;
    std::uint32_t reset_3c;
    std::uint64_t reset_40;
    std::uint32_t reset_48;
    float reset_4c;
    std::uint32_t reset_50;
    std::uint32_t reset_54;
    std::uint32_t reset_58;
    std::uint32_t reset_5c;
    float reset_60;
    std::uint32_t reset_64;
    std::uint8_t pad_068[0xc8 - 0x68];
    // Array base; element i lives at &entries_c8[i] (stride 72, i may be
    // negative as the index is a signed int32 in the original).
    AlSceneEntryDo entries_c8[1];
};
static_assert(offsetof(AlSceneDo, reset_38) == 0x38);
static_assert(offsetof(AlSceneDo, reset_60) == 0x60);
static_assert(offsetof(AlSceneDo, entries_c8) == 0xc8);

// Slot 11 (0x14019a5d0). Original name unknown. Resets the scalar block to
// its defaults: 1.0f in the three float slots, zero everywhere else.
void alScene_Reset_Default_Values(void* self) {
 static_cast<engine::graphics::Scene*>(self)->engine::graphics::Scene::Set_Transform(nullptr);
}

// Slot 27 (0x140199c50). Original name unknown. The payload is node+0x10
// (null when node is null) and is passed with a flag of 1 to the intrusive
// membership attach (0x14020a9b0, leaf_bp) on entry[index]. The original
// returns the callee's result as ulonglong; the recovered callee returns bool.
bool alScene_Entry_Attach_Node(void* self, void* node, std::int32_t index) {
 return static_cast<engine::graphics::Scene*>(self)->engine::graphics::Scene::Attach_Indexed(static_cast<engine::graphics::Renderable*>(node),index);
}

// Slot 28 (0x140199c80). Original name unknown. Same payload rule as slot 27,
// tail-calls the intrusive membership detach (0x14020abe0, leaf_bp) with no
// flag and returns its pointer result.
void* alScene_Entry_Detach_Node(void* self, void* node, std::int32_t index) {
 return static_cast<engine::graphics::Scene*>(self)->engine::graphics::Scene::Detach_Indexed(static_cast<engine::graphics::Renderable*>(node),index);
}

// ---------------------------------------------------------------------------
// AIFreeStoreClass (vtable 0x140878f80): std::vector<void*> at +0x88
// ---------------------------------------------------------------------------

struct AIFreeStoreDo {
    void* vtable;
    std::uint8_t pad_008[0x88 - 0x08];
    void** slots_begin_88;
    void** slots_end_90;
};
static_assert(offsetof(AIFreeStoreDo, slots_begin_88) == 0x88);
static_assert(offsetof(AIFreeStoreDo, slots_end_90) == 0x90);

// Slot 28 (0x1404d3040). Original name unknown. Claims a free slot: when the
// slot is empty it stores value and returns true; otherwise it returns whether
// the slot already holds value.
bool AIFreeStoreClass_Claim_Slot(void* self, std::int32_t index, void* value) {
    auto* store = static_cast<AIFreeStoreDo*>(self);
    void*& slot = store->slots_begin_88[static_cast<std::ptrdiff_t>(index)];
    if (slot == nullptr) {
        slot = value;
        return true;
    }
    return slot == value;
}
REIMPL_REPLACE(0x1404d3040, AIFreeStoreClass_Claim_Slot);

// Slot 30 (0x1404d3510). Original name unknown. Clears every slot that holds
// value. The element count is recomputed from begin/end each iteration and
// truncated to 32 bits for the loop bound, as in the original.
void AIFreeStoreClass_Clear_Slots_Holding(void* self, void* value) {
    auto* store = static_cast<AIFreeStoreDo*>(self);
    for (std::int32_t i = 0;
         i < static_cast<std::int32_t>(store->slots_end_90 - store->slots_begin_88);
         ++i) {
        if (store->slots_begin_88[i] == value) {
            store->slots_begin_88[i] = nullptr;
        }
    }
}
REIMPL_REPLACE(0x1404d3510, AIFreeStoreClass_Clear_Slots_Holding);

// Slot 29 (0x1404d3cf0). Original name unknown. True when the slot is non-null.
bool AIFreeStoreClass_Is_Slot_Filled(void* self, std::int32_t index) {
    auto* store = static_cast<AIFreeStoreDo*>(self);
    return store->slots_begin_88[static_cast<std::ptrdiff_t>(index)] != nullptr;
}
REIMPL_REPLACE(0x1404d3cf0, AIFreeStoreClass_Is_Slot_Filled);

// Slot 31 (0x1404d6520). Original name unknown. True when the slot equals value.
bool AIFreeStoreClass_Is_Slot_Value(void* self, std::int32_t index, void* value) {
    auto* store = static_cast<AIFreeStoreDo*>(self);
    return store->slots_begin_88[static_cast<std::ptrdiff_t>(index)] == value;
}
REIMPL_REPLACE(0x1404d6520, AIFreeStoreClass_Is_Slot_Value);

// ---------------------------------------------------------------------------
// FleetLocomotorBehaviorClass (vtable 0x140899c58)
// ---------------------------------------------------------------------------

// Three 32-bit values, as copied by the functions below.
struct Triple32Do {
    std::uint32_t c0;
    std::uint32_t c4;
    std::uint32_t c8;
};
static_assert(sizeof(Triple32Do) == 12);

// Destination written through the pointer at FleetLocomotorDo+0xa8.
struct TripleDestDo {
    std::uint8_t pad_00[8];
    std::uint32_t d08;
    std::uint32_t d0c;
    std::uint32_t d10;
};
static_assert(offsetof(TripleDestDo, d08) == 0x08);
static_assert(offsetof(TripleDestDo, d10) == 0x10);

struct FleetLocomotorDo {
    std::uint8_t pad_000[0x78];
    std::uint32_t target_78;
    std::uint32_t target_7c;
    std::uint32_t target_80;
    std::uint8_t pad_084[0xa8 - 0x84];
    TripleDestDo* dest_a8;
};
static_assert(offsetof(FleetLocomotorDo, target_78) == 0x78);
static_assert(offsetof(FleetLocomotorDo, dest_a8) == 0xa8);

// Slot 61 (0x14042c630). Original name unknown. Zeroes the 12-byte output and
// returns it (the original returns rdx unchanged). this is unused.
Triple32Do* FleetLocomotorBehaviorClass_Zero_Triple(void*, Triple32Do* out) {
    out->c0 = 0;
    out->c4 = 0;
    out->c8 = 0;
    return out;
}
REIMPL_REPLACE(0x14042c630, FleetLocomotorBehaviorClass_Zero_Triple);

// Slot 9 (0x140569f60), the Attach_To_Object override. Calls the base
// BehaviorClass::Attach_To_Object (0x1404c2f90, non-virtual), then, when
// object->dest is set, copies object's three dwords at +0x78/+0x7c/+0x80 into
// dest at +8/+0xc/+0x10.
void FleetLocomotorBehaviorClass_Attach_To_Object(void* self, void* object) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(
        static_cast<GameObjectClass*>(object));
    auto* source = static_cast<FleetLocomotorDo*>(object);
    if (source->dest_a8 != nullptr) {
        source->dest_a8->d08 = source->target_78;
        source->dest_a8->d0c = source->target_7c;
        source->dest_a8->d10 = source->target_80;
    }
}
REIMPL_REPLACE(0x140569f60, FleetLocomotorBehaviorClass_Attach_To_Object);

// Slot 26 (0x14056a1b0). Original name unknown. The object is the third
// argument (r8); rcx (this) is unused. Copies the source triple into the
// object's dest and returns true, or false when the dest pointer is null.
bool FleetLocomotorBehaviorClass_Copy_Source_To_Dest(void*, const Triple32Do* source, void* object) {
    auto* target = static_cast<FleetLocomotorDo*>(object);
    if (target->dest_a8 == nullptr) {
        return false;
    }
    target->dest_a8->d08 = source->c0;
    target->dest_a8->d0c = source->c4;
    target->dest_a8->d10 = source->c8;
    return true;
}
REIMPL_REPLACE(0x14056a1b0, FleetLocomotorBehaviorClass_Copy_Source_To_Dest);

// ---------------------------------------------------------------------------
// GUIGadgetRadiobuttonClass (vtable 0x1408509f8)
// ---------------------------------------------------------------------------

// sub_a8 and sub_138 are embedded sub-objects (their addresses are passed on,
// the objects are not loaded through pointers). The three dword blocks at
// +0x200, +0x210 and +0x220 are the argument sets used by the functions below.
struct GUIGadgetRadiobuttonDo {
    std::uint8_t pad_000[0x78];
    std::uint8_t flag_78;
    std::uint8_t pad_079[0x98 - 0x79];
    std::uint8_t mode_98;
    std::uint8_t pad_099[0xa8 - 0x99];
    std::uint8_t sub_a8[0x138 - 0xa8];
    std::uint8_t sub_138[0x200 - 0x138];
    std::uint32_t a_200;
    std::uint32_t a_204;
    std::uint32_t a_208;
    std::uint32_t a_20c;
    std::uint32_t b_210;
    std::uint32_t b_214;
    std::uint32_t b_218;
    std::uint32_t b_21c;
    std::uint32_t c_220;
    std::uint32_t c_224;
    std::uint32_t c_228;
    std::uint32_t c_22c;
};
static_assert(offsetof(GUIGadgetRadiobuttonDo, flag_78) == 0x78);
static_assert(offsetof(GUIGadgetRadiobuttonDo, mode_98) == 0x98);
static_assert(offsetof(GUIGadgetRadiobuttonDo, sub_a8) == 0xa8);
static_assert(offsetof(GUIGadgetRadiobuttonDo, sub_138) == 0x138);
static_assert(offsetof(GUIGadgetRadiobuttonDo, a_200) == 0x200);
static_assert(offsetof(GUIGadgetRadiobuttonDo, b_210) == 0x210);
static_assert(offsetof(GUIGadgetRadiobuttonDo, c_220) == 0x220);

// Slot 12 (0x1401f1930). Original name unknown. Sets the pixel rect of the
// sub-object at +0xa8 from the c-set via 0x1402606b0 (leaf_bq
// Set_Texture_Pixel_Rect_BQ; the fifth argument goes on the stack) and clears
// the flag at +0x78.
void GUIGadgetRadiobuttonClass_Set_Pixel_Rect_Clear_Flag(void* self) {engine::ui::Deactivate_Radio(self);}
REIMPL_REPLACE(0x1401f1930, GUIGadgetRadiobuttonClass_Set_Pixel_Rect_Clear_Flag);

// Slot 11 (0x1401f1970). Original name unknown. Mode byte at +0x98 equal to 1
// selects the a-set (+0x200..); any other value selects the b-set (+0x210..).
// Sets the pixel rect of the sub-object at +0xa8 with the chosen set (leaf_bq
// Set_Texture_Pixel_Rect_BQ), then sets the flag at +0x78.
void GUIGadgetRadiobuttonClass_Set_Pixel_Rect_Set_Flag(void* self) {engine::ui::Activate_Radio(self);}
REIMPL_REPLACE(0x1401f1970, GUIGadgetRadiobuttonClass_Set_Pixel_Rect_Set_Flag);

// Slot 24 (0x1401f1f30). Original name unknown. Removes the sub-objects at
// +0x138 and +0xa8 from the render lists of the global object at 0x140a619f0
// (leaf_ce Remove_From_Six_Render_Lists_CE; the global is read before each
// call, as in the original), then tail-calls 0x1401e3ed0 on this (void).
void GUIGadgetRadiobuttonClass_Remove_Sub_Objects_From_Render_Lists(void* self) {engine::ui::Reset_Radio(self);}
REIMPL_REPLACE(0x1401f1f30, GUIGadgetRadiobuttonClass_Remove_Sub_Objects_From_Render_Lists);

}  // namespace leaf_do
