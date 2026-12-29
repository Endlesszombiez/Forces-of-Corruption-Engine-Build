#include "game/render/frame_tape.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/retry_callbacks.hpp"
#include "game/render/atlas_index.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recovery group ly. Names describe behavior where original names are unknown.
#include "core/hook.hpp"
#include "game/application/background_cursor.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/tiny_templates.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
// Steam call-result dispatch is owned by game/platform/steam_call_result.cpp.
// alD3dEffectInstance, 0x14018b310 stores the alD3dEffect returned by 0x14018a220.
// 0x140347da0 attaches one of the 72-byte global component callback records.
struct Component_Callbacks { std::uint8_t Unknown[0x20]; std::uintptr_t (*Action)(void*); };
static_assert(offsetof(Component_Callbacks, Action) == 0x20);
struct Button { std::uint8_t Unknown[0x98]; Component_Callbacks* Callbacks; };
static_assert(offsetof(Button, Callbacks) == 0x98);
struct Effect_Instance { std::uint8_t Unknown[0x30]; void* Effect; };
static_assert(offsetof(Effect_Instance, Effect) == 0x30);
// alD3dTexture2D: 0x14018d9f0 obtains Texture from D3DXCreateTextureFromFileInMemoryEx.
struct Texture_Lock { std::uint8_t Unknown[0x78]; IDirect3DTexture9* Texture; std::uint8_t Locked; };
static_assert(offsetof(Texture_Lock, Texture) == 0x78);
static_assert(offsetof(Texture_Lock, Locked) == 0x80);
// 0x1401acd60 obtains this index buffer through CreateIndexBuffer (0x140177fa0).
struct Index_Buffer_Holder { IDirect3DIndexBuffer9* Buffer; };
static_assert(offsetof(Index_Buffer_Holder, Buffer) == 0);
// ModelClass (RTTI 0x140859718), alRenderable member assigned by 0x140265d10 and used by 0x140264a10.
struct Model { std::uint8_t Unknown[0x48]; void* Render_Model; };
static_assert(offsetof(Model, Render_Model) == 0x48);
// Game mode manager's current GameModeClass, selected in 0x14028e890.
struct Component_Holder { void* Component; };
static_assert(offsetof(Component_Holder, Component) == 0);
// UI owner, holder at +0x2028 allocated and filled by 0x1402e9700.
struct Component_Owner { std::uint8_t Unknown[0x2028]; Component_Holder* Holder; };
static_assert(offsetof(Component_Owner, Holder) == 0x2028);
struct Mode_Manager { std::uint8_t Unknown[0x38]; void* Current_Mode; };
static_assert(offsetof(Mode_Manager, Current_Mode) == 0x38);
// GameModeClass (0x14035ad70 installs its vtable); 0x14035c9a0 increments this counter.
struct Mode { std::uint8_t Unknown[0x10]; std::uint32_t Counter; };
static_assert(offsetof(Mode, Counter) == 0x10);
// SpecialAbilityClass, virtual method 0x14048e3c0 reads this enable byte.
struct Ability { std::uint8_t Unknown[0x42]; std::uint8_t Enabled; };
static_assert(offsetof(Ability, Enabled) == 0x42);
// StoryEventClass and subclasses returned by the story-event map (0x14052ef90).
struct Story_Event { std::uint8_t Unknown[0x4c]; std::uint8_t Triggered; };
static_assert(offsetof(Story_Event, Triggered) == 0x4c);
// GameObjectClass's special-ability state and object identifier, as read by 0x1406f2a00.
struct Cable_State { std::uint8_t Unknown[0x140]; std::uint32_t Target_ID; };
static_assert(offsetof(Cable_State, Target_ID) == 0x140);
struct Cable_Owner { std::uint8_t Unknown[0x100]; Cable_State* State; };
static_assert(offsetof(Cable_Owner, State) == 0x100);
struct Cable_Target { std::uint8_t Unknown[0x50]; std::uint32_t ID; };
static_assert(offsetof(Cable_Target, ID) == 0x50);
// TacticalRegionAITargetLocationClass (RTTI 0x1408ce548), token at +0x18.
struct Region_Location { std::uint8_t Unknown[0x18]; std::uint32_t Token; };
static_assert(offsetof(Region_Location, Token) == 0x18);
}

namespace leaf {
// Entry body and registration moved to game/platform native module.

std::uint32_t Release_Lua_Number_Holder_LY(void* self) {
    void* object = *static_cast<void**>(self);
    if (!object) return 0;
    // LuaValue<double,4>, identified by interface ID 0x140a157c0 in 0x140088fe0.
    // Slot 1 is RefCountClass::Release, 0x1401f92c0, uint32_t(void*).
    using Release = std::uint32_t (*)(void*);
    return (*reinterpret_cast<Release* const*>(object))[1](object);
}
REIMPL_REPLACE(0x14008c760, leaf::Release_Lua_Number_Holder_LY);

std::int32_t Show_Device_Cursor_LY() {
    if(!engine::application::Desktop_Cursor_Allowed())return 0;
    auto* device = reinterpret_cast<IDirect3DDevice9*>(engine::graphics::Device());
    return device ? device->ShowCursor(TRUE) : 0;
}
REIMPL_REPLACE(0x14013ea90, leaf::Show_Device_Cursor_LY);

std::int32_t Evict_Managed_Resources_LY() {
    auto* device = reinterpret_cast<IDirect3DDevice9*>(engine::graphics::Device());
    return device ? device->EvictManagedResources() : 0;
}
REIMPL_REPLACE(0x14013eee0, leaf::Evict_Managed_Resources_LY);






bool Unlock_Texture_Level_Zero_LY(void* self) {
    auto* owner = static_cast<Texture_Lock*>(self);
    const auto status=owner->Texture->UnlockRect(0);
    engine::graphics::frames::display_updates.End(owner->Texture,status);
    owner->Locked = 0;
    return true;
}
REIMPL_REPLACE(0x14018dd90, leaf::Unlock_Texture_Level_Zero_LY);

std::uint32_t Release_Index_Buffer_LY(void* self) {return engine::graphics::Release_Dynamic_Index_Storage(self);}


std::uintptr_t Update_Current_Mode_LY(void* self) {
    void* mode = static_cast<Mode_Manager*>(self)->Current_Mode;
    if (!mode) return 0;
    // GameModeClass slot 20: LandModeClass 0x1403ba400, SpaceModeClass
    // 0x1404d8de0, GalacticModeClass 0x14001fa90; all take only this.
    using Update = std::uintptr_t (*)(void*);
    return (*reinterpret_cast<Update* const*>(mode))[20](mode);
}
REIMPL_REPLACE(0x14028bd50, leaf::Update_Current_Mode_LY);

std::uint32_t Release_Command_Bar_Texture_LY() {
    return atlas::Release_Command_Bar_Texture();
}
REIMPL_REPLACE(0x14034b790, leaf::Release_Command_Bar_Texture_LY);

void Advance_Current_Mode_Counter_LY(void* self) {
    void* mode=static_cast<Mode_Manager*>(self)->Current_Mode;
    if(mode) (void)Increment_Unpaused_Mode_Counter_LY(mode);
}
REIMPL_REPLACE(0x14028a4c0,leaf::Advance_Current_Mode_Counter_LY);

std::uintptr_t Increment_Unpaused_Mode_Counter_LY(void* self) {
    // GameModeClass slot 9: Land/Space 0x1403b8940 (zero-extended byte),
    // Galactic 0x1404b2360 (AL), purecall in the abstract base. Both read only this.
    using Is_Paused = std::uintptr_t (*)(void*);
    const auto result = (*reinterpret_cast<Is_Paused* const*>(self))[9](self);
    if ((result & 0xff) == 0) ++static_cast<Mode*>(self)->Counter;
    return result;
}
REIMPL_REPLACE(0x14035c9a0, leaf::Increment_Unpaused_Mode_Counter_LY);

std::uintptr_t LandModeClass_Request_Refresh_LY(void* self) {
    tiny::Store_Byte_Field<0x9a, 1>(self); // recovered 0x14035b2e0.
    // LandModeClass slot 41: 0x1403b86c0, no parameters beyond this;
    // tail-forwards the residual RAX of its final setter.
    using Refresh = std::uintptr_t (*)(void*);
    return (*reinterpret_cast<Refresh* const*>(self))[41](self);
}
REIMPL_REPLACE(0x1403b5a40, leaf::LandModeClass_Request_Refresh_LY);

std::uintptr_t SpecialAbilityClass_Disable_Target_LY(void* self, void* target) {
    if (!target || static_cast<Ability*>(self)->Enabled != 1) return 0;
    // SpecialAbilityClass slot 15: 0x14048f1e0 and subclass implementations
    // 0x1405931b0, 0x1406f0190, 0x1406f3aa0, 0x1406fc270, 0x140708840,
    // 0x140712c60, 0x140713710, 0x140713d20, 0x140714620, 0x140714e20,
    // 0x140716810, 0x140719840, 0x14001fa90. Extra reason is an int32
    // where consumed; implementations ignoring it leave residual RAX.
    using Disable = std::uintptr_t (*)(void*, void*, std::int32_t);
    return (*reinterpret_cast<Disable* const*>(self))[15](self, target, 3);
}
REIMPL_REPLACE(0x14048e3c0, leaf::SpecialAbilityClass_Disable_Target_LY);

std::uintptr_t Reset_Named_Story_Event_LY(void* map, const char* name) {
    auto* event = reinterpret_cast<Story_Event*>(Find_Upper_Name_Entry(map, name));
    if (!event) return 0;
    // StoryEventClass slot 4: 0x14045e480/4b0/550/5c0/660 and
    // 0x140546b50/0x14073e990. They read only this (or nothing) and have RAX results
    // or residual RAX; use indirect rule 5 for the common forward type.
    using Reset = std::uintptr_t (*)(void*);
    auto function = (*reinterpret_cast<Reset* const*>(event))[4];
    event->Triggered = 0;
    return function(event);
}
REIMPL_REPLACE(0x14052fdf0, leaf::Reset_Named_Story_Event_LY);

std::uint32_t ActivateRetryDialog_Notify_LY() {
    // 0x14004b250 passes 0x1400dca70 to setter 0x140463c80. That target
    // reads no incoming registers; its result is discarded here.
    auto callback = engine::ui::Retry_Callbacks().Open;
    if (callback) callback();
    return 0;
}
REIMPL_REPLACE(0x140540b00, leaf::ActivateRetryDialog_Notify_LY);

std::uintptr_t CableAttackAbilityClass_Cancel_Matching_Target_LY(void* self, void* source, void* target) {
    auto* state = static_cast<Cable_Owner*>(source)->State;
    if (!state) return 0;
    const auto id = static_cast<Cable_Target*>(target)->ID;
    if (state->Target_ID != id) return id; // EAX is the loaded target ID on this exit.
    // CableAttackAbilityClass slot 31, 0x1406f2c20: this, source, target;
    // returns integer 0/1 in EAX. R9 is not read by the implementation.
    using Cancel = std::uintptr_t (*)(void*, void*, void*);
    return (*reinterpret_cast<Cancel* const*>(self))[31](self, source, target);
}
REIMPL_REPLACE(0x1406f2a00, leaf::CableAttackAbilityClass_Cancel_Matching_Target_LY);

void* TacticalRegionAITargetLocationClass_Get_Token_Name_LY(void* self, void* output) {
    void* converter = *reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // 0x14046ea70 creates EnumConversionClass<PerceptionTokenType> through
    // 0x14046d0c0. Slot 5 is 0x1401dc0c0: (this, string*, uint32 token).
    using Get_Name = void* (*)(void*, void*, std::uint32_t);
    (*reinterpret_cast<Get_Name* const*>(converter))[5](converter, output, static_cast<Region_Location*>(self)->Token);
    return output;
}
REIMPL_REPLACE(0x1407254b0, leaf::TacticalRegionAITargetLocationClass_Get_Token_Name_LY);

std::uintptr_t Show_Stored_UI_Component_LY(void* self) {
    auto* holder = static_cast<Component_Owner*>(self)->Holder;
    if (!holder) return 0;
    // 0x1402e9700 obtains BaseComponentClass through factory 0x14034b3e0.
    // Slot 15: 0x14034cda0, ShellComponentClass override 0x14034cdb0;
    // both consume this and a byte enable flag, leaving residual RAX.
    using Show = std::uintptr_t (*)(void*, std::uint8_t);
    return (*reinterpret_cast<Show* const*>(holder->Component))[15](holder->Component, 1);
}
REIMPL_REPLACE(0x1402f8d80, leaf::Show_Stored_UI_Component_LY);

std::uintptr_t Show_UI_Component_339_LY() {
    void* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x339));
    if (!component) return 0;
    // 0x140347da0 fills the global table from registered BaseComponentClass
    // objects and sets their callback records. Same slot 15 signatures as above:
    // 0x14034cda0 and ShellComponentClass 0x14034cdb0.
    using Show = std::uintptr_t (*)(void*, std::uint8_t);
    return (*reinterpret_cast<Show* const*>(component))[15](component, 1);
}
REIMPL_REPLACE(0x1403d28d0, leaf::Show_UI_Component_339_LY);

std::uintptr_t ButtonComponentClass_Invoke_Action_LY(void* self) {
    auto* callbacks = static_cast<Button*>(self)->Callbacks;
    if (!callbacks || !callbacks->Action) return 0;
    // Callback offset +0x20 of each global table record, not a virtual slot.
    // All 0x3c5 records in image 0x140a174e0 were checked: the only non-null
    // targets are 0x1403468a0 (no arguments), 0x140346950 and 0x140347170
    // (this only). All leave RAX or a tail callee's RAX; indirect rule 5.
    return callbacks->Action(self);
}
REIMPL_REPLACE(0x140350ca0, leaf::ButtonComponentClass_Invoke_Action_LY);
}
