#include "game/lua/script/target_wrapper.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/render/ref_count.hpp"
#include "game/ui/component_tables.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/modes/manager.hpp"
#include "game/events/publication.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_context.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/text/mutable_text.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/effect_cache.hpp"
#include "game/render/effect_state_manager.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/device_state.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/net/packet_pool.hpp"
// Indirect-call recovery group ps. Descriptive names are original-name unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_ps.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/collision/collision_common.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
namespace {
using Word=std::uintptr_t;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t n) { return (*reinterpret_cast<F* const*>(p))[n]; }
template<class F> F Import(reimpl::Import va) { return *reimpl::at<F>(va); }
// RefCountClass primary slots 0/1, 1401f92b0/1401f92c0: uint32(this).
// LuaScriptClass and AI target-location subclasses use this same primary base.
std::uint32_t Add(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
// Steam context initialized by 14006afa0: MatchMaking009 at +20, UGC009 at +70.
struct SteamContext { std::uint8_t Gap[0x20]; void* Matchmaking; std::uint8_t Gap28[0x48]; void* UGC; };
FIELD(SteamContext,Matchmaking,0x20); FIELD(SteamContext,UGC,0x70);
struct CallResult { std::uint8_t Gap[0x10]; std::uint64_t Handle; void* Owner; void* Callback; };
FIELD(CallResult,Handle,0x10); FIELD(CallResult,Owner,0x18); FIELD(CallResult,Callback,0x20);
struct SteamLobby { std::uint8_t Gap[0xc0]; CallResult LobbyResult; std::uint8_t Gape8[0x50]; CallResult UGCResult; std::uint8_t Gap160[0x1c8]; void* First; void* Last; std::uint8_t Gap338[0x10]; std::uint8_t Pending; };
FIELD(SteamLobby,LobbyResult,0xc0); FIELD(SteamLobby,UGCResult,0x138); FIELD(SteamLobby,First,0x328); FIELD(SteamLobby,Last,0x330); FIELD(SteamLobby,Pending,0x348);
SteamContext* Steam() { return engine::steam::Context_Call<SteamContext*(*)(void*)>(); }

// alD3dTexture base; 18d9e0/199310 return IDirect3DTexture9/CubeTexture9.
struct TextureSource { std::uint8_t Gap[0x38]; void* Texture; std::uint8_t Gap40[0xc]; std::int32_t Kind; };
FIELD(TextureSource,Texture,0x38); FIELD(TextureSource,Kind,0x4c);
// alD3dDepthBuffer 1989b0: native IDirect3DSurface9 at +38.
struct DepthBuffer { std::uint8_t Gap[0x38]; IDirect3DSurface9* Surface; std::uint8_t Gap40[8]; std::int32_t Absolute,Width,Height; float ScaleX,ScaleY; D3DFORMAT Format; };
FIELD(DepthBuffer,Surface,0x38); FIELD(DepthBuffer,Absolute,0x48); FIELD(DepthBuffer,Width,0x4c); FIELD(DepthBuffer,Height,0x50); FIELD(DepthBuffer,ScaleX,0x54); FIELD(DepthBuffer,ScaleY,0x58); FIELD(DepthBuffer,Format,0x5c);
// Water-effect draw state: effect instance +60, texture indices +6c/+70.
struct WaterEffect { std::uint8_t Gap[0x60]; void* Effect; std::uint8_t Gap68[4]; std::int32_t FirstTexture,SecondTexture; };
FIELD(WaterEffect,Effect,0x60); FIELD(WaterEffect,FirstTexture,0x6c); FIELD(WaterEffect,SecondTexture,0x70);
// RTTI alD3dTransitionEffectLinearWipe, primary/secondary tables 81dc28/81dc68.
struct Wipe { void* Vtable; std::uint32_t References; std::uint8_t Gap0c[4]; void* MemberVtable; void* Link; float DirectionX,DirectionY,Progress; std::uint32_t State; void* FirstTexture; void* SecondTexture; void* Effect; std::int32_t PreviousScene,WipeFraction,ParameterA,ParameterB; };
FIELD(Wipe,Vtable,0); FIELD(Wipe,References,8); FIELD(Wipe,MemberVtable,0x10); FIELD(Wipe,Link,0x18); FIELD(Wipe,DirectionX,0x20); FIELD(Wipe,DirectionY,0x24); FIELD(Wipe,Progress,0x28); FIELD(Wipe,State,0x2c); FIELD(Wipe,FirstTexture,0x30); FIELD(Wipe,SecondTexture,0x38); FIELD(Wipe,Effect,0x40); FIELD(Wipe,PreviousScene,0x48); FIELD(Wipe,WipeFraction,0x4c); FIELD(Wipe,ParameterA,0x50); FIELD(Wipe,ParameterB,0x54);
// Cursor manager fields selected by 262af0.
struct Cursor { std::uint8_t Initialized; std::uint8_t Gap01[0x10a7]; std::int32_t Index; std::uint8_t Gap10ac[0xe]; std::uint8_t Hardware,Software,Requested,Deferred; };
FIELD(Cursor,Initialized,0); FIELD(Cursor,Index,0x10a8); FIELD(Cursor,Hardware,0x10ba); FIELD(Cursor,Software,0x10bb); FIELD(Cursor,Requested,0x10bc); FIELD(Cursor,Deferred,0x10bd);
// DrawPrimitiveClass blend mode; slots 6/7 return color records.
struct Primitive { std::uint8_t Gap[0x18]; std::int32_t Blend; };
FIELD(Primitive,Blend,0x18);
// LuaScriptWrapper / AITargetLocationWrapper reference and associated key.
struct Wrapper { std::uint8_t Gap[0x38]; void* Object; void* Key; };
FIELD(Wrapper,Object,0x38); FIELD(Wrapper,Key,0x40);
struct WrapperEntry { void* Object; void* Key; void* WrapperObject; };
FIELD(WrapperEntry,Object,0); FIELD(WrapperEntry,Key,8); FIELD(WrapperEntry,WrapperObject,0x10); static_assert(sizeof(WrapperEntry)==0x18);
Word RegisterWrapper(void* self) {
    auto* s=static_cast<Wrapper*>(self); void* object=s->Object;
    if(!object || !s->Key) return 0;
    Add(object); void* key=s->Key; WrapperEntry entry; entry.Object=object; Add(object); entry.Key=key; entry.WrapperObject=self;
    std::uint8_t result[0x10]; leaf::Insert_Pair_Qword_NG(&engine::lua::Target_Wrapper_Cache(),result,&entry);
    if(entry.Object) Release(entry.Object);
    return Release(object);
}
// Collision type speed fields, exact reads in 371840/372fe0/374bd0.
struct SpeedType { std::uint8_t Gap[0x374]; float TurnRate,Acceleration,Speed; std::uint8_t Gap380[0x40]; float Scale; std::uint8_t Gap3c4[0x294]; float Factor; };
FIELD(SpeedType,TurnRate,0x374); FIELD(SpeedType,Acceleration,0x378); FIELD(SpeedType,Speed,0x37c); FIELD(SpeedType,Scale,0x3c0); FIELD(SpeedType,Factor,0x658);
float AdjustedSpeed(void* self,void* object) {
    auto* type=static_cast<SpeedType*>(self); float speed;
    if(!object) speed=type->Speed;
    else {
        // GameObjectClass slot 2, 140395ac0: (self,int32)->interface pointer.
        void* team=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,0x16);
        if(!team) speed=type->Speed;
        else { float minimum=collision::Interface_Minimum_Member_Speed(team); speed=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(type->Speed),_mm_set_ss(minimum))); }
    }
    return leaf::Adjust_Movement_Speed_PO(self,object,speed);
}
// LandModeClass scene/terrain, 3b81a0 getter establishes scene at +328.
struct LandMode { std::uint8_t Gap[0x328]; void* Scene; std::uint8_t Gap330[8]; void* Terrain; };
FIELD(LandMode,Scene,0x328); FIELD(LandMode,Terrain,0x338);
struct Positioned { std::uint8_t Gap[0x78]; float Position[3]; };
FIELD(Positioned,Position,0x78);
// CompanyCombatantClass child GameObject at +40.
struct Company { std::uint8_t Gap[0x40]; void* Child; };
FIELD(Company,Child,0x40);
#undef FIELD
}
namespace leaf {


// Pixel texture copy/format ownership is in render/pixel_texture.cpp.
Word Finish_Water_Effect_PS(void* self) {
    auto* s=static_cast<WaterEffect*>(self);
    // alD3dEffectInstance slots 10/11, 18b650/18b670 forward to
    // alD3dEffect 1ae540/1ae560. No arguments beyond this; residual RAX.
    Slot<Word(*)(void*)>(s->Effect,10)(s->Effect);
    Slot<Word(*)(void*)>(s->Effect,11)(s->Effect);
    Set_Effect_Texture_PG(s->Effect,s->FirstTexture,nullptr);
    return Set_Effect_Texture_PG(s->Effect,s->SecondTexture,nullptr);
}
REIMPL_REPLACE(0x1401938a0,leaf::Finish_Water_Effect_PS);


std::uint32_t Run_Art_Process_PS(const char* command) {
    char buffer[0x110]; STARTUPINFOA startup{}; PROCESS_INFORMATION process;
    Format_Narrow_Unbounded_Flagged_IY(buffer,"\"cmd.exe\" /C %s >> %s",command,*reimpl::at<const char*>(0x140a13500));
    Write_Art_Process_Log_PN(reimpl::at<const char>(0x14081bd54),command);
    startup.cb=0x68;
    BOOL created=Import<decltype(&CreateProcessA)>(reimpl::Import::KERNEL32_CreateProcessA)(nullptr,buffer,nullptr,nullptr,FALSE,0x8000000,nullptr,nullptr,&startup,&process);
    if(created) { DWORD code=0x103; do { Import<decltype(&Sleep)>(reimpl::Import::KERNEL32_Sleep)(10); Import<decltype(&GetExitCodeProcess)>(reimpl::Import::KERNEL32_GetExitCodeProcess)(process.hProcess,&code); } while(code==0x103); }
    Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084ea18)); return created!=0;
}
REIMPL_REPLACE(0x1401bdd40,leaf::Run_Art_Process_PS);
Word Load_Uniscribe_PS() {
    return engine::text::Load();
}
Word Register_Lua_Wrapper_PS(void* self) { return engine::lua::Register_Script_Proxy(self); }
REIMPL_REPLACE(0x1402577e0,leaf::Register_Lua_Wrapper_PS);
Word Refresh_Cursor_PS(void* self) {
    return engine::input::Refresh_Cursor(self,*engine::threading::Main_Id_Field<DWORD>(),Select_Cursor_PO);
}
REIMPL_REPLACE(0x140262af0,leaf::Refresh_Cursor_PS);
std::uint32_t Primitive_Has_Color_PS(void* self) {
    return engine::graphics::Draw_Primitive_Has_Color(self);
}
REIMPL_REPLACE(0x14026efa0,leaf::Primitive_Has_Color_PS);
float Acceleration_Time_PS(void* self,void* object) { auto* s=static_cast<SpeedType*>(self); float rate=s->Factor*s->Acceleration; if(rate==0.0f) return 1.0f; return AdjustedSpeed(self,object)/rate; }
REIMPL_REPLACE(0x140371840,leaf::Acceleration_Time_PS);
float Scaled_Movement_Speed_PS(void* self,void* object) { auto* s=static_cast<SpeedType*>(self); float speed=AdjustedSpeed(self,object); if(s->Speed==0.0f) return s->Scale; return (speed/s->Speed)*s->Scale; }
REIMPL_REPLACE(0x140372fe0,leaf::Scaled_Movement_Speed_PS);
float Turn_Time_PS(void* self,void* object) { auto* s=static_cast<SpeedType*>(self); float rate=s->Factor*s->TurnRate; if(rate==0.0f) return 1.0f; return AdjustedSpeed(self,object)/rate; }
REIMPL_REPLACE(0x140374bd0,leaf::Turn_Time_PS);
std::uint32_t LandMode_Query_Terrain_PS(void* self,void* object,const float* matrix) {
    auto* s=static_cast<LandMode*>(self);
    // RtsSceneClass slot 15, 1402734b0: void*(this), no extra parameters.
    void* scene=Slot<void*(*)(void*)>(s->Scene,15)(s->Scene);
    return Query_Nearest_Terrain_Ray_PP(s->Terrain,static_cast<Positioned*>(object)->Position,matrix,scene);
}
REIMPL_REPLACE(0x1403b88f0,leaf::LandMode_Query_Terrain_PS);
Word Register_AI_Target_Wrapper_PS(void* self) { return RegisterWrapper(self); }
REIMPL_REPLACE(0x14060df90,leaf::Register_AI_Target_Wrapper_PS);
bool CompanyCombatant_Is_Active_PS(void* self) {
    void* child=static_cast<Company*>(self)->Child; if(!child) return false;
    // GameObjectClass slot 2, 140395ac0, interface 19 = CombatantBehaviorClass.
    void* combatant=Slot<void*(*)(void*,std::int32_t)>(child,2)(child,19); if(!combatant) return false;
    // CombatantBehaviorClass slots 0/1, 1404c2ee0/1404c2f00: uint32(this).
    Add(combatant);
    // Combatant slot 39: 140638430, base 1402457e0, squadron
    // 14013b7d0, company 1406cc030 all return AL and take only this.
    bool active=Slot<bool(*)(void*)>(combatant,39)(combatant); Release(combatant); return active;
}
REIMPL_REPLACE(0x1406cc030,leaf::CompanyCombatant_Is_Active_PS);
}
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// ReferenceListClass<alD3dEffect>, 189f20 and global list 140a12a20.
struct EffectLink { EffectLink* Next; EffectLink* Previous; void* Owner; void* Member; };
FIELD(EffectLink,Previous,8); FIELD(EffectLink,Member,0x18);
struct EffectMember { std::uint8_t Gap[0x10]; void* Membership; };
FIELD(EffectMember,Membership,0x10);
// ButtonComponentClass: seven owned strings then ten 0x50-byte texture states.
struct ButtonTexture { std::uint8_t Gap[0x38]; void* Texture; std::uint8_t Gap40[0x10]; };
FIELD(ButtonTexture,Texture,0x38); static_assert(sizeof(ButtonTexture)==0x50);
struct Button { std::uint8_t Gap[0x288]; float Color[4]; void* Strings[7]; std::uint8_t Gap2d0[8]; ButtonTexture Textures[10]; };
FIELD(Button,Color,0x288); FIELD(Button,Strings,0x298); FIELD(Button,Textures,0x2d8);
struct PlayerId { std::uint8_t Gap[0x4c]; std::int32_t Id; }; FIELD(PlayerId,Id,0x4c);
struct PointerRange { void** First; void** Last; }; FIELD(PointerRange,First,0); FIELD(PointerRange,Last,8);
// Path entry from 4ec2e0: ModelClass ref and DynamicVectorClass<Vector3>.
struct PathEntry { void* Model; void* VectorVtable; void* Points; std::int32_t Count; std::uint32_t CapacityFlags; std::uint32_t Mask; std::uint8_t Gap24[4]; void* Target; std::int32_t Index; std::uint8_t Active; std::uint8_t Gap35[3]; };
FIELD(PathEntry,Model,0); FIELD(PathEntry,VectorVtable,8); FIELD(PathEntry,Points,0x10); FIELD(PathEntry,Count,0x18); FIELD(PathEntry,CapacityFlags,0x1c); FIELD(PathEntry,Mask,0x20); FIELD(PathEntry,Target,0x28); FIELD(PathEntry,Index,0x30); FIELD(PathEntry,Active,0x34); static_assert(sizeof(PathEntry)==0x38);
void ClearPoints(PathEntry* s) {
    void* data=s->Points; if(!data) return;
    if(s->CapacityFlags&0x80000000u) { auto heap=Import<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap)(); Import<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree)(heap,0,data); }
    else reimpl::call<void>(0x140769c94,data);
    s->CapacityFlags&=0x80000000u; s->Points=nullptr; s->Count=0;
}
// Tactical attachment for an AI plan. ModelClass and LineSubClass references;
// SceneClass slot 6 removes the model from the scene.
struct Attachment { void* Primitive; void* Scene; void* Model; Word Extra; };
FIELD(Attachment,Primitive,0); FIELD(Attachment,Scene,8); FIELD(Attachment,Model,0x10); static_assert(sizeof(Attachment)==0x20);
struct AIPlan { std::uint8_t Gap[0x330]; Attachment* Display; std::uint8_t Gap338[0x48]; void* SpaceModel; void* LandModel; };
FIELD(AIPlan,Display,0x330); FIELD(AIPlan,SpaceModel,0x380); FIELD(AIPlan,LandModel,0x388);
struct AIPlanOwner { std::uint8_t Gap[0x100]; AIPlan* Plan; }; FIELD(AIPlanOwner,Plan,0x100);
struct ModeTerrain { std::uint8_t Gap[0x338]; void* Terrain; }; FIELD(ModeTerrain,Terrain,0x338);
#undef FIELD
}
namespace leaf {
// Entry body and registration moved to game/platform native module.
Word ButtonComponent_Destroy_PS(void* self) {
    auto* s=static_cast<Button*>(self); engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Button);
    for(auto*& text:s->Strings){game_stl::Game_Delete(text,0);text=nullptr;}
    // alTexture / RefCountClass slot 1 (1401f92c0); constructor 34af40
    // uses the same 0x50-byte texture descriptor as IconComponentClass.
    for(std::size_t i=10;i!=0;--i) if(auto*& texture=s->Textures[i-1].Texture){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(texture));texture=nullptr;}
     return IconComponentClass_Destroy_OY(self);
}
REIMPL_REPLACE(0x14034a790,leaf::ButtonComponent_Destroy_PS);
void Broadcast_Copied_Packet_PS(void*,void* packet,std::uint8_t reliable) {
    events::Broadcast_Packet(static_cast<PacketClass*>(packet),reliable!=0);
}
REIMPL_REPLACE(0x1403b07a0,leaf::Broadcast_Copied_Packet_PS);
void* Delete_Path_Entry_PS(void* self,std::uint32_t flags) {return engine::modes::fog::Delete_Entry(self,flags);}
REIMPL_REPLACE(0x1404eabd0,leaf::Delete_Path_Entry_PS);
Word Clear_AI_Plan_Display_PS(void*,void* object) {
    auto* plan=static_cast<AIPlanOwner*>(object)->Plan; if(!plan) return 0;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return 0;
    // GameModeClass slot 32: Land 3b81a0, Space 3b81a0 return SceneClass*.
    auto* scene=Slot<void*(*)(void*)>(mode,32)(mode); if(!scene) return 0;
    auto* entry=plan->Display; if(!entry) return reinterpret_cast<Word>(scene);
    if(entry->Primitive) reimpl::original<void(*)(void*)>(0x14037f9d0)(entry->Primitive);
    // SceneClass slot 6, 140267c10: (this,ModelClass*), residual RAX.
    if(entry->Model && entry->Scene) Slot<Word(*)(void*,void*)>(entry->Scene,6)(entry->Scene,entry->Model);
    void* model=entry->Model; if(model) { Release(model); model=nullptr; entry->Model=nullptr; }
    entry->Scene=nullptr;
    void* primitive=entry->Primitive;
    if(primitive) { Release(primitive); entry->Primitive=nullptr; primitive=nullptr; model=entry->Model; }
    if(model) { Release(model); primitive=entry->Primitive; }
    if(primitive) Release(primitive);
    auto result=reimpl::original<Word(*)(void*,std::size_t)>(0x140769c94)(entry,std::size_t{0x20}); plan->Display=nullptr; return result;
}
REIMPL_REPLACE(0x140716640,leaf::Clear_AI_Plan_Display_PS);
Word Clear_AI_Plan_Model_PS(void*,void* object) {
    auto* plan=static_cast<AIPlanOwner*>(object)->Plan; if(!plan || (!plan->LandModel && !plan->SpaceModel)) return 0;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); std::int32_t current;
    // GameModeClass slot 28: Land 18ceb0, Space 18cec0, Galactic 17d070.
    if(mode) { current=Slot<std::int32_t(*)(void*)>(mode,28)(mode); mode=*engine::modes::Manager_Field<void*,0x38>(); }
    else current=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto result=static_cast<std::uint32_t>(*engine::modes::Manager_Field<std::int32_t,0x1c>());
    if(current==1) {
        if(!mode || !plan->LandModel) return result;
        void* terrain=static_cast<ModeTerrain*>(mode)->Terrain;
        Word removed=result; if(terrain) removed=Remove_Reference_NT(terrain,plan->LandModel);
        if(plan->LandModel) { removed=Release(plan->LandModel); plan->LandModel=nullptr; } return removed;
    }
    if(mode) { result=static_cast<std::uint32_t>(Slot<std::int32_t(*)(void*)>(mode,28)(mode)); mode=*engine::modes::Manager_Field<void*,0x38>(); }
    if(result!=2 || !mode || !plan->SpaceModel) return result;
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    // RtsSceneClass slot 15, 2734b0 returns alSimpleScene; its slot 22
    // 1401b3540 removes an alRenderable, (this,alRenderable*), residual RAX.
    void* culler=Slot<void*(*)(void*)>(scene,15)(scene);
    Word removed=Slot<Word(*)(void*,void*)>(culler,22)(culler,plan->SpaceModel);
    if(plan->SpaceModel) { removed=Release(plan->SpaceModel); plan->SpaceModel=nullptr; } return removed;
}
REIMPL_REPLACE(0x1407194b0,leaf::Clear_AI_Plan_Model_PS);
Word Sort_Three_Targets_PS(void* first,void* middle,void* last,std::uint32_t(*compare)(void*,void*)) {
    auto** a=static_cast<void**>(first); auto** b=static_cast<void**>(middle); auto** c=static_cast<void**>(last);
    // AITargetLocationClass references from 721b60/7229d0; primary
    // RefCountClass slot 0 (1f92b0). Comparator 1407220c0 takes two
    // by-value reference wrappers (8 bytes each), releases both, returns zero-extended uint32 (722115).
    Word result=0;
    auto less=[compare,&result](void** left,void** right) {
        void* r=*right; if(r) result=Add(r); void* l=*left; if(l) result=Add(l);
        result=compare(&l,&r); return static_cast<std::uint8_t>(result)!=0;
    };
    if(less(b,a)) result=Swap_Referenced_Objects_PN(b,a);
    if(less(c,b)) { result=Swap_Referenced_Objects_PN(c,b); if(less(b,a)) result=Swap_Referenced_Objects_PN(b,a); }
    return result;
}
REIMPL_REPLACE(0x140720560,leaf::Sort_Three_Targets_PS);
}
namespace {
// AutoResolveClass per-player state; 60b570/60c950 and 60d140 establish
// these RootClass/GameObject references and their shared primary ref slots.
struct AutoResolvePlayer { std::uint8_t Gap[0x30]; void* First; void* Second; std::uint8_t Gap40[0x30]; void* Owner; void* Target; void* Alternate; void* References[6]; };
static_assert(offsetof(AutoResolvePlayer,First)==0x30); static_assert(offsetof(AutoResolvePlayer,Second)==0x38); static_assert(offsetof(AutoResolvePlayer,Owner)==0x70); static_assert(offsetof(AutoResolvePlayer,Target)==0x78); static_assert(offsetof(AutoResolvePlayer,Alternate)==0x80); static_assert(offsetof(AutoResolvePlayer,References)==0x88);
}
namespace leaf {
Word Clear_AutoResolve_References_PS(void* self) {
    auto* s=static_cast<AutoResolvePlayer*>(self); Word result=0;
    // RootClass slot 1 forwards to its owner's RefCountClass release,
    // 1404c2f00; all these calls take this only, integer-register result.
    auto clear=[&result](void*& p) { if(p) { result=Release(p); p=nullptr; } };
    clear(s->Target); clear(s->Alternate);
    for(std::size_t index : {std::size_t{0},std::size_t{1},std::size_t{4},std::size_t{5}}) {
        void* reference=s->References[index]; if(reference) result=Add(reference);
        // 60d140 returns residual RAX after Release (60d285), despite its
        // old exported void declaration. Preserve that integer ABI here.
        result=leaf::Release_Matching_References_CS(self,&reference);
    }
    clear(s->References[2]); clear(s->References[3]); clear(s->Owner); clear(s->First); clear(s->Second); return result;
}
REIMPL_REPLACE(0x14060b7f0,leaf::Clear_AutoResolve_References_PS);
}
