#include "game/modes/waypoint_tracking.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_context.hpp"
#include "game/render/draw_text.hpp"
// Indirect-call recovery group pe. See REPORT.txt for disassembly evidence.
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <xmmintrin.h>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<F* const*>(object))[slot];
}
using RefFn=std::uint32_t(*)(void*);
// RefCountClass slots 0/1: 1401f92b0/1401f92c0. LuaVar derives from it.
std::uint32_t Release(void* object) { return Slot<RefFn>(object,1)(object); }
std::uint32_t AddRef(void* object) { return Slot<RefFn>(object,0)(object); }
// MainThreadClass registry, 140014faa..140015034; DynamicVectorClass<Record16>.
struct ThreadRecord { const char* Name; std::uint32_t Id; };
FIELD(ThreadRecord,Name,0); FIELD(ThreadRecord,Id,8); static_assert(sizeof(ThreadRecord)==16);
struct ThreadTable { void* VTable; ThreadRecord* Records; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(ThreadTable,Records,8); FIELD(ThreadTable,Count,0x10); FIELD(ThreadTable,CapacityFlags,0x14);
// CSteamAPIContext +20 is ISteamMatchmaking; ISteamMatchmaking009 slot 13
// is CreateLobby(ELobbyType,int), returning SteamAPICall_t (uint64).
struct SteamContext { std::uint8_t Pad[0x20]; void* Matchmaking; };
FIELD(SteamContext,Matchmaking,0x20);
struct CallResult { std::uint8_t Pad[0x10]; std::uint64_t Handle; void* Owner; void* Callback; };
FIELD(CallResult,Handle,0x10); FIELD(CallResult,Owner,0x18); FIELD(CallResult,Callback,0x20);
struct LobbyOwner { std::uint8_t Pad[0xe8]; CallResult Result; };
FIELD(LobbyOwner,Result,0xe8);
// alEmitter constructor 14013b820 and alParticleGroup::Get_Current 140172d30.
struct Emitter { std::uint8_t Pad[0xc8]; void* CurrentParticle; void* Group; };
FIELD(Emitter,CurrentParticle,0xc8); FIELD(Emitter,Group,0xd0);
// alD3dEffectInstance and alD3dEffectParamInterface; constructors 14018c050,
// 14018c390, 14018c530, 14018c6d0 establish the parameter subclasses.
struct Parameter { void* VTable; void* Handle; std::uint32_t Hash; std::uint8_t Pad[4]; void* Texture; };
FIELD(Parameter,VTable,0); FIELD(Parameter,Handle,8); FIELD(Parameter,Hash,0x10); FIELD(Parameter,Texture,0x18);
struct Effect { std::uint8_t Pad[0x68]; void* D3dEffect; };
FIELD(Effect,D3dEffect,0x68);
struct Instance { std::uint8_t Pad[0x30]; Effect* Source; Parameter** Parameters; };
FIELD(Instance,Source,0x30); FIELD(Instance,Parameters,0x38);
// D3DXPARAMETER_DESC occupies the entire 0x40-byte local at rsp+20 in
// 14018b770 (next local: saved registers above rsp+60).
struct ParameterDesc { const char* Name; std::uint8_t Rest[0x38]; };
FIELD(ParameterDesc,Name,0); static_assert(sizeof(ParameterDesc)==0x40);
// alD3dTransitionEffectLinearWipe, constructor 1401b1b10.
struct Wipe { std::uint8_t Pad[0x38]; void* Gradient; void* EffectInstance; };
FIELD(Wipe,Gradient,0x38); FIELD(Wipe,EffectInstance,0x40);
// DrawTextClass 14025b070, TextureRectClass 14025ff10, RefCountClass +40.
struct Color { std::uint32_t Channels[4]; };
static_assert(sizeof(Color)==16); FIELD(Color,Channels,0);
struct DrawTextLayout { void* VTable; std::uint8_t Pad08[0x38]; void* RefVTable; std::uint8_t Pad48[8]; std::uint8_t Text[0x50]; Color Primary; Color Secondary; void* Rectangle; };
FIELD(DrawTextLayout,VTable,0); FIELD(DrawTextLayout,RefVTable,0x40); FIELD(DrawTextLayout,Text,0x50); FIELD(DrawTextLayout,Primary,0xa0); FIELD(DrawTextLayout,Secondary,0xb0); FIELD(DrawTextLayout,Rectangle,0xc0);
// DrawRectClass 14026c4e0 constructs four FillRectClass children.
struct DrawRect { std::uint8_t Pad00[8]; Color Tint; std::uint8_t Pad18[0x38]; void* Children[4]; };
FIELD(DrawRect,Tint,8); FIELD(DrawRect,Children,0x50);
// Preview scene owner, also used by recovered 140271a10.
struct Preview { void* Scene; void* Camera; void* Model; };
FIELD(Preview,Scene,0); FIELD(Preview,Camera,8); FIELD(Preview,Model,0x10);
// Mode manager 14028a7a0 / 14028aa00; +18 is the object registry.
struct ModeEntry { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(ModeEntry,Registry,0x18);
struct ModeOwner { std::uint8_t Pad[0x38]; game::GameModeClass* Mode; std::uint8_t Pad40[0x1a8]; std::uint32_t LastTick; std::uint32_t Elapsed; };
FIELD(ModeOwner,Mode,0x38); FIELD(ModeOwner,LastTick,0x1e8); FIELD(ModeOwner,Elapsed,0x1ec);
struct RegistryOwner { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(RegistryOwner,Registry,0x18);
struct PlayerOwner { std::uint8_t Pad[0x20]; game::GameModeClass* Mode; };
FIELD(PlayerOwner,Mode,0x20);
// GameObjectClass: garrison data at +210, interface discriminator +383.
struct GarrisonData { std::uint8_t Pad[8]; std::uint32_t Count; };
FIELD(GarrisonData,Count,8);
struct GarrisonObject { std::uint8_t Pad[0x210]; GarrisonData* Data; std::uint8_t Pad218[0x16b]; std::uint8_t InterfaceIndex; };
FIELD(GarrisonObject,Data,0x210); FIELD(GarrisonObject,InterfaceIndex,0x383);
struct ProjectileData { std::uint8_t Pad[0x48]; void* RenderObject; };
FIELD(ProjectileData,RenderObject,0x48);
struct ProjectileObject { std::uint8_t Pad[0xe8]; ProjectileData* Data; };
FIELD(ProjectileObject,Data,0xe8);
// LuaVar smart-pointer tuple, loader 14057c8d0 invokes LuaVar_Load 14024ab30
// on all four pointers; the fifth field is a byte flag.
// Waypoint holder initialized by 140428580 / 1404289a0. The scene
// comes from GameModeClass slot 32 in 14003e9e0.
struct WaypointHolder { void* Line; void* Scene; void* Model; };
FIELD(WaypointHolder,Line,0); FIELD(WaypointHolder,Scene,8); FIELD(WaypointHolder,Model,0x10);
struct GalacticScenes { std::uint8_t Pad[0x320]; void* Scenes[4]; };
FIELD(GalacticScenes,Scenes,0x320);
struct Company { std::uint8_t Pad[0x40]; void* Member; };
FIELD(Company,Member,0x40);
struct LuaTuple { void* Values[4]; std::uint8_t Flag; std::uint8_t Pad[7]; };
FIELD(LuaTuple,Values,0); FIELD(LuaTuple,Flag,0x20); static_assert(sizeof(LuaTuple)==0x28);
}
namespace leaf {

void Register_Public_Lobby_PE(void* self) {
    auto* context=engine::steam::Context_Call<SteamContext*(*)(void*)>();
    void* matchmaking=context->Matchmaking;
    const auto handle=Slot<std::uint64_t(*)(void*,std::int32_t,std::int32_t)>(matchmaking,13)(matchmaking,2,18);
    if(!handle) return;
    auto* result=&static_cast<LobbyOwner*>(self)->Result;
    if(result->Handle) engine::steam::Callbacks().Unregister_Result(result,result->Handle);
    result->Handle=handle; result->Callback=reimpl::at<void>(0x140072b60); result->Owner=self;
    engine::steam::Callbacks().Register_Result(result,handle);
}
REIMPL_REPLACE(0x14006d140,leaf::Register_Public_Lobby_PE);
bool alEmitter_Clear_PE(void* self) {
    auto* emitter=static_cast<Emitter*>(self);
    // alParticle (from alParticleGroup's current particle), RefCountClass slot 1.
    if(emitter->CurrentParticle) { Release(emitter->CurrentParticle); emitter->CurrentParticle=nullptr; }
    return alParticleGroup_Clear_PA(emitter->Group,0);
}
REIMPL_REPLACE(0x14013c6c0,leaf::alEmitter_Clear_PE);
std::uint32_t alD3dEffectInstance_Get_Parameter_Type_PE(void* self,std::int32_t index) {
    Refresh_Effect_Parameters_PA(self);
    auto* parameter=static_cast<Instance*>(self)->Parameters[index];
    // alD3dEffectParamInterface slot 2: 14017d070, 14018cea0..14018cee0;
    // all six concrete implementations return a dword and read only this.
    return Slot<std::uint32_t(*)(void*)>(parameter,2)(parameter);
}
REIMPL_REPLACE(0x14018b730,leaf::alD3dEffectInstance_Get_Parameter_Type_PE);
const char* alD3dEffectInstance_Get_Parameter_Name_PE(void* self,std::int32_t index) {
    Refresh_Effect_Parameters_PA(self); auto* instance=static_cast<Instance*>(self);
    auto* handle=instance->Parameters[index]->Handle; if(!handle) return nullptr;
    ParameterDesc description;
    auto* effect=instance->Source->D3dEffect;
    // ID3DXEffect / ID3DXBaseEffect slot 4: GetParameterDesc(handle,desc).
    Slot<std::int32_t(*)(void*,void*,ParameterDesc*)>(effect,4)(effect,handle,&description);
    return description.Name;
}
REIMPL_REPLACE(0x14018b770,leaf::alD3dEffectInstance_Get_Parameter_Name_PE);
// alD3dEffectParamInterface slot 4: 14018cf00/10/20/40 read (this,data).
// Texture implementation 14018cf60 also takes (this,data). Integer/pointer
// results pass through RAX per CODEX_INDIRECT rule 5.
std::uintptr_t alD3dEffectInstance_Set_Float_PE(void* self,std::int32_t index,float value) {
    Refresh_Effect_Parameters_PA(self); auto* p=static_cast<Instance*>(self)->Parameters[index];
    return Slot<std::uintptr_t(*)(void*,const void*)>(p,4)(p,&value);
}
REIMPL_REPLACE(0x14018b840,leaf::alD3dEffectInstance_Set_Float_PE);
std::uintptr_t alD3dEffectInstance_Set_Vector2_PE(void* self,std::int32_t index,const void* value) {
    Refresh_Effect_Parameters_PA(self); auto* p=static_cast<Instance*>(self)->Parameters[index];
    return Slot<std::uintptr_t(*)(void*,const void*)>(p,4)(p,value);
}
REIMPL_REPLACE(0x14018b880,leaf::alD3dEffectInstance_Set_Vector2_PE);
std::uintptr_t alD3dEffectInstance_Set_Vector3_PE(void* self,std::int32_t index,const void* value) {
    Refresh_Effect_Parameters_PA(self); auto* p=static_cast<Instance*>(self)->Parameters[index];
    return Slot<std::uintptr_t(*)(void*,const void*)>(p,4)(p,value);
}
REIMPL_REPLACE(0x14018b8d0,leaf::alD3dEffectInstance_Set_Vector3_PE);
std::uintptr_t alD3dEffectInstance_Set_Vector4_PE(void* self,std::int32_t index,const void* value) {
    Refresh_Effect_Parameters_PA(self); auto* p=static_cast<Instance*>(self)->Parameters[index];
    return Slot<std::uintptr_t(*)(void*,const void*)>(p,4)(p,value);
}
REIMPL_REPLACE(0x14018b920,leaf::alD3dEffectInstance_Set_Vector4_PE);
std::uintptr_t alD3dEffectInstance_Set_Int_PE(void* self,std::int32_t index,const void* value) {
    Refresh_Effect_Parameters_PA(self); auto* p=static_cast<Instance*>(self)->Parameters[index];
    return Slot<std::uintptr_t(*)(void*,const void*)>(p,4)(p,value);
}
REIMPL_REPLACE(0x14018b970,leaf::alD3dEffectInstance_Set_Int_PE);
std::uintptr_t alD3dEffectInstance_Set_Texture_PE(void* self,std::int32_t index,void* texture) {
    Refresh_Effect_Parameters_PA(self); auto* first=static_cast<Instance*>(self)->Parameters;
    auto* parameter=first[index]; auto* old=parameter->Texture;
    auto result=reinterpret_cast<std::uintptr_t>(first);
    // alTexture slots 1/0, 1401f92c0 / 1401f92b0.
    if(old!=texture) {
        if(old) result=Release(old);
        parameter->Texture=texture;
        if(texture) result=AddRef(texture);
    }
    return result;
}
REIMPL_REPLACE(0x14018b9c0,leaf::alD3dEffectInstance_Set_Texture_PE);
bool DrawTextClass_Destroy_PE(void* self) {
    return engine::graphics::Destroy_Draw_Text(self);
}
REIMPL_REPLACE(0x14025b390,leaf::DrawTextClass_Destroy_PE);
void* DrawTextClass_Delete_PE(void* self,std::uint32_t flags) {
    return engine::graphics::Delete_Draw_Text(self,flags);
}
REIMPL_REPLACE(0x14025b4e0,leaf::DrawTextClass_Delete_PE);
std::uintptr_t DrawRectClass_Set_Tint_PE(void* self,const void* color) {
    auto* rect=static_cast<DrawRect*>(self); std::memcpy(&rect->Tint,color,sizeof(Color));
    // FillRectClass slot 5, 14026f7d0: this,Color3/4*. Last RAX passes through.
    using Fn=std::uintptr_t(*)(void*,const Color*);
    Slot<Fn>(rect->Children[0],5)(rect->Children[0],&rect->Tint);
    Slot<Fn>(rect->Children[1],5)(rect->Children[1],&rect->Tint);
    Slot<Fn>(rect->Children[2],5)(rect->Children[2],&rect->Tint);
    return Slot<Fn>(rect->Children[3],5)(rect->Children[3],&rect->Tint);
}
REIMPL_REPLACE(0x14026c9a0,leaf::DrawRectClass_Set_Tint_PE);
std::uintptr_t Destroy_Preview_Scene_PE(void* self) {
    Clear_Preview_Scene_PC(self); auto* preview=static_cast<Preview*>(self);
    // SceneClass, CameraClass, ModelClass slot 1: RefCountClass::Release.
    std::uintptr_t result=0;
    if(preview->Model) result=Release(preview->Model);
    if(preview->Camera) result=Release(preview->Camera);
    if(preview->Scene) return Release(preview->Scene);
    return result;
}
REIMPL_REPLACE(0x140271360,leaf::Destroy_Preview_Scene_PE);


std::uintptr_t Update_Mode_Elapsed_PE(void* self,float delta) {
    auto* owner=static_cast<ModeOwner*>(self); if(!owner->Mode) return 0;
    // GameModeClass slot 23: 1404b2c00/1403bad20/1404d9110, (this,float).
    Slot<std::uintptr_t(*)(void*,float)>(owner->Mode,23)(owner->Mode,delta);
    auto kind=static_cast<std::int32_t>(owner->Mode->Get_Sub_Mode_Type());
    if(kind!=1) { kind=static_cast<std::int32_t>(owner->Mode->Get_Sub_Mode_Type()); if(kind!=2) return static_cast<std::uint32_t>(kind); }
    if(!(delta>0.0f)) return static_cast<std::uint32_t>(kind);
    const auto now=engine::timing::Clock_Ticks();
    owner->Elapsed+=now-owner->LastTick; owner->LastTick=now; return now;
}
REIMPL_REPLACE(0x14028c580,leaf::Update_Mode_Elapsed_PE);
bool Has_Population_Headroom_PE(void* self,std::int32_t player,void* adjustment) {
    float amount;
    if(adjustment) {
        const auto kind=static_cast<std::int32_t>(static_cast<PlayerOwner*>(self)->Mode->Get_Sub_Mode_Type());
        amount=static_cast<float>(Field_Pair_By_Index(adjustment,kind));
    } else amount=(0x1p+0f);
    const auto limit=Player_Population_Limit_PB(self,player);
    const auto used=Rounded_Group_Float_Sum_JL(self,player);
    amount+=(0x1p-1f);
    const auto required=_mm_cvtt_ss2si(_mm_set_ss(amount));
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(limit)-static_cast<std::uint32_t>(used))>=required;
}
REIMPL_REPLACE(0x1402b03e0,leaf::Has_Population_Headroom_PE);
std::uintptr_t GameObjectClass_Disconnect_Garrison_PE(void* self) {
    auto* object=static_cast<GarrisonObject*>(self);
    if(!object->Data) return 0;
    if(!object->Data->Count || object->InterfaceIndex==0xff) return reinterpret_cast<std::uintptr_t>(object->Data);
    // GameObjectClass / IRootClass slot 2: Get_Interface(int32), interface 0x51.
    auto* behavior=Slot<void*(*)(void*,std::int32_t)>(self,2)(self,0x51);
    return Disconnect_Garrison_Target_PB(behavior);
}
REIMPL_REPLACE(0x14038f770,leaf::GameObjectClass_Disconnect_Garrison_PE);
std::uintptr_t ProjectileBehaviorClass_Remove_Render_Object_PE(void*,void* object) {
    auto* data=static_cast<ProjectileObject*>(object)->Data; if(!data->RenderObject) return 0;
    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
    // SceneClass slot 15: SimpleSceneClass 1401cec50 / RtsSceneClass
    // 1402734b0 return alScene*. alSimpleScene slot 22: 1401b3540,
    // (this,alRenderable*), residual integer RAX (rule 5).
    auto* renderScene=Slot<void*(*)(void*)>(scene,15)(scene);
    auto result=Slot<std::uintptr_t(*)(void*,void*)>(renderScene,22)(renderScene,data->RenderObject);
    if(data->RenderObject) { result=Release(data->RenderObject); data->RenderObject=nullptr; }
    return result;
}
REIMPL_REPLACE(0x1404d0160,leaf::ProjectileBehaviorClass_Remove_Render_Object_PE);
std::uintptr_t Destroy_Lua_Tuples_PE(void* begin,void* end) {
    auto* current=static_cast<LuaTuple*>(begin); auto* last=static_cast<LuaTuple*>(end);
    if(current==last) return 0;
    do {
        if(current->Values[3]) Release(current->Values[3]);
        if(current->Values[2]) Release(current->Values[2]);
        if(current->Values[1]) Release(current->Values[1]);
        if(current->Values[0]) Release(current->Values[0]);
        ++current;
    } while(current!=last);
    return reinterpret_cast<std::uintptr_t>(current);
}
REIMPL_REPLACE(0x14056cf40,leaf::Destroy_Lua_Tuples_PE);
std::uintptr_t GalacticModeClass_Set_Camera_PE(void* self,void* camera) {
    if(!camera) return 0;
    statics::Assign_Member_Reference<0x90>(static_cast<std::uint8_t*>(self),camera);
    auto* scenes=static_cast<GalacticScenes*>(self);
    // 1404b1d60 constructs RtsSceneClass at +320 (140272100) and
    // SimpleSceneClass at +328/+330/+338 (140266940). Slot 8 is
    // Set_Camera: 140276930 / 140267f50, both (this,CameraClass*).
    using Fn=std::uintptr_t(*)(void*,void*);
    Slot<Fn>(scenes->Scenes[0],8)(scenes->Scenes[0],camera);
    Slot<Fn>(scenes->Scenes[1],8)(scenes->Scenes[1],camera);
    Slot<Fn>(scenes->Scenes[2],8)(scenes->Scenes[2],camera);
    return Slot<Fn>(scenes->Scenes[3],8)(scenes->Scenes[3],camera);
}
REIMPL_REPLACE(0x1404b32e0,leaf::GalacticModeClass_Set_Camera_PE);
std::uint32_t CompanyCombatantClass_Clear_Member_PE(void* self) {
    auto* company=static_cast<Company*>(self); if(!company->Member) return 0;
    // IRootClass slot 2 = Get_Interface(int32). Interface 19 is
    // ICombatantBehaviorClass, as in 1406cbbf0 and 140638960.
    auto* combatant=Slot<void*(*)(void*,std::int32_t)>(company->Member,2)(company->Member,19);
    if(combatant) {
        AddRef(combatant);
        // CombatantBehaviorClass slot 37: 140638bc0; BaseCombatantClass
        // 1406cb920, SquadronCombatantClass 1406cbbf0, and this function.
        // All read only this and have no floating-point return. The RAX
        // result is discarded; slots 0/1 return uint32 (RootClass).
        Slot<std::uintptr_t(*)(void*)>(combatant,37)(combatant);
        company->Member=nullptr;
        return Release(combatant);
    }
    company->Member=nullptr; return 0;
}
REIMPL_REPLACE(0x1406cc0e0,leaf::CompanyCombatantClass_Clear_Member_PE);
std::uintptr_t Destroy_Waypoint_Holder_PE(void* self) {return engine::modes::tracking::Destroy_Holder(self);}
REIMPL_REPLACE(0x140428680,leaf::Destroy_Waypoint_Holder_PE);
} // namespace leaf
