#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/render/game_scene.hpp"
#include "game/application/background_cursor.hpp"
#include "game/modes/manager.hpp"
#include "game/events/factory.hpp"
#include "game/text/text_record.hpp"
#include "game/render/window_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/net/callbacks.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_chain.hpp"
#include "core/hook.hpp"
#include "leaf_api_oz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
using Word = std::uintptr_t;
template<class Fn> Fn Slot(void* object, std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// IRefCountClass / RefCountClass slots 0 and 1, implementations
// 1401f92b0 and 1401f92c0: uint32(this), no other parameters.
std::uint32_t AddRef(void* object) { return Slot<std::uint32_t(*)(void*)>(object,0)(object); }
std::uint32_t Release(void* object) { return Slot<std::uint32_t(*)(void*)>(object,1)(object); }
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
// Texture/effect binding records from 14014e540 and its caller 140427e20.
struct Binding { void* Texture; std::uint32_t Value; std::uint32_t Padding; void* Shader; };
FIELD(Binding,Texture,0); FIELD(Binding,Value,8); FIELD(Binding,Shader,0x10); static_assert(sizeof(Binding)==0x18);
// alD3dTransitionEffectAlphaFade, constructor 1401b20b0; target +20,
// alD3dEffectInstance (14013e0f0 -> 14018b120) +28.
struct Fade { void* VTable; std::uint8_t Pad08[8]; MultiLinkedListMember Links; void* Target; void* Effect; };
FIELD(Fade,VTable,0); FIELD(Fade,Links,0x10); FIELD(Fade,Target,0x20); FIELD(Fade,Effect,0x28);
// TextureRectClass (140260490), DrawTextClass (14025b330).
struct TextureRect { void* VTable; std::uint8_t Rest[0x88]; };
struct DrawText { void* VTable; };
static_assert(sizeof(TextureRect)==0x90);
struct Combo { std::uint8_t Base[0xf0]; TextureRect First,Second,Third; std::uint8_t Pad2a0[0x30]; DrawText Text; };
FIELD(Combo,First,0xf0); FIELD(Combo,Second,0x180); FIELD(Combo,Third,0x210); FIELD(Combo,Text,0x2d0);
// GUIGadgetVScrollbarClass constructor 1401ebd30 embeds TextureRectClass.
struct Scrollbar { std::uint8_t Base[0xc8]; TextureRect Track,Thumb; std::uint8_t Pad1e8[0x154]; float Start; std::uint8_t Pad340[4]; float End; };
FIELD(Scrollbar,Track,0xc8); FIELD(Scrollbar,Thumb,0x158); FIELD(Scrollbar,Start,0x33c); FIELD(Scrollbar,End,0x344);
// Timer/token counter, 14023c3a0: unsigned wrap before unsigned division.
struct Timer { std::uint32_t Remaining,Unused,Last,Rate; CRITICAL_SECTION Lock; };
FIELD(Timer,Remaining,0); FIELD(Timer,Last,8); FIELD(Timer,Rate,0xc); FIELD(Timer,Lock,0x10);
// 14023c5a0 teardown: callback lists and three Win32 critical sections.
struct CallbackOwner { std::uint8_t Base[8]; void* Source; std::uint8_t Lists[3][0x10]; std::uint8_t Pad40[0x38]; std::uint8_t Vector[0x18]; CRITICAL_SECTION First,Second,Third; };
FIELD(CallbackOwner,Source,8); FIELD(CallbackOwner,Lists,0x10); FIELD(CallbackOwner,Vector,0x78); FIELD(CallbackOwner,First,0x90); FIELD(CallbackOwner,Second,0xb8); FIELD(CallbackOwner,Third,0xe0);
// RadarMapClass texture at +d8, 140358b00/140359390 (1401427f0 texture factory).
struct Radar { std::uint8_t Pad[0xd8]; void* Texture; }; FIELD(Radar,Texture,0xd8);
// DrawRectClass constructor 14026c4e0 creates four FillRectClass via 140268200.
struct DrawRectangleLayout { std::uint8_t Pad[0x2c]; float Alpha; std::uint8_t Pad30[0x20]; void* Top; void* Left; void* Bottom; void* Right; };
FIELD(DrawRectangleLayout,Alpha,0x2c); FIELD(DrawRectangleLayout,Top,0x50); FIELD(DrawRectangleLayout,Left,0x58); FIELD(DrawRectangleLayout,Bottom,0x60); FIELD(DrawRectangleLayout,Right,0x68);
// Text rendering record (14026ccb0/14026d3c0), two TextureClass references (14026d3c0 -> 140271bb0).
struct TextRecord { void* MainTexture; void* ShadowTexture; std::uint8_t Pad10[0x10]; game_stl::WString Text; };
FIELD(TextRecord,MainTexture,0); FIELD(TextRecord,ShadowTexture,8); FIELD(TextRecord,Text,0x20);
struct Texture { void* VTable; std::uint32_t Count; std::uint8_t Pad0c[4]; void* Resource; std::int32_t Width,Height; };
FIELD(Texture,VTable,0); FIELD(Texture,Count,8); FIELD(Texture,Resource,0x10); FIELD(Texture,Width,0x18); FIELD(Texture,Height,0x1c);
// RtsSceneClass / CameraClass: same camera representation as SimpleSceneClass.
struct Camera { std::uint8_t Pad[0x40]; void* RenderCamera; }; FIELD(Camera,RenderCamera,0x40);
struct Scene { std::uint8_t Pad[0x10]; Camera* View; std::uint8_t Pad18[0x68]; void* RenderScene; };
FIELD(Scene,View,0x10); FIELD(Scene,RenderScene,0x80);
// DynamicVectorClass<DynamicVectorClass<string>>, 140325ea0.
struct NestedVector { void* VTable; void* Elements; std::uint32_t Count,CapacityFlags; };
FIELD(NestedVector,Elements,8); FIELD(NestedVector,Count,0x10); FIELD(NestedVector,CapacityFlags,0x14);
struct ArrayCookie { std::uint64_t Count; }; FIELD(ArrayCookie,Count,0);
// GameObjectClass Type +298 and Mode (object manager) +2b8, shared game_object.hpp.
struct ObjectType { std::uint8_t Pad[0x3e]; std::uint8_t First,Second,Third; };
FIELD(ObjectType,First,0x3e); FIELD(ObjectType,Second,0x3f); FIELD(ObjectType,Third,0x40);
struct ModeOwner { std::uint8_t Pad[0x20]; void* Mode; }; FIELD(ModeOwner,Mode,0x20);
struct ModeObject { std::uint8_t Pad[0x298]; ObjectType* Type; std::uint8_t Pad2a0[0x18]; ModeOwner* Owner; };
FIELD(ModeObject,Type,0x298); FIELD(ModeObject,Owner,0x2b8);
// Four slots precede the enabled/index pair; original accepts index 4 as well,
// thus interpreting that metadata qword as a fifth pointer. Preserve that quirk.
struct SelectionState { void* Objects[4]; std::uint8_t Active; std::uint8_t Pad21[3]; std::int32_t Index; };
FIELD(SelectionState,Objects,0); FIELD(SelectionState,Active,0x20); FIELD(SelectionState,Index,0x24);
union Selection { void* Objects[5]; SelectionState State; };
struct SelectionOwner { std::uint8_t Pad[0x2248]; Selection Items; void* Pending; };
FIELD(SelectionOwner,Items,0x2248); FIELD(SelectionOwner,Pending,0x2270);
struct FlagOwner { std::uint8_t Pad[0x48]; void* Object; }; FIELD(FlagOwner,Object,0x48);
struct Coordinator { void* VTable; std::uint8_t Pad08[0xa0]; std::int32_t Mode; };
FIELD(Coordinator,VTable,0); FIELD(Coordinator,Mode,0xa8);
// BaseEventFactoryClass registry, initialized by 140512930.
struct FactoryRegistry { void* VTable; void** Data; std::int32_t Count; }; FIELD(FactoryRegistry,Data,8); FIELD(FactoryRegistry,Count,0x10);
// TacticalCombatantDataPackClass::target at +8 and GameObjectClass linked object.
struct CombatData { std::uint8_t Pad[8]; void* Target; }; FIELD(CombatData,Target,8);
struct CombatObject { std::uint8_t Pad[0xf0]; CombatData* Data; std::uint8_t Padf8[0x1b8]; CombatObject* Linked; std::uint8_t Pad2b8[0x90]; std::int8_t Locomotor; };
FIELD(CombatObject,Data,0xf0); FIELD(CombatObject,Linked,0x2b0); FIELD(CombatObject,Locomotor,0x348);
struct CombatOwner { std::uint8_t Pad[0x28]; CombatObject* Object; }; FIELD(CombatOwner,Object,0x28);
// ActionDrivenHeroClashClass vector of ActionClass pointers and two timer dwords.
struct ActionRecord { void* Action; std::uint32_t Last,Interval; };
FIELD(ActionRecord,Action,0); static_assert(sizeof(ActionRecord)==0x10);
struct Clash { std::uint8_t Pad[0x18]; ActionRecord* First; ActionRecord* Last; };
FIELD(Clash,First,0x18); FIELD(Clash,Last,0x20);
#undef FIELD
}

namespace leaf {
void* Copy_Texture_Shader_Bindings_OZ(void*, void* begin, void* end, void* output) {
    auto* first=static_cast<Binding*>(begin); auto* last=static_cast<Binding*>(end); auto* out=static_cast<Binding*>(output);
    while(first!=last) {
        out->Texture=first->Texture;
        if(out->Texture) AddRef(out->Texture);
        out->Value=first->Value;
        out->Shader=first->Shader;
        if(out->Shader) AddRef(out->Shader);
        ++first; ++out;
    }
    return out;
}
REIMPL_REPLACE(0x14014ec50,leaf::Copy_Texture_Shader_Bindings_OZ);
std::uint32_t Update_Hardware_Cursor_OZ() {
    if(!engine::application::Desktop_Cursor_Allowed())return 0;
    if(*engine::graphics::Display_Field<std::uint8_t,0x91>() && *engine::graphics::Device_Field<IDirect3DDevice9*>()) {
        CURSORINFO cursor; cursor.cbSize=0x18; cursor.flags=0;
        POINT point;
        if((*reimpl::at<BOOL(WINAPI*)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&cursor)) point=cursor.ptScreenPos;
        else point={0,0};
        if(!*engine::graphics::Windowed_Field<std::uint8_t>()) (*reimpl::at<BOOL(WINAPI*)(HWND,LPPOINT)>(reimpl::Import::USER32_ScreenToClient))(*engine::graphics::Window_Main_Field<HWND,0x0>(),&point);
        // IDirect3DDevice9 slot 11 = SetCursorPosition (void, x, y, flags).
        (*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetCursorPosition(point.x,point.y,0);
    }
    return 0;
}
REIMPL_REPLACE(0x140177540,leaf::Update_Hardware_Cursor_OZ);
Word GUIGadgetComboboxClass_Set_Alpha_OZ(void* self,float alpha) {
    auto* combo=static_cast<Combo*>(self);
    // TextureRectClass slot 8 1401d14a0; DrawTextClass slot 8 14025bc50.
    // The latter forwards to the TextureRectClass setter; residual RAX retained.
    using Set=Word(*)(void*,float);
    Slot<Set>(&combo->First,8)(&combo->First,alpha);
    Slot<Set>(&combo->Second,8)(&combo->Second,alpha);
    Slot<Set>(&combo->Third,8)(&combo->Third,alpha);
    return Slot<Set>(&combo->Text,8)(&combo->Text,alpha);
}
REIMPL_REPLACE(0x1401e9800,leaf::GUIGadgetComboboxClass_Set_Alpha_OZ);
float GUIGadgetVScrollbarClass_Get_Fraction_OZ(void* self) {
    auto* bar=static_cast<Scrollbar*>(self);
    // TextureRectClass slots 15/17: 1401cec90/1401cec40, float(this).
    using Get=float(*)(void*);
    float difference=Slot<Get>(&bar->Track,15)(&bar->Track);
    difference-=Slot<Get>(&bar->Thumb,15)(&bar->Thumb);
    const float start=bar->Start;
    const float height=Slot<Get>(&bar->Track,17)(&bar->Track);
    difference-=start;
    const float fraction=difference/(bar->End-height);
    if(!(fraction>0.0f)) return 0.0f; // COMISS/JBE includes unordered.
    const float one=(1.0f);
    return fraction>=one ? one : fraction;
}
REIMPL_REPLACE(0x1401ec690,leaf::GUIGadgetVScrollbarClass_Get_Fraction_OZ);
// Native service/preferences: game/audio/controls.cpp.
// Native Miles file callbacks: game/audio/miles_files.cpp.
Word Shutdown_Symbols_OZ() {
    if(!*reimpl::at<std::uint8_t>(0x140b09390)) return 0;
    // 14023b830 loads DBGHELP's SymUnloadModule64 and SymCleanup into these
    // globals from the API-name table at 140a15660.
    using Process=HANDLE(WINAPI*)();
    using Unload=BOOL(WINAPI*)(HANDLE,DWORD64); using Cleanup=BOOL(WINAPI*)(HANDLE);
    if(*reimpl::at<Unload>(0x140b093d8)) {
        HANDLE process=(*reimpl::at<Process>(reimpl::Import::KERNEL32_GetCurrentProcess))();
        (*reimpl::at<Unload>(0x140b093d8))(process,0);
    }
    if(*reimpl::at<Cleanup>(0x140b093a0)) {
        HANDLE process=(*reimpl::at<Process>(reimpl::Import::KERNEL32_GetCurrentProcess))();
        (*reimpl::at<Cleanup>(0x140b093a0))(process);
    }
    // Original 14023b7b0 returns zero or FreeLibrary's eax; old public
    // declaration says void. Keep its actual machine return contract here.
    const auto result=reimpl::original<std::uint32_t(*)()>(0x14023b7b0)();
    *reimpl::at<std::uint8_t>(0x140b09390)=0;
    return result;
}
REIMPL_REPLACE(0x14023bb10,leaf::Shutdown_Symbols_OZ);


Word RadarMapClass_Set_Texture_OZ(void* self,void* texture) {
    auto* radar=static_cast<Radar*>(self);
    Word result=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if(result==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return result;
    if(radar->Texture!=texture) {
        if(radar->Texture) result=Release(radar->Texture);
        radar->Texture=texture;
        if(texture) result=AddRef(texture);
    }
    return result;
}
REIMPL_REPLACE(0x140269d50,leaf::RadarMapClass_Set_Texture_OZ);
Word DrawRectClass_Refresh_OZ(void* self) {
    auto* rect=static_cast<DrawRectangleLayout*>(self);
    // FillRectClass slot 9 = 14001fa90, no parameters beyond this, residual RAX.
    using Refresh=Word(*)(void*);
    void* child=rect->Top; Slot<Refresh>(child,9)(child);
    child=rect->Left; Slot<Refresh>(child,9)(child);
    child=rect->Bottom; Slot<Refresh>(child,9)(child);
    child=rect->Right; return Slot<Refresh>(child,9)(child);
}
REIMPL_REPLACE(0x14026c7e0,leaf::DrawRectClass_Refresh_OZ);
Word DrawRectClass_Set_Alpha_OZ(void* self,float alpha) {
    auto* rect=static_cast<DrawRectangleLayout*>(self); rect->Alpha=alpha;
    // FillRectClass slot 8 = 1401d14a0, this,float; retains residual RAX.
    using Set=Word(*)(void*,float);
    void* child=rect->Top; Slot<Set>(child,8)(child,alpha);
    child=rect->Left; Slot<Set>(child,8)(child,alpha);
    child=rect->Bottom; Slot<Set>(child,8)(child,alpha);
    child=rect->Right; return Slot<Set>(child,8)(child,alpha);
}
REIMPL_REPLACE(0x14026ca00,leaf::DrawRectClass_Set_Alpha_OZ);
Word Destroy_Text_Record_OZ(void* self) {
    return engine::text::Destroy_Text_Record(self);
}
REIMPL_REPLACE(0x14026cf20,leaf::Destroy_Text_Record_OZ);
Word RtsSceneClass_Set_Camera_OZ(void* self,void* input) {
    auto* scene=static_cast<Scene*>(self); auto* camera=static_cast<Camera*>(input);
    engine::graphics::Replace_Game_Scene_Owner(self,camera);
    // alScene/alSimpleScene slot 18, 14019a5c0: this, alCamera*, residual RAX.
    void* target=scene->RenderScene;
    return Slot<Word(*)(void*,void*)>(target,18)(target,camera ? camera->RenderCamera : nullptr);
}
REIMPL_REPLACE(0x140276930,leaf::RtsSceneClass_Set_Camera_OZ);

Word GameObjectClass_Get_Render_Scene_OZ(void* self) {
    auto* object=static_cast<ModeObject*>(self); auto* type=object->Type;
    if(!type) return 0;
    std::size_t slot=32;
    if(type->First) slot=33; else if(type->Second) slot=34; else if(type->Third) slot=35;
    // GameModeClass slots 32..35: Land/Space/Galactic 1403b81a0,
    // 1404b2070, 1403b8190, 1404b2050 and zero stub 14017d070: pointer(this).
    void* mode=object->Owner->Mode;
    return Slot<Word(*)(void*)>(mode,slot)(mode);
}
REIMPL_REPLACE(0x140397680,leaf::GameObjectClass_Get_Render_Scene_OZ);
Word Remove_Pending_Selection_OZ(void* self) {
    auto* owner=static_cast<SelectionOwner*>(self);
    if(!owner->Items.State.Active || static_cast<std::uint32_t>(owner->Items.State.Index)>4) return 0;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return 0;
    // GameModeClass slot 28, 14017d070/14018ceb0/14018cec0: int(this).
    const auto kind=Slot<std::uint32_t(*)(void*)>(mode,28)(mode);
    if(kind) return kind;
    // GameModeClass slot 32 above; SceneClass slot 6 = 140267c10: this,object.
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    Slot<Word(*)(void*,void*)>(scene,6)(scene,owner->Items.Objects[owner->Items.State.Index]);
    Set_Flag_Pair(owner->Items.Objects[owner->Items.State.Index],1);
    void* selected=owner->Items.Objects[owner->Items.State.Index];
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(selected)),0);
    // 140264670's original RAX is the object's +48 field, despite its old
    // recovered void declaration. Preserve it explicitly after the call.
    void* result=static_cast<FlagOwner*>(selected)->Object;
    owner->Items.State.Active=0; owner->Pending=nullptr;
    return reinterpret_cast<Word>(result);
}
REIMPL_REPLACE(0x1403dd680,leaf::Remove_Pending_Selection_OZ);
Word LandMovementCoordinatorClass_Run_OZ(void* self) {
    auto* coordinator=static_cast<Coordinator*>(self);
    // Slots 10/11/12: 14001fa90 (no-op, residual RAX), 1404f80c0,
    // 14043e5b0. Both work slots read only this and return success in AL.
    Word result=Slot<Word(*)(void*)>(self,10)(self);
    for(;;) {
        if(coordinator->Mode==0) result=Slot<Word(*)(void*)>(self,11)(self);
        else if(coordinator->Mode==1) result=Slot<Word(*)(void*)>(self,12)(self);
        else return result;
        if(static_cast<std::uint8_t>(result)) return result;
    }
}
REIMPL_REPLACE(0x1404f8080,leaf::LandMovementCoordinatorClass_Run_OZ);
void* Create_Event_By_Type_OZ(void*,std::int32_t type) { return events::Create_Event(type); }
REIMPL_REPLACE(0x140512b50,leaf::Create_Event_By_Type_OZ);
void* Get_Combat_Target_OZ(void* self) {
    auto* object=static_cast<CombatOwner*>(self)->Object;
    if(!object || !object->Data) return nullptr;
    if(object->Data->Target) return object->Data->Target;
    object=object->Linked;
    if(!object || object->Locomotor==-1) return nullptr;
    // GameObjectClass slot 2 = 140395ac0, this,int behavior id -> pointer.
    void* locomotor=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,1);
    if(!locomotor) return nullptr;
    // LocomotorBehaviorClass slot 70: 14013b7d0 / LandTeamContainer
    // 14017dc70 (all other locomotor subclasses also 14013b7d0): bool(this).
    if(!Slot<bool(*)(void*)>(locomotor,70)(locomotor)) return nullptr;
    return object->Data ? object->Data->Target : nullptr;
}
REIMPL_REPLACE(0x14054c190,leaf::Get_Combat_Target_OZ);
void* ActionDrivenHeroClashClass_Clear_Actions_OZ(void* self) {
    auto* clash=static_cast<Clash*>(self); auto* record=clash->First;
    if(record==clash->Last) { clash->Last=record; return nullptr; }
    do {
        if(record->Action) {
            // ActionClass slot 9: Move 1405ea820, Attack 14071ec30,
            // SpecialAbility 14017dc70. Only this; return success in AL.
            Slot<Word(*)(void*)>(record->Action,9)(record->Action);
            void* action=record->Action;
            // ActionClass slot 0, e.g. 1405e9bb0: deleting destructor(this,flags).
            if(action) Slot<void*(*)(void*,std::uint32_t)>(action,0)(action,1);
            record->Action=nullptr;
        }
        ++record;
    } while(record!=clash->Last);
    clash->Last=clash->First;
    return clash->First;
}
REIMPL_REPLACE(0x1406aae00,leaf::ActionDrivenHeroClashClass_Clear_Actions_OZ);
}
