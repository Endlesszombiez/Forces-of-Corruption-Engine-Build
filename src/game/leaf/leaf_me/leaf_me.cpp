#include "game/render/line_sub.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/ai/planet_target.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/singleton.hpp"
#include "game/events/queue.hpp"
#include "game/ui/custom_image.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/resource_registry.hpp"
#include "game/render/device_state.hpp"
// Recovery group me: descriptive names where the original name is unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_me.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
#define F(T,M,O) static_assert(offsetof(T,M)==O)
// SingletonInstance<SignalDispatcherClass>, RTTI 1408026e8.
struct SignalSingleton { void* VTable; void* Instance; };
F(SignalSingleton,VTable,0); F(SignalSingleton,Instance,8);
struct Registry { void** First; void** Last; }; F(Registry,First,0); F(Registry,Last,8);
// alD3dDepthBuffer: 140198bb0 constructs it; 140198c00 creates the D3D surface.
struct Depth { void* VTable; std::uint8_t State[8],Links[0x10],Resource[0x18]; IDirect3DSurface9* Surface; };
F(Depth,VTable,0); F(Depth,Links,0x10); F(Depth,Resource,0x20); F(Depth,Surface,0x38);
// alD3dEffectParamInterface: handle at +8, as stored by its constructors.
struct Param { void* VTable; const char* Handle; }; F(Param,VTable,0); F(Param,Handle,8);
struct Wind { std::uint8_t Pad[0x1ac]; float Direction[3]; }; F(Wind,Direction,0x1ac);
struct WindHolder { std::uint8_t Pad[8]; Wind* Source; }; F(WindHolder,Source,8);
struct Bend { std::uint8_t Pad[0x3c]; float Values[4]; }; F(Bend,Values,0x3c);
// alD3dEffect: D3DXCreateEffect in 1401ae720 writes Interface +68.
struct Effect { std::uint8_t Pad[0x68]; void* Interface; std::uint8_t Pad70[0x168]; WindHolder* WindState; Bend* BendState; };
F(Effect,Interface,0x68); F(Effect,WindState,0x1d8); F(Effect,BendState,0x1e0);
// GUIGadgetCustomImageClass: 1401e9a80 constructs TextureRectClass +98,
// DrawTextClass +1e0, and the Float4 color at +128.
struct Image { std::uint8_t Pad[0x78],Dirty,Pad79[0x1f],TextureRect[0x90]; float Color[4]; std::uint8_t Pad138[0xa8],Text[0xc8]; };
F(Image,Dirty,0x78); F(Image,TextureRect,0x98); F(Image,Color,0x128); F(Image,Text,0x1e0);
// WaypointLineSubClass: 140428b50 assigns TextureClass from factory 14025e990.
struct Vertex { float X,Y,Z; }; static_assert(sizeof(Vertex)==12);
struct Waypoint { void* VTable; std::uint8_t Pad8[8],Links[0x10]; void* CullVTable; std::uint8_t Pad28[0xe8]; float Color[4]; RefCountClass* Texture; std::uint8_t Pad128[8]; game_stl::Vector<Vertex> Vertices; };
F(Waypoint,VTable,0); F(Waypoint,Links,0x10); F(Waypoint,CullVTable,0x20); F(Waypoint,Color,0x110); F(Waypoint,Texture,0x120); F(Waypoint,Vertices,0x130);
// TheGameScoringManagerClass: listener base and owned reference at +10.
struct Scoring { void* VTable; std::uint8_t Pad8[8]; RefCountClass* Scores; }; F(Scoring,VTable,0); F(Scoring,Scores,0x10);
// alExtraRenderPass: reference-counted base, listener +10, effect +28.
struct Pass { void* VTable; std::uint8_t Pad8[8],Listener[0x10],Pad20[8]; RefCountClass* EffectObject; };
F(Pass,VTable,0); F(Pass,Listener,0x10); F(Pass,EffectObject,0x28);
// OutgoingEventQueueClass and EventClass's intrusive linkage (1404b3b10).
struct EventNode { void* VTable; std::uint8_t Pad8[8]; EventNode* Next; EventNode* Previous; };
F(EventNode,VTable,0); F(EventNode,Next,0x10); F(EventNode,Previous,0x18);
struct Queue { void* VTable; EventNode* First; EventNode* Last; std::int32_t Count; std::uint8_t Pad1c[4]; void* Counters; };
F(Queue,VTable,0); F(Queue,First,8); F(Queue,Last,0x10); F(Queue,Count,0x18); F(Queue,Counters,0x20);
// InvasionBlockStatus and LightningEffectBlockStatus owned smart pointers.
struct Invasion { std::uint8_t Base[0x28]; RefCountClass* Object; std::uint8_t Listener[0x10]; }; F(Invasion,Object,0x28); F(Invasion,Listener,0x30);
struct Lightning { std::uint8_t Base[0x28]; RefCountClass* First; RefCountClass* Second; }; F(Lightning,First,0x28); F(Lightning,Second,0x30);
// HeroClashManagerClass: std::list<HeroClashInterface*> at +8.
struct ClashNode { ClashNode* Next; ClashNode* Previous; void* Clash; }; F(ClashNode,Next,0); F(ClashNode,Previous,8); F(ClashNode,Clash,0x10); static_assert(sizeof(ClashNode)==0x18);
struct Clashes { void* VTable; ClashNode* Head; std::uint64_t Count; }; F(Clashes,VTable,0); F(Clashes,Head,8); F(Clashes,Count,0x10);
struct IndexEvent { std::uint8_t Base[0x48]; std::uint32_t ObjectId; std::int32_t PlayerId; }; F(IndexEvent,ObjectId,0x48); F(IndexEvent,PlayerId,0x4c);
struct ModeRegistry { std::uint8_t Pad[0x18]; void* Objects; }; F(ModeRegistry,Objects,0x18);
struct IndexData { std::uint8_t Pad[0x32],Enabled; }; F(IndexData,Enabled,0x32);
struct GUIObject { std::uint8_t Pad[0x1b0]; IndexData* Data; }; F(GUIObject,Data,0x1b0);
// PlanetAITargetLocationClass: constructor 140665470 establishes these fields.
struct Planet { void* VTable; std::uint8_t Pad8[0x10],Listener[0x10]; void* Object; RefCountClass* Target; };
F(Planet,VTable,0); F(Planet,Listener,0x18); F(Planet,Object,0x28); F(Planet,Target,0x30);
// Root evaluator token/name; 1406df330 tests the string's size at +a0.
struct NamedEvaluator { std::uint8_t Base[0x88]; std::int32_t Token; std::uint8_t Pad8c[4]; game_stl::String Name; };
F(NamedEvaluator,Token,0x88); F(NamedEvaluator,Name,0x90); static_assert(offsetof(NamedEvaluator,Name)+offsetof(game_stl::String,Size)==0xa0);
struct EvalOwner { std::uint8_t Pad[0x40]; void* Evaluators; }; F(EvalOwner,Evaluators,0x40);
struct EvalContext { std::uint8_t Pad[0x58]; EvalOwner* Owner; }; F(EvalContext,Owner,0x58);
struct Eat { std::uint8_t Pad[0x190]; std::int32_t FirstType; std::uint8_t Pad194[0x3c]; std::int32_t SecondType; }; F(Eat,FirstType,0x190); F(Eat,SecondType,0x1d0);
struct PlayerObject { std::uint8_t Pad[0x58]; std::int32_t PlayerIndex; }; F(PlayerObject,PlayerIndex,0x58);
struct Region { std::uint8_t Pad[0x1c]; float X,Y; }; F(Region,X,0x1c); F(Region,Y,0x20);
#undef F

template<class Fn> Fn Slot(void* object,std::size_t slot) { return (*reinterpret_cast<Fn* const*>(object))[slot]; }
void Unlink(void* object) { reinterpret_cast<MultiLinkedListMember*>(object)->Unlink_All(); }
// RefCountClass slot 1, 1401f92c0, reads only self, uint32 return on both paths.
std::uint32_t Release(void* object) { return Slot<std::uint32_t (*)(void*)>(object,1)(object); }
// ID3DXEffect COM slot 34, SetVector(HANDLE,const D3DXVECTOR4*) -> HRESULT.
// D3DX headers are absent from the Windows SDK; its exact COM ABI is used here.
std::int32_t SetVector(Effect* effect,const char* handle,const float* vector) {
    using Fn=HRESULT (*)(void*,const char*,const float*);
    return Slot<Fn>(effect->Interface,34)(effect->Interface,handle,vector);
}
}
namespace leaf {


std::uintptr_t SignalDispatcher_Singleton_Reset_ME(void* self) {
    return engine::signals::Release_Dispatcher_Holder(self);
}
REIMPL_REPLACE(0x140052760,leaf::SignalDispatcher_Singleton_Reset_ME);

bool D3D_Device_Is_Ready_ME() {
    // IDirect3DDevice9 from 140176160/1401a98e0, slot 3.
    return (*engine::graphics::Device_Field<IDirect3DDevice9*>())->TestCooperativeLevel()==0;
}
REIMPL_REPLACE(0x1401768f0,leaf::D3D_Device_Is_Ready_ME);




std::int32_t alD3dResolutionConstantsParam_Apply_ME(void* self,void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Resolution,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

std::int32_t alWindBendParam_Apply_ME(void* self,void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Wind_Bend,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

std::int32_t alWindGrassParam_Apply_ME(void* self,void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Wind_Grass,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

std::uintptr_t GUIGadgetCustomImageClass_Apply_Color_ME(void* self) {
    engine::ui::Apply_Custom_Image_Color(self); return 0;
}
REIMPL_REPLACE(0x1401ea9b0,leaf::GUIGadgetCustomImageClass_Apply_Color_ME);

void* WaypointLineSubClass_Delete_ME(void* self,std::uint32_t flags) {
    auto* object=static_cast<Waypoint*>(self);
    engine::graphics::Install_Waypoint_Line_Tables(self);
    // statics::Tidy_Vector<12>, private template type, exact pointer ABI.
    statics::Tidy_Vector<12>(reinterpret_cast<std::uint8_t**>(&object->Vertices));
    if (object->Texture) Release(object->Texture);

    Destroy_Al_Renderable_LK(self);
    if (flags&1) game_stl::Game_Delete(self,0x148);
    return self;
}
REIMPL_REPLACE(0x140428710,leaf::WaypointLineSubClass_Delete_ME);

void* TheGameScoringManagerClass_Delete_ME(void* self,std::uint32_t flags) {return engine::ai::Delete_Scoring_Manager(self,flags);}
REIMPL_REPLACE(0x140485480,leaf::TheGameScoringManagerClass_Delete_ME);

void* alExtraRenderPass_Delete_ME(void* self,std::uint32_t flags) {
    return engine::graphics::Delete_Occlusion_Pass(self,flags);
}
REIMPL_REPLACE(0x14048a250,leaf::alExtraRenderPass_Delete_ME);

std::uintptr_t OutgoingEventQueueClass_Clear_ME(void* self) {
    return events::Clear_Queue(self);
}
// Registration lives in events/queue.cpp.

void* InvasionBlockStatus_Delete_ME(void* self,std::uint32_t flags) {
    auto* object=static_cast<Invasion*>(self);
    SignalListenerClass listener_base;std::memcpy(object->Listener,&listener_base,sizeof(void*)); Unlink(object->Listener);
    if (object->Object) Release(object->Object);
    Destroy_Lua_User_Var_LT(self);
    if (flags&1) game_stl::Game_Delete(self,0x48);
    return self;
}
REIMPL_REPLACE(0x140511870,leaf::InvasionBlockStatus_Delete_ME);

std::uintptr_t HeroClashManagerClass_Remove_ME(void* self,void* clash) {
    if (!clash) return 0;
    auto* manager=static_cast<Clashes*>(self);
    // Private Clear_Target_If_Mode_Three(self,pointer): RDX is incoming clash.
    reimpl::original<void (*)(void*,void*)>(0x1402cbc40)(engine::camera::Motion_Field<void,0x0>(),clash);
    ClashNode* node=manager->Head->Next;
    while (node!=manager->Head) {
        if (node->Clash==clash) {
            node->Previous->Next=node->Next; node->Next->Previous=node->Previous;
            --manager->Count; game_stl::Game_Delete(node,0x18); break;
        }
        node=node->Next;
    }
    // HeroClashInterface slot 0: ActionDriven 1406aad00, Melee 1406ab9b0,
    // base 140724800: (this,uint32 flags) -> this in RAX.
    return reinterpret_cast<std::uintptr_t>(Slot<void* (*)(void*,std::uint32_t)>(clash,0)(clash,1));
}
REIMPL_REPLACE(0x14056cda0,leaf::HeroClashManagerClass_Remove_ME);

std::uintptr_t SetGUIIndexEventClass_Execute_ME(void* self) {
    auto* event=static_cast<IndexEvent*>(self); auto* mode=game::Active_Game_Mode();
    if (!mode) return 0;
    const auto type=mode->Get_Sub_Mode_Type(); // GameModeClass slot 28.
    if (type!=game::SubGameModeType::Galactic) return static_cast<std::uint32_t>(type);
    void* object=collision::Find_Object_By_Id(reinterpret_cast<ModeRegistry*>(mode)->Objects,event->ObjectId);
    if (!object) return 0;
    gameobject::Create_Set_GUI_Index_Event_Data(static_cast<GameObjectClass*>(object));
    IndexData* data=static_cast<GUIObject*>(object)->Data;
    const auto player=static_cast<std::uint32_t>(event->PlayerId);
    if (!data) return player;
    const bool enabled=event->PlayerId==*engine::config::Game_Constants_Field<std::int32_t,0x120b0>();
    data->Enabled=enabled; return (player&0xffffff00u)|static_cast<std::uint32_t>(enabled);
}
REIMPL_REPLACE(0x1405b12a0,leaf::SetGUIIndexEventClass_Execute_ME);

void* PlanetAITargetLocationClass_Delete_ME(void* self,std::uint32_t flags) {
    auto* object=static_cast<Planet*>(self); engine::ai::Install_Planet_Target_Tables(self);

    if (object->Target) Release(object->Target);
    SignalListenerClass listener_base;std::memcpy(object->Listener,&listener_base,sizeof(void*)); Unlink(object->Listener);
    RefCountClass base;std::memcpy(self,&base,sizeof(void*));
    if (flags&1) game_stl::Game_Delete(self,0x38);
    return self;
}
REIMPL_REPLACE(0x1406654b0,leaf::PlanetAITargetLocationClass_Delete_ME);

void* LightningEffectBlockStatus_Delete_ME(void* self,std::uint32_t flags) {
    auto* object=static_cast<Lightning*>(self);
    if (object->Second) Release(object->Second);
    if (object->First) Release(object->First);
    Destroy_Lua_User_Var_LT(self);
    if (flags&1) game_stl::Game_Delete(self,0x38);
    return self;
}
REIMPL_REPLACE(0x1406a5ef0,leaf::LightningEffectBlockStatus_Delete_ME);

bool Resolve_Evaluator_Name_ME(void* self) {
    auto* evaluator=static_cast<NamedEvaluator*>(self);
    if (!evaluator->Name.Size) return false; // Original unspecified incoming RAX.
    // EnumConversionClass<PerceptionTokenType>, 140872e50, slot 4:
    // 1401dc260 -> 1401dc270, (this,string*,int32*) -> bool.
    auto* converter=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    return converter->String_To_Enum(&evaluator->Name,&evaluator->Token);
}
REIMPL_REPLACE(0x1406df330,leaf::Resolve_Evaluator_Name_ME);

std::uintptr_t RootLookupPerceptualEvaluatorClass_Evaluate_ME(void* self,void* context,void* output) {
    auto* owner=static_cast<EvalContext*>(context)->Owner;
    if (!owner->Evaluators) return 0;
    void* evaluator=reinterpret_cast<void*>(engine::ai::Lookup_Perception_Value(owner->Evaluators,static_cast<std::uint32_t>(static_cast<NamedEvaluator*>(self)->Token)));
    if (!evaluator) return 0;
    // PerceptualEvaluatorClass primary slot 1: 14064d890, 14064d740,
    // 14064f3e0, 140652040, 14065a980, 14065aa20, 14065abc0, 1406dee80.
    // All read (this,context,output); mixed integer/bool RAX is forwarded.
    return Slot<std::uintptr_t (*)(void*,void*,void*)>(evaluator,1)(evaluator,context,output);
}
REIMPL_REPLACE(0x1406df800,leaf::RootLookupPerceptualEvaluatorClass_Evaluate_ME);

bool EatAttackAbilityClass_Matches_Target_ME(void* self,void* target) {
    if (!target) return false;
    if (game::Active_Game_Mode()->Get_Sub_Mode_Type()!=game::SubGameModeType::Land) return false;
    const auto type=gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(target));
    auto* ability=static_cast<Eat*>(self); return type==ability->FirstType || type==ability->SecondType;
}
REIMPL_REPLACE(0x1406f7fb0,leaf::EatAttackAbilityClass_Matches_Target_ME);

bool PlanetIncomeGamblingAbilityClass_Cancel_For_Player_ME(void* self,void* source,void* target,void* player) {
    if (!source || !target || source==target) return false;
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<PlayerObject*>(source)->PlayerIndex);
    if (!owner || (owner!=player && player)) return false;
    // PlanetIncomeGamblingAbilityClass slot 31, 140708330: bool(this,source,target).
    return Slot<bool (*)(void*,void*,void*)>(self,31)(self,source,target);
}
REIMPL_REPLACE(0x1407082b0,leaf::PlanetIncomeGamblingAbilityClass_Cancel_For_Player_ME);

float* TacticalRegionAITargetLocationClass_Get_Bounds_ME(void* self,float* bounds) {
    auto* mode=game::Active_Game_Mode();
    const auto type=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    const float extent=*engine::config::Game_Constants_Offset<float>(type==2 ? 0x10d0 : 0x10d4);
    const auto* location=static_cast<Region*>(self);
    const float y=location->Y-extent/2.0f; // .rdata 1408007d4 = 2.0f.
    bounds[2]=extent; bounds[3]=extent;
    const float x=location->X-extent/2.0f;
    bounds[1]=y; bounds[0]=x;
    return bounds;
}
REIMPL_REPLACE(0x1407254f0,leaf::TacticalRegionAITargetLocationClass_Get_Bounds_ME);
}
