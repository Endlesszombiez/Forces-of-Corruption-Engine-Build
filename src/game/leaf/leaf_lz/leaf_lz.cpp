#include "game/ui/staging_menu.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recovery, group lz. Names describe the observed behavior.
#include "core/hook.hpp"
#include "game/application/background_cursor.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
// GameModeManager: +0x38 is one of the game modes constructed by
// 14028b080 (1404b1270 / 1403b5210 / 1404d6ba0).
struct ModeManager { std::uint8_t Unknown00[0x1c]; std::uint32_t Mode; std::uint8_t Unknown20[0x18]; void* Active; };
static_assert(offsetof(ModeManager, Mode) == 0x1c);
static_assert(offsetof(ModeManager, Active) == 0x38);
// alTerrain's renderer is constructed as alD3dTerrainRender by 14013eb30.
struct Terrain { std::uint8_t Unknown00[0xd8]; void* Renderer; };
static_assert(offsetof(Terrain, Renderer) == 0xd8);
// alRenderable/alHModel: transform and parent, evidenced by 14013f590,
// 14012b760 (clears each child's parent), and 14013f890.
struct Renderable { std::uint8_t Unknown00[0x38]; float Transform[12]; std::uint8_t Unknown68[0x48]; void* Parent; };
static_assert(offsetof(Renderable, Transform) == 0x38);
static_assert(offsetof(Renderable, Parent) == 0xb0);
// alD3dEffectInstance: effect at +0x30 comes from 14018a220 in 14018b4d0.
struct EffectInstance { std::uint8_t Unknown00[0x30]; void* Effect; };
static_assert(offsetof(EffectInstance, Effect) == 0x30);
// alD3dDepthBuffer: 140198c00 creates the surface through the D3D device.
struct DepthBuffer { std::uint8_t Unknown00[0x38]; IDirect3DSurface9* Surface; };
static_assert(offsetof(DepthBuffer, Surface) == 0x38);
// alParticlesConstants: ReferenceListClass<alParticles> at +0x1360,
// named explicitly in constructor 14019d200.
struct ParticleConstants { std::uint8_t Unknown00[0x1360]; std::uint8_t Particles[0x30]; };
static_assert(offsetof(ParticleConstants, Particles) == 0x1360);
struct Particle { void* VTable; std::uint8_t Unknown08[8]; std::uint8_t Membership[0x20]; };
static_assert(offsetof(Particle, Membership) == 0x10);
// ModelClass owns an alRenderable at +0x48 (140265d10).
struct Model { std::uint8_t Unknown00[0x48]; void* RenderObject; };
static_assert(offsetof(Model, RenderObject) == 0x48);
// Command bar: scene constructed by 140272100 in 14030ae50.
struct CommandBar { std::uint8_t Unknown00[0xfb8]; void* Scene; std::uint8_t UnknownFC0[0x16d9]; std::uint8_t Disabled; };
static_assert(offsetof(CommandBar, Scene) == 0xfb8);
static_assert(offsetof(CommandBar, Disabled) == 0x2699);
// Component metadata is a 72-byte record in table 140a174e0; 140347da0
// installs the record pointer in the component. Callback is record +0x18.
struct ComponentMetadata { std::uint8_t Unknown00[0x18]; std::uintptr_t (*Activate)(void*); };
static_assert(offsetof(ComponentMetadata, Activate) == 0x18);
struct ModelComponent { std::uint8_t Unknown00[0x98]; ComponentMetadata* Metadata; };
static_assert(offsetof(ModelComponent, Metadata) == 0x98);
struct TextRecord { std::uint8_t Unknown00[0x20]; std::uint8_t Text[0x20]; };
static_assert(offsetof(TextRecord, Text) == 0x20);
struct TextComponent { std::uint8_t Unknown00[0xd0]; TextRecord* Record; };
static_assert(offsetof(TextComponent, Record) == 0xd0);
struct EatState { std::uint8_t Unknown00[0x220]; void* Victim; };
static_assert(offsetof(EatState, Victim) == 0x220);
struct Eater { std::uint8_t Unknown00[0x100]; EatState* State; };
static_assert(offsetof(Eater, State) == 0x100);
// All virtual dispatch remains through the original object's vtable.
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
IDirect3DDevice9* Device() {
    // Recovered 1401771a0 is tiny::Get_Global_Qword<140a6d480>.
    return reinterpret_cast<IDirect3DDevice9*>(engine::graphics::Device());
}
}

namespace leaf {
std::uint32_t Get_Active_Mode_LZ(void* self) {
    auto* manager = static_cast<ModeManager*>(self);
    if (!manager->Active) return manager->Mode;
    // GameModeClass slot 28: Galactic 14017d070, Land 14018ceb0,
    // Space 14018cec0 all return uint32 and read no extra parameters.
    using Fn = std::uint32_t (*)(void*);
    return Slot<Fn>(manager->Active, 28)(manager->Active);
}
REIMPL_REPLACE(0x140047920, leaf::Get_Active_Mode_LZ);

std::uint32_t Release_Preview_Texture_LZ() {
    void* texture = engine::ui::Skirmish().Preview;
    engine::ui::Skirmish().Preview_Size = 0;
    if (!texture) return 0;
    // TextureClass (140271bb0), RefCountClass slot 1, 1401f92c0.
    using Fn = std::uint32_t (*)(void*);
    auto result = Slot<Fn>(texture, 1)(texture);
    engine::ui::Skirmish().Preview = nullptr;
    return result;
}
REIMPL_REPLACE(0x140102170, leaf::Release_Preview_Texture_LZ);

std::uintptr_t Refresh_Terrain_Renderer_LZ(void* self) {
    void* renderer = static_cast<Terrain*>(self)->Renderer;
    auto* enabled = engine::graphics::Terrain_Baked_Mode_Field();
    const auto saved = *enabled;
    *enabled = 0;
    std::uintptr_t result = 0;
    // alD3dTerrainRender slot 8, 14018fc60; no additional arguments,
    // release-call rax or residual rax on the other paths (indirect rule 5).
    if (renderer) {
        using Fn = std::uintptr_t (*)(void*);
        result = Slot<Fn>(renderer, 8)(renderer);
    }
    *enabled = saved;
    return result;
}
REIMPL_REPLACE(0x140133d90, leaf::Refresh_Terrain_Renderer_LZ);

std::int32_t Hide_Device_Cursor_LZ() {
    if(!engine::application::Desktop_Cursor_Allowed())return 0;
    auto* device = Device();
    return device ? device->ShowCursor(FALSE) : 0;
}
REIMPL_REPLACE(0x14013eac0, leaf::Hide_Device_Cursor_LZ);








std::uintptr_t Release_First_Particle_LZ(void* self) {
    void* detached;
    void* membership = Take_First_Membership(static_cast<ParticleConstants*>(self)->Particles, &detached);
    if (!membership) return 0;
    auto* particle = reinterpret_cast<Particle*>(reinterpret_cast<std::uintptr_t>(membership) - offsetof(Particle, Membership));
    if (!particle) return reinterpret_cast<std::uintptr_t>(membership);
    // alParticles / RefCountClass slot 1, 1401f92c0: uint32 reference count.
    using Fn = std::uint32_t (*)(void*);
    return Slot<Fn>(particle, 1)(particle);
}
REIMPL_REPLACE(0x14019dc60, leaf::Release_First_Particle_LZ);

std::uint32_t alD3dEffectStateManager_Set_NPatch_Mode_LZ(void*, float segments) {
    Device()->SetNPatchMode(segments);
    return 0;
}
REIMPL_REPLACE(0x1401b53d0, leaf::alD3dEffectStateManager_Set_NPatch_Mode_LZ);

std::int32_t Set_Registry_Binary_LZ(void* self, const char* name, const std::uint8_t* data, std::uint32_t bytes) {
    HKEY key = *static_cast<HKEY*>(self);
    if (!key) return 0;
    using Fn = LSTATUS (WINAPI*)(HKEY, LPCSTR, DWORD, DWORD, const BYTE*, DWORD);
    return (*reimpl::at<Fn>(reimpl::Import::ADVAPI32_RegSetValueExA))(key, name, 0, REG_BINARY, data, bytes);
}
REIMPL_REPLACE(0x14021fc90, leaf::Set_Registry_Binary_LZ);


void Render_Active_Mode_LZ(void* self, float elapsed) {
    void* mode = static_cast<ModeManager*>(self)->Active;
    if (!mode) return;
    // All three recovered slot21 implementations receive elapsed in XMM1.
    // Callers do not consume the residual integer return register.
    using Fn = void (*)(void*, float);
    Slot<Fn>(mode, 21)(mode, elapsed);
}
REIMPL_REPLACE(0x14028c500, leaf::Render_Active_Mode_LZ);

std::uintptr_t Render_Command_Bar_Scene_LZ(void* self) {
    auto* bar = static_cast<CommandBar*>(self);
    if (bar->Disabled || !bar->Scene) return 0;
    // RtsSceneClass slot 10, 1402754f0 (then 140267c90): uint32 flags.
    using Fn = std::uintptr_t (*)(void*, std::uint32_t);
    return Slot<Fn>(bar->Scene, 10)(bar->Scene, 0);
}
REIMPL_REPLACE(0x140301100, leaf::Render_Command_Bar_Scene_LZ);

std::uintptr_t ModelComponentClass_Activate_LZ(void* self) {
    auto* metadata = static_cast<ModelComponent*>(self)->Metadata;
    if (!metadata || !metadata->Activate) return 0;
    // Table 140a174e0+72*i+0x18: component callbacks, e.g. 140346520,
    // 140347600, 1403476a0, 140347720. They consume only this (or ignore it).
    // Tail-forward residual integer rax is preserved per indirect rule 5.
    return metadata->Activate(self);
}
REIMPL_REPLACE(0x14034d1b0, leaf::ModelComponentClass_Activate_LZ);

std::uintptr_t TextComponentClass_Refresh_Text_LZ(void* self) {
    auto* record = static_cast<TextComponent*>(self)->Record;
    if (!record) return 0;
    // TextComponentClass slot 41, 140352250: text object pointer, byte
    // parameter (unused by implementation), byte force flag; residual rax.
    using Fn = std::uintptr_t (*)(void*, void*, std::uint8_t, std::uint8_t);
    return Slot<Fn>(self, 41)(self, record->Text, 1, 0);
}
REIMPL_REPLACE(0x140350c70, leaf::TextComponentClass_Refresh_Text_LZ);

// Native tutorial lifetime/dispatch: game/story/tutorial_state.cpp.

void Show_Story_Summary_LZ() {
    // Recovered 14047edf0 and installed 140107280 have no result contract.
    using Fn=void(*)(void*,void*,const char*,std::int32_t);
    auto callback=*engine::ui::Game_Callback_Field<Fn>(0x140b311d8);
    if(callback)callback(engine::story::Dialog_Cache_As<void>(),&engine::story::Dialog_Table(),nullptr,-1);
}
REIMPL_REPLACE(0x14047edf0, leaf::Show_Story_Summary_LZ);

std::uintptr_t PlanDefinitionManagerClass_Delete_Plan_LZ(void*, void* plan) {
    if (!plan) return 0;
    // PlanDefinitionClass slot 2, 14066ed20: deleting destructor (this, flags).
    using Fn = void* (*)(void*, std::uint32_t);
    return reinterpret_cast<std::uintptr_t>(Slot<Fn>(plan, 2)(plan, 1));
}
REIMPL_REPLACE(0x1404e7150, leaf::PlanDefinitionManagerClass_Delete_Plan_LZ);

bool EatAttackAbilityClass_End_If_Victim_LZ(void* self, void* eater, void* victim) {
    if (!eater || !victim) return 0;
    auto* state = static_cast<Eater*>(eater)->State;
    if (!state || state->Victim != victim) return 0;
    // EatAttackAbilityClass slot 31, 1406f80d0: this/eater/victim; bool in al.
    // Preserve the boolean result; normalize undefined early returns to false.
    using Fn = bool (*)(void*, void*, void*);
    return Slot<Fn>(self, 31)(self, eater, victim);
}
REIMPL_REPLACE(0x1406f7e80, leaf::EatAttackAbilityClass_End_If_Victim_LZ);
}
