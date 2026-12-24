#include "game/ai/perception_manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/render/primitive_buffers.hpp"
// Indirect leaf wrappers; original method names are unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*static_cast<Fn**>(object))[index];
}
// 0x140133470 stores the alD3dTerrainRender created by 0x14018e060.
struct TerrainOwner { std::uint8_t Pad[0xd8]; void* Renderer; };
static_assert(offsetof(TerrainOwner, Renderer) == 0xd8);
// 0x140180310 allocates entries with 0x140185390, which obtains the buffer
// through IDirect3DDevice9::CreateVertexBuffer (0x140177f50).
struct VertexBufferEntry { IDirect3DVertexBuffer9* Buffer; };
static_assert(offsetof(VertexBufferEntry, Buffer) == 0);
struct VertexBufferPool {
    std::uint8_t Pad00[8]; VertexBufferEntry** Entries;
    std::uint8_t Pad10[0x10]; std::int32_t Current;
};
static_assert(offsetof(VertexBufferPool, Entries) == 8);
static_assert(offsetof(VertexBufferPool, Current) == 0x20);
// alD3dEffectInstance: 0x14018b4d0 stores the alD3dEffect returned by
// 0x14018a220/0x14018ada0 (constructor 0x1401ae0f0).
struct EffectInstance { std::uint8_t Pad[0x30]; void* Effect; };
static_assert(offsetof(EffectInstance, Effect) == 0x30);
struct Primitive { void* Vtable; };
static_assert(offsetof(Primitive, Vtable) == 0);
// GUIGadgetEditboxClass: 0x1401e4040 constructs DrawPrimitiveClass at +0x240.
struct Editbox {
    std::uint8_t Pad00[0xc4]; std::uint32_t Color[4];
    std::uint8_t PadD4[0x44]; std::uint8_t Dirty;
    std::uint8_t Pad119[3]; std::uint32_t DirtyMask;
    std::uint8_t Pad120[0x120]; Primitive Caret;
};
static_assert(offsetof(Editbox, Color) == 0xc4);
static_assert(offsetof(Editbox, Dirty) == 0x118);
static_assert(offsetof(Editbox, DirtyMask) == 0x11c);
static_assert(offsetof(Editbox, Caret) == 0x240);
// DrawTextClass: 0x14025b580 constructs its TextureRectClass via 0x1401caf90.
struct DrawTextLayout {
    std::uint8_t Pad00[0x2c]; float Opacity;
    std::uint8_t Pad30[0x90]; void* Texture;
};
static_assert(offsetof(DrawTextLayout, Opacity) == 0x2c);
static_assert(offsetof(DrawTextLayout, Texture) == 0xc0);
// ModelClass: 0x140265d10 installs an alRenderable, with alHModel type-chain
// checks in 0x1402660f0. 0x14025ec10 loads alAnim objects into the model.
struct Model {
    std::uint8_t Pad00[0x48]; void* Renderable;
    std::uint8_t Pad50[0x68]; void* Animation;
};
static_assert(offsetof(Model, Renderable) == 0x48);
static_assert(offsetof(Model, Animation) == 0xb8);
// 0x1403a4510 constructs DrawTextClass via 0x14025b070 and stores it here.
// This planet-label owner differs from GameObjectClass's unrelated +0x2a8.
struct PlanetLabelOwner { std::uint8_t Pad[0x2a8]; void* Text; };
static_assert(offsetof(PlanetLabelOwner, Text) == 0x2a8);
// FunctionPerceptualEvaluatorClass and its input, as read by 0x14064f3e0.
struct FunctionEvaluator { std::uint8_t Pad[0x88]; const void* Function; };
struct EvaluationInput { std::uint8_t Pad[0x58]; const void* Context; };
static_assert(offsetof(FunctionEvaluator, Function) == 0x88);
static_assert(offsetof(EvaluationInput, Context) == 0x58);
// Command-bar manager: 0x14030ae50 installs argument 20 at +0x2838.
// The startup call in 0x14004b250 supplies 0x1400d6770, which returns
// the uint32 global 0x140b0a320 (mov eax at 0x1400d6792).
using RecordObjectCallback = std::uint32_t (*)(void*);
struct CommandBarManager {
    std::uint8_t Pad00[0xe08]; void* LastObject;
    std::uint8_t PadE10[0x1a28]; RecordObjectCallback RecordObject;
};
static_assert(offsetof(CommandBarManager, LastObject) == 0xe08);
static_assert(offsetof(CommandBarManager, RecordObject) == 0x2838);

// XMLLoadableFactory's ability objects have a RefCountClass subobject at
// +8: factory 0x14068a020 -> 0x1406ee780 (AbsorbBlasterAbilityClass),
// and 0x14068a050 (ArcSweepAttackAbilityClass). Both secondary slot 1
// entries are 0x1401f92c0, as is SpecialAbilityClass's base entry.
struct ReferenceSubobject { void* Vtable; };
struct AbilityObject { void* XmlVtable; ReferenceSubobject Reference; };
struct AbilityReference { AbilityObject* Object; };
static_assert(offsetof(ReferenceSubobject, Vtable) == 0);
static_assert(offsetof(AbilityObject, Reference) == 8);
static_assert(offsetof(AbilityReference, Object) == 0);
} // namespace

namespace leaf {
std::uint32_t Query_Mode_When_Summary_Inactive_LX(void* mode) {
    // GameModeClass slot 28: GalacticModeClass 0x14017d070 returns eax=0,
    // LandModeClass 0x14018ceb0 returns 1, SpaceModeClass 0x14018cec0 2.
    // Callback argument 21 in 0x14004b250 -> 0x14030ae50. Empty paths
    // have no defined original result; only dispatched paths define eax.
    if (*reimpl::at<std::uint8_t>(0x140a620d0) == 1 || mode == nullptr) return 0;
    return Slot<std::uint32_t (*)(void*)>(mode, 28)(mode);
}
REIMPL_REPLACE(0x1400d63f0, leaf::Query_Mode_When_Summary_Inactive_LX);

bool Terrain_Has_Active_Layer_LX(void* self) {
    if (*engine::graphics::Terrain_Water_Query_Field() == 0) return false;
    void* renderer = static_cast<TerrainOwner*>(self)->Renderer;
    // alD3dTerrainRender slot 10, 0x14018fd90: bool(this).
    return Slot<bool (*)(void*)>(renderer, 10)(renderer);
}
REIMPL_REPLACE(0x140136840, leaf::Terrain_Has_Active_Layer_LX);

bool Terrain_Has_Layer_Frames_LX(void* self) {
    if (*engine::graphics::Terrain_Water_Query_Field() == 0) return false;
    void* renderer = static_cast<TerrainOwner*>(self)->Renderer;
    // alD3dTerrainRender slot 11, 0x14018fde0: bool(this).
    return Slot<bool (*)(void*)>(renderer, 11)(renderer);
}
REIMPL_REPLACE(0x140136860, leaf::Terrain_Has_Layer_Frames_LX);

std::int32_t Unlock_Current_Vertex_Buffer_LX() {
    return engine::graphics::Unlock_Primitive_Vertex_24();
}


void GUIGadgetEditboxClass_Refresh_Caret_Color_LX(void* self) {
    auto* editbox = static_cast<Editbox*>(self);
    editbox->DirtyMask = 15;
    editbox->Dirty = 1;
    void* caret = &editbox->Caret;
    // DrawPrimitiveClass slot 5, 0x14026f7d0: void(this, color pointer).
    Slot<void (*)(void*, const std::uint32_t*)>(caret, 5)(caret, editbox->Color);
}
REIMPL_REPLACE(0x1401e5150, leaf::GUIGadgetEditboxClass_Refresh_Caret_Color_LX);

void DrawTextClass_Set_Opacity_LX(void* self, float opacity) {
    engine::graphics::Set_Draw_Text_Opacity(self,opacity);
}
REIMPL_REPLACE(0x14025bc50, leaf::DrawTextClass_Set_Opacity_LX);

bool Model_Test_Renderable_LX(void* self, void* query) {
    void* renderable = static_cast<Model*>(self)->Renderable;
    if (renderable == nullptr) return false;
    // alRenderable slot 16: alHModel 0x14012c9c0, alRenderableMesh
    // 0x14014c520 and alSimpleScene 0x1401b2950 read rdx, return bool.
    // Base/other implementations (0x14013b7d0) return false.
    return Slot<bool (*)(void*, void*)>(renderable, 16)(renderable, query);
}
REIMPL_REPLACE(0x1402641a0, leaf::Model_Test_Renderable_LX);

std::uint32_t Model_Get_Animation_Frame_Count_LX(void* self) {
    void* animation = static_cast<Model*>(self)->Animation;
    if (animation == nullptr) return 0;
    // alAnim slot 5: alRawAnim/alQuantizedAnim both use 0x14019f3b0,
    // which loads a dword at +0x30 into eax.
    return Slot<std::uint32_t (*)(void*)>(animation, 5)(animation);
}
REIMPL_REPLACE(0x1402647c0, leaf::Model_Get_Animation_Frame_Count_LX);


void* GameObjectClass_Delete_From_Refcount_LX(void* self) {
    if (reinterpret_cast<std::uintptr_t>(self) == 8) return nullptr;
    // GameObjectClass's +8 RefCountClass vtable slot 2, 0x14038a250,
    // adjusts this then jumps to 0x14038a310: void*(this, uint32 flags).
    return Slot<void* (*)(void*, std::uint32_t)>(self, 2)(self, 1);
}
REIMPL_REPLACE(0x140391240, leaf::GameObjectClass_Delete_From_Refcount_LX);

void Set_Planet_Label_Color_LX(void* self, std::uintptr_t, const std::uint32_t* color) {
    void* text = static_cast<PlanetLabelOwner*>(self)->Text;
    // DrawTextClass slot 5, 0x14025bbd0: void(this, color pointer).
    if (text != nullptr) Slot<void (*)(void*, const std::uint32_t*)>(text, 5)(text, color);
}
REIMPL_REPLACE(0x1403a8880, leaf::Set_Planet_Label_Color_LX);

std::uintptr_t Record_Command_Bar_Object_LX(void* self, void* mode) {
    if (mode == nullptr) return reinterpret_cast<std::uintptr_t>(self);
    auto* manager = static_cast<CommandBarManager*>(self);
    manager->LastObject = mode;
    return manager->RecordObject(mode);
}
REIMPL_REPLACE(0x1403ce850, leaf::Record_Command_Bar_Object_LX);

std::uint32_t Release_Ability_Reference_LX(void* self) {
    AbilityObject* object = static_cast<AbilityReference*>(self)->Object;
    // Empty path leaves no defined original result. Preserve the release's
    // uint32 return on the nonempty path (RefCountClass slot 1, 0x1401f92c0).
    if (object == nullptr) return 0;
    void* reference = &object->Reference;
    return Slot<std::uint32_t (*)(void*)>(reference, 1)(reference);
}
REIMPL_REPLACE(0x140516c40, leaf::Release_Ability_Reference_LX);

bool FunctionPerceptualEvaluatorClass_Evaluate_LX(void* self, const void* input, double* result) {
    const void* function = static_cast<FunctionEvaluator*>(self)->Function;
    if (function == nullptr) return false;
    const void* context = static_cast<const EvaluationInput*>(input)->Context;
    using Evaluate = bool (*)(const void*, const void*, double*);
    // PerceptionFunctionG.dll IAT entry, decorated signature:
    // ?Evaluate@PerceptionFunctionClass@@QEBA_NAEBVPerceptionContextClass@@AEAN@Z
    return engine::ai::Evaluate_Perception(function, context, result);
}
REIMPL_REPLACE(0x14064f3e0, leaf::FunctionPerceptualEvaluatorClass_Evaluate_LX);
} // namespace leaf
