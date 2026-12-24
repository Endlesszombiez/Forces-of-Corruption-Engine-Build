#include "game/audio/weather_audio.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/mutable_text.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/render_state.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recovery group mg. Original names are unknown except RTTI names.
#include "core/hook.hpp"
#include "game/application/background_cursor.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/render/texture_pipeline.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*reinterpret_cast<Fn* const*>(object))[index];
}
// SingletonInstance<SteamClass>, RTTI 1407ffcc8; instance tested at +8.
struct SteamSingleton { void* VTable; void* Instance; };
static_assert(offsetof(SteamSingleton, Instance) == 8);
// GameModeClass, installed by 14035ad70; active global 140b15418.
struct Mode { std::uint8_t Unknown00[0xc]; std::int32_t State; std::uint8_t Unknown10[0x2c1]; std::uint8_t Disabled; };
static_assert(offsetof(Mode, State) == 0xc);
static_assert(offsetof(Mode, Disabled) == 0x2d1);
struct ModeListener { std::uint8_t Unknown00[0xe9]; std::uint8_t Enabled; };
static_assert(offsetof(ModeListener, Enabled) == 0xe9);
// alD3dTextureCube: D3DXCreateCubeTextureFromFileInMemory writes +78
// in 140199320; primary and membership vtables written by 140198e70.
struct CubeTexture { void* VTable; std::uint8_t Unknown08[8]; void* MembershipVTable; std::uint8_t Unknown18[0x60]; IDirect3DCubeTexture9* Texture; };
static_assert(offsetof(CubeTexture, VTable) == 0);
static_assert(offsetof(CubeTexture, MembershipVTable) == 0x10);
static_assert(offsetof(CubeTexture, Texture) == 0x78);
// alD3d*Param has D3DXHANDLE at +8; its alD3dEffect argument holds the
// ID3DXEffect from D3DXCreateEffect (1401ae720) at +68.
struct EffectParameter { void* VTable; const char* Handle; };
static_assert(offsetof(EffectParameter, Handle) == 8);
struct Effect { std::uint8_t Unknown00[0x68]; void* D3DXEffect; };
static_assert(offsetof(Effect, D3DXEffect) == 0x68);
// Uniscribe string record, 1401d21d0 frees text and SCRIPT_STRING_ANALYSIS.
struct ScriptString { void* Text; std::uint8_t Unknown08[0x18]; void* Analysis; };
static_assert(offsetof(ScriptString, Text) == 0);
static_assert(offsetof(ScriptString, Analysis) == 0x20);
// Smart pointer storage, constructor 1402270e0 / 140515e80.
struct Reference { void* Object; };
static_assert(offsetof(Reference, Object) == 0);
// IXMLLoadableClass implementations have RefCountClass at +8.
// 140517990 obtains these from XMLLoadableFactory (14068b300).
struct XMLLoadable { void* VTable; void* ReferenceVTable; };
static_assert(offsetof(XMLLoadable, ReferenceVTable) == 8);
// GameObjectManager's intrusive membership list and GameObjectClass's
// MultiLinkedListMember subobject, used by 1402b6850 / caller 14039fc90.
struct ObjectManager { std::uint8_t Unknown00[0x130]; std::uint8_t Memberships[0x30]; };
static_assert(offsetof(ObjectManager, Memberships) == 0x130);
struct LinkedObject { std::uint8_t Unknown00[0x18]; std::uint8_t Membership[0x10]; };
static_assert(offsetof(LinkedObject, Membership) == 0x18);
// CommandBarClass caches a BaseComponentClass from component ID 108
// in 140306290, via 140347b50.
struct CommandBar { std::uint8_t Unknown00[0x2050]; void* Component; std::uint8_t Active; };
static_assert(offsetof(CommandBar, Component) == 0x2050);
static_assert(offsetof(CommandBar, Active) == 0x2058);
// 140347da0 installs these 72-byte records in BaseComponentClass+98.
// Callback targets at +38: 140347660, 1403477c0, 1403477e0, 140347ab0.
struct ComponentRecord { const char* Name; void* Component; std::uint8_t Unknown10[0x28]; std::uintptr_t (*Changed)(void*); std::uint8_t Unknown40[8]; };
static_assert(offsetof(ComponentRecord, Component) == 8);
static_assert(offsetof(ComponentRecord, Changed) == 0x38);
static_assert(sizeof(ComponentRecord) == 72);
struct ComponentOwner { std::uint8_t Unknown00[0x3e0]; std::uint8_t Flags; };
static_assert(offsetof(ComponentOwner, Flags) == 0x3e0);
// ButtonComponentClass, RTTI 140863b60, state and metadata in 1403551b0.
struct Button { std::uint8_t Unknown00[0x80]; ComponentOwner* Owner; std::uint8_t Unknown88[0x10]; ComponentRecord* Record; std::uint8_t UnknownA0[0x550]; std::int32_t State; };
static_assert(offsetof(Button, Owner) == 0x80);
static_assert(offsetof(Button, Record) == 0x98);
static_assert(offsetof(Button, State) == 0x5f0);
// WeatherSystemClass: 140468a50 fills +440 through alModelManager
// 140142d70; the result is an alRenderable (ALO model / particle renderable).
struct Weather { std::uint8_t Unknown00[0x440]; void* Renderable; };
static_assert(offsetof(Weather, Renderable) == 0x440);
// FleetLocomotorBehaviorClass's owning GameObjectClass at +28.
struct Locomotor { std::uint8_t Unknown00[0x28]; void* Owner; };
static_assert(offsetof(Locomotor, Owner) == 0x28);
// DrainLifeAbilityClass and GameObjectClass's SpecialAbilityDataPackClass;
// fields tested by 14071b590 and reset by slot 15 (14071bcc0).
struct DrainAbility { std::uint8_t Unknown00[0x180]; float Duration; };
static_assert(offsetof(DrainAbility, Duration) == 0x180);
struct DrainState { std::uint8_t Unknown00[0x390]; std::int32_t Count; };
static_assert(offsetof(DrainState, Count) == 0x390);
struct AbilityOwner { std::uint8_t Unknown00[0x100]; DrainState* State; };
static_assert(offsetof(AbilityOwner, State) == 0x100);
IDirect3DDevice9* Device() { return reinterpret_cast<IDirect3DDevice9*>(engine::graphics::Device()); }
}

namespace leaf {

bool Enable_From_Active_Mode_MG(void* self) {
    auto* mode = *engine::modes::Manager_Field<Mode*,0x38>();
    if (!mode || mode->Disabled == 1) return false;
    // GameModeClass slot 30: Land/Space 14017dc70, Galactic 14013b7d0;
    // both write AL only and read no parameters beyond this.
    using Fn = bool (*)(void*);
    const bool enabled = Slot<Fn>(mode, 30)(mode);
    if (enabled) static_cast<ModeListener*>(self)->Enabled = 1;
    return enabled;
}
REIMPL_REPLACE(0x140039120, leaf::Enable_From_Active_Mode_MG);

std::uintptr_t Clear_Active_Mode_Pending_MG() {
    auto* mode = *engine::modes::Manager_Field<Mode*,0x38>();
    if (!mode || mode->State != 0) return 0;
    // GameModeClass slot 8: Land/Space 1403baed0, Galactic 14001fa90;
    // only this is read; returns residual RAX (INDIRECT rule 5).
    using Fn = std::uintptr_t (*)(void*);
    Slot<Fn>(mode, 8)(mode);
    if (*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() == 1) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() = 0;
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 0;
    }
    // The public helper is void; retain its residual RAX per indirect rule 5.
    return std::bit_cast<Fn>(&Release_Pending_Entries)(audio::Primary_Audio_Field<void,0x490>());
}
REIMPL_REPLACE(0x140107220, leaf::Clear_Active_Mode_Pending_MG);

std::uintptr_t Unlock_2D_Texture_MG(void* self) {
    if (!self) return 0;
    // alD3dTexture slot 6: 2D 14018d9d0 returns EAX=0;
    // Cube 140199300 returns EAX=1. No additional parameters.
    using Fn = std::uint32_t (*)(void*);
    const auto kind = Slot<Fn>(self, 6)(self);
    if (kind) return kind;
    // Keep the entire call result, including the HRESULT bits above AL.
    using Result = std::uintptr_t (*)(void*);
    return std::bit_cast<Result>(&Unlock_Texture_Level_Zero_LY)(self);
}
REIMPL_REPLACE(0x14013e5c0, leaf::Unlock_2D_Texture_MG);

std::uintptr_t Set_Device_Cursor_Position_MG(std::int32_t x, std::int32_t y) {
    if(!engine::application::Desktop_Cursor_Allowed())return 0;
    auto* device = Device();
    if (!device) return 0;
    // IDirect3DDevice9::SetCursorPosition (slot 11) is void. The original
    // returns its residual RAX; use the widened ABI return of indirect rule 5.
    using Fn = std::uintptr_t (*)(void*, std::int32_t, std::int32_t, std::uint32_t);
    return Slot<Fn>(device, 11)(device, x, y, D3DCURSOR_IMMEDIATE_UPDATE);
}
REIMPL_REPLACE(0x14013eaf0, leaf::Set_Device_Cursor_Position_MG);

std::uint32_t Show_Cursor_If_Active_MG() {
    if (!*engine::graphics::Display_Field<std::uint8_t,0x91>() || *engine::graphics::Windowed_Field<std::uint8_t>()) return 0;
    if (engine::application::Desktop_Cursor_Allowed() && *engine::graphics::Display_Field<std::uint8_t,0x9a>()) Device()->ShowCursor(TRUE);
    return 1;
}
REIMPL_REPLACE(0x1401774f0, leaf::Show_Cursor_If_Active_MG);

std::int32_t Create_Index_Buffer_MG(std::uint32_t length, std::uint32_t usage, std::uint32_t format, std::uint32_t pool, void* output) {
    return Device()->CreateIndexBuffer(length, usage, static_cast<D3DFORMAT>(format), static_cast<D3DPOOL>(pool), static_cast<IDirect3DIndexBuffer9**>(output), nullptr);
}
REIMPL_REPLACE(0x140177fa0, leaf::Create_Index_Buffer_MG);


std::int32_t alD3dEyeObjPosParam_Apply_MG(void* self, void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Eye_Object_Position,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

std::int32_t alD3dSphLightAllParam_Apply_MG(void* self, void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Spherical_All,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

std::int32_t alD3dFogParam_Apply_MG(void* self, void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Fog,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

void Free_Script_String_MG(void* self) {
    engine::text::Destroy(self);
}

void* Retain_Steam_Socket_MG(void* self, void* object) {
    static_cast<Reference*>(self)->Object = object;
    if (object) {
        // SteamAsyncSocketImpl slot 0, 1401f92b0: uint32 AddRef(this).
        using Fn = std::uint32_t (*)(void*);
        Slot<Fn>(object, 0)(object);
    }
    return self;
}
REIMPL_REPLACE(0x1402270e0, leaf::Retain_Steam_Socket_MG);

std::uint32_t Detach_And_Release_Game_Object_MG(void* self, void* object) {
    if (!object) return 0;
    void* removed = Detach_Intrusive_Membership_BP(static_cast<ObjectManager*>(self)->Memberships, static_cast<LinkedObject*>(object)->Membership);
    if (!removed) return 0;
    // GameObjectClass primary slot 1, 140340890 -> 1401f92c0:
    // uint32 Release(this), no residual RDX parameter after detach.
    using Fn = std::uint32_t (*)(void*);
    return Slot<Fn>(object, 1)(object);
}
REIMPL_REPLACE(0x1402b6850, leaf::Detach_And_Release_Game_Object_MG);

std::uintptr_t Show_Command_Bar_Component_MG(void* self) {
    auto* bar = static_cast<CommandBar*>(self);
    std::uintptr_t result = 0;
    if (bar->Component) {
        // BaseComponentClass slot 15: 14034cda0; Shell 14034cdb0.
        // Both read only this and DL. Residual RAX under indirect rule 5.
        using Fn = std::uintptr_t (*)(void*, std::uint8_t);
        result = Slot<Fn>(bar->Component, 15)(bar->Component, 1);
    }
    bar->Active = 0;
    return result;
}
REIMPL_REPLACE(0x1402f8da0, leaf::Show_Command_Bar_Component_MG);

std::uintptr_t Set_Component_Text_And_Tidy_MG(std::int32_t index, void* text) {
    void* component = engine::ui::Named_Binding(index);
    if (component) {
        // BaseComponentClass slot 41: Text 140352250, TextButton 140351d50,
        // other components 14001fa90. Both text implementations read
        // (this, wstring*, byte alternate, byte force), never stack args.
        using Fn = std::uintptr_t (*)(void*, void*, std::uint8_t, std::uint8_t);
        Slot<Fn>(component, 41)(component, text, 1, 0);
    }
    using TidyResult = std::uintptr_t (*)(void*);
    return std::bit_cast<TidyResult>(&Tidy_WString_Member_Entry)(text);
}
REIMPL_REPLACE(0x140347c30, leaf::Set_Component_Text_And_Tidy_MG);

std::uintptr_t ButtonComponentClass_Notify_Changed_MG(void* self) {
    auto* button = static_cast<Button*>(self);
    if (!button->Owner) return 0;
    if (!(button->Owner->Flags & 0x10) || button->State != 3) return reinterpret_cast<std::uintptr_t>(button->Owner);
    ComponentRecord* record = button->Record;
    button->State = 1;
    if (!record) return 0;
    if (!record->Changed) return reinterpret_cast<std::uintptr_t>(record);
    // All four table targets listed above read only RCX at entry;
    // wrappers overwrite RDX before any use. Preserve residual RAX.
    return record->Changed(self);
}
REIMPL_REPLACE(0x1403551b0, leaf::ButtonComponentClass_Notify_Changed_MG);

std::uintptr_t Clear_Weather_Renderable_MG(void* self) {
    Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio()));
    using ClearResult = std::uintptr_t (*)(void*);
    const auto cleared = std::bit_cast<ClearResult>(&Clear_Five_Map_Groups_KR)(self);
    auto* weather = static_cast<Weather*>(self);
    if (!weather->Renderable) return cleared;
    // alRenderable slot 1, 1401f92c0: uint32 Release(this).
    using Fn = std::uint32_t (*)(void*);
    const auto result = Slot<Fn>(weather->Renderable, 1)(weather->Renderable);
    weather->Renderable = nullptr;
    return result;
}
REIMPL_REPLACE(0x14046a680, leaf::Clear_Weather_Renderable_MG);



void* Retain_XML_Loadable_MG(void* self, void* object) {
    static_cast<Reference*>(self)->Object = object;
    if (object) {
        auto* loadable = static_cast<XMLLoadable*>(object);
        void* references = &loadable->ReferenceVTable;
        // IXMLLoadableClass implementation's RefCountClass subobject +8,
        // slot 0 1401f92b0: uint32 AddRef(this).
        using Fn = std::uint32_t (*)(void*);
        Slot<Fn>(references, 0)(references);
    }
    return self;
}
REIMPL_REPLACE(0x140515e80, leaf::Retain_XML_Loadable_MG);

bool FleetLocomotorBehaviorClass_Has_Fleet_MG(void* self) {
    auto* locomotor = static_cast<Locomotor*>(self);
    // GameObjectClass slot 2 140395ac0: Get_Interface(this,int32).
    using Fn = void* (*)(void*, std::int32_t);
    void* fleet = Slot<Fn>(locomotor->Owner, 2)(locomotor->Owner, 4);
    return tiny::Get_Qword_Through_Second<0xc0, 0x50>(fleet, locomotor->Owner) != 0;
}
REIMPL_REPLACE(0x140569fe0, leaf::FleetLocomotorBehaviorClass_Has_Fleet_MG);

std::uintptr_t DrainLifeAbilityClass_Stop_If_Active_MG(void* self, void* owner) {
    const float duration = static_cast<DrainAbility*>(self)->Duration;
    if (duration == 0.0f) return 0; // NaN takes the active path, as UCOMISS/JP does.
    auto* state = static_cast<AbilityOwner*>(owner)->State;
    if (!state) return 0;
    if (state->Count <= 0) return reinterpret_cast<std::uintptr_t>(state);
    // DrainLifeAbilityClass slot 15 14071bcc0 calls 14048f1e0 with
    // unchanged R8D (reason=3); no XMM0 result. All exits return residual
    // RAX, so INDIRECT rule 5 uses uintptr_t rather than void.
    using Fn = std::uintptr_t (*)(void*, void*, std::int32_t);
    return Slot<Fn>(self, 15)(self, owner, 3);
}
REIMPL_REPLACE(0x14071b590, leaf::DrainLifeAbilityClass_Stop_If_Active_MG);
}
