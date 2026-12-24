#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/render/game_scene.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_context.hpp"
#include "game/render/window_state.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/callback_queue.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "leaf_api_op.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <winsock2.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
using Word = std::uintptr_t;
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*static_cast<Fn**>(object))[index];
}
// IRefCountClass slots 0/1: RefCountClass implementations 1401f92b0 /
// 1401f92c0, also used by alTexture, SceneClass, ModelClass, LuaVar and
// PlanBehaviorClass's +0x10 RefCountClass subobject (virtual_methods.tsv).
std::uint32_t AddRef(void* object) { return Slot<std::uint32_t(*)(void*)>(object,0)(object); }
std::uint32_t Release(void* object) { return Slot<std::uint32_t(*)(void*)>(object,1)(object); }
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Partial layouts from the assigned instructions; names unknown except as noted.
struct PendingOwner { std::uint8_t Pad00[0xed]; std::uint8_t Pending; };
FIELD(PendingOwner,Pending,0xed);
struct Mode { std::uint8_t Pad00[0x2d1]; std::uint8_t Transitioning; };
FIELD(Mode,Transitioning,0x2d1);
// Steam context populated by 14006afa0: SteamMatchMaking009 / SteamNetworking005.
struct SteamContext { std::uint8_t Pad00[0x20]; void* Matchmaking; std::uint8_t Pad28[0x18]; void* Networking; };
FIELD(SteamContext,Matchmaking,0x20); FIELD(SteamContext,Networking,0x40);
struct SteamSocket { std::uint8_t Pad00[0x2c]; std::int32_t Channel; };
FIELD(SteamSocket,Channel,0x2c);
SteamContext* Steam_Context() {
    return engine::steam::Context_Call<SteamContext*(*)(void*)>();
}
struct RenderWindow { std::uint8_t Pad00[0x30]; IDirect3DSwapChain9* SwapChain; };
FIELD(RenderWindow,SwapChain,0x30);
struct TextureParam { std::uint8_t Pad00[0x18]; void* Texture; };
FIELD(TextureParam,Texture,0x18);
struct TargetOwner { std::uint8_t Pad00[0x40]; IDirect3DSurface9* Surface; std::int32_t Index; };
FIELD(TargetOwner,Surface,0x40); FIELD(TargetOwner,Index,0x48);
struct Socket { std::uint8_t Pad00[0x10]; Word Handle; };
FIELD(Socket,Handle,0x10);
struct LuaPair { void* Key; void* Value; };
FIELD(LuaPair,Key,0); FIELD(LuaPair,Value,8); static_assert(sizeof(LuaPair)==0x10);
struct Scene { std::uint8_t Pad00[0x10]; void* Parent; };
FIELD(Scene,Parent,0x10);
struct SceneOwner { std::uint8_t Pad00[0x2278]; void* Model; std::uint8_t Attached; };
FIELD(SceneOwner,Model,0x2278); FIELD(SceneOwner,Attached,0x2280);
struct ObjectType { std::uint8_t Pad00[0x74]; std::uint8_t CheckLocomotor; std::uint8_t Pad75[0x5c]; std::uint8_t AllowStop; };
FIELD(ObjectType,CheckLocomotor,0x74); FIELD(ObjectType,AllowStop,0xd1);
struct LocomotorData { std::uint8_t Pad00[0x2b3]; std::uint8_t StopBlocked; };
FIELD(LocomotorData,StopBlocked,0x2b3);
// GameObjectClass fields; interface slot 2 is 140395ac0, Get_Interface(int32).
struct Object { std::uint8_t Pad00[0xa8]; LocomotorData* Motion; std::uint8_t PadB0[0x30]; void* Container;
    std::uint8_t PadE8[0x1b0]; ObjectType* Type; std::uint8_t Pad2A0[0x10]; void* Parent;
    std::uint8_t Pad2B8[0x7b]; std::uint8_t LocomotorIndex; std::uint8_t Pad334[0x71]; std::uint8_t Disabled; };
FIELD(Object,Motion,0xa8); FIELD(Object,Container,0xe0); FIELD(Object,Type,0x298);
FIELD(Object,Parent,0x2b0); FIELD(Object,LocomotorIndex,0x333); FIELD(Object,Disabled,0x3a5);
void* Locomotor(void* object) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,1); }
struct Behavior { std::uint8_t Pad00[0x28]; Object* Owner; };
FIELD(Behavior,Owner,0x28);
struct GUI { std::uint8_t Pad00[0x2b70]; std::uint8_t Active; std::uint8_t Pad2B71[3]; std::uint32_t First; std::uint32_t Second; };
FIELD(GUI,Active,0x2b70); FIELD(GUI,First,0x2b74); FIELD(GUI,Second,0x2b78);
// TradeRouteLineClass render reference allocated by 140046350, populated by
// 1405c2590: scene from GameModeClass slot 32; ModelClass from 140263a20.
struct RenderReference { void* Line; void* Scene; void* Model; };
FIELD(RenderReference,Scene,8); FIELD(RenderReference,Model,0x10);
struct TradeRoute { std::uint8_t Pad00[0x3b0]; RenderReference* Render; };
FIELD(TradeRoute,Render,0x3b0);
struct Plan { std::uint8_t Pad00[0x10]; void* ReferenceVtable; };
FIELD(Plan,ReferenceVtable,0x10);
struct PlanOwner { std::uint8_t Pad00[0x60]; Plan* Behavior; };
FIELD(PlanOwner,Behavior,0x60);
struct GoalSystem { std::uint8_t Pad00[0x38]; std::uint8_t TargetPredicates[0x40]; };
FIELD(GoalSystem,TargetPredicates,0x38);
struct Squadron { std::uint8_t Pad00[0x40]; Object* Owner; std::uint8_t Pad48[0x14]; std::uint8_t Disabled; };
FIELD(Squadron,Owner,0x40); FIELD(Squadron,Disabled,0x5c);
#undef FIELD
}

namespace leaf {
Word Mark_Pending_OP(void* object) {
    Word result=0;
    auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
    if(mode) {
        if(mode->Transitioning==1) return 0;
        // GameModeClass slot 30: Galactic false 14013b7d0; Land/Space true 14017dc70.
        result=Slot<Word(*)(void*)>(mode,30)(mode);
        if(static_cast<std::uint8_t>(result)==1) {
            mode=*engine::modes::Manager_Field<Mode*,0x38>();
            // Slot 61: tactical 1403b8190 returns +0x330; Galactic 14017d070 returns null.
            void* target=Slot<void*(*)(void*)>(mode,61)(mode);
            ::tiny::Store_Byte_Field<0x10c, 0x1>(target);
            result=reinterpret_cast<Word>(target); // Original byte store preserves the preceding pointer in RAX.
        }
    }
    static_cast<PendingOwner*>(object)->Pending=1;
    return result;
}
REIMPL_REPLACE(0x1400392d0,leaf::Mark_Pending_OP);

bool SteamAsyncSocketImpl_Packet_Available_OP(void* object,std::uint64_t* bytes) {
    return static_cast<engine::steam::Steam_Socket*>(object)->Bytes_Available(bytes);
}
REIMPL_REPLACE(0x14006bec0,leaf::SteamAsyncSocketImpl_Packet_Available_OP);
bool Steam_Set_Lobby_Data_OP(void*,std::uint64_t lobby,const void* key,const void* value) {
    auto* context=Steam_Context();
    const char* text=static_cast<const game_stl::String*>(value)->c_str();
    const char* name=static_cast<const game_stl::String*>(key)->c_str();
    // ISteamMatchMaking009 slot 20 SetLobbyData(CSteamID,const char*,const char*).
    // Export SteamAPI_ISteamMatchmaking_SetLobbyData at 3b404d80 forwards +0xa0.
    return Slot<bool(*)(void*,std::uint64_t,const char*,const char*)>(context->Matchmaking,20)(context->Matchmaking,lobby,name,text);
}
REIMPL_REPLACE(0x14006d7c0,leaf::Steam_Set_Lobby_Data_OP);
bool Steam_Set_Lobby_Data_Alternate_OP(void* self,std::uint64_t lobby,const void* key,const void* value) {
    return Steam_Set_Lobby_Data_OP(self,lobby,key,value);
}
REIMPL_REPLACE(0x1400733a0,leaf::Steam_Set_Lobby_Data_Alternate_OP);

std::int32_t Get_Back_Buffer_OP(std::uint32_t index,std::uint32_t type,void** output) {
    auto* window=*engine::graphics::Current_Window_Field<RenderWindow*>();
    // IDirect3DSwapChain9 slot 5, IDirect3DDevice9 slot 18: GetBackBuffer.
    if(window && window->SwapChain) return window->SwapChain->GetBackBuffer(index,static_cast<D3DBACKBUFFER_TYPE>(type),reinterpret_cast<IDirect3DSurface9**>(output));
    return (*engine::graphics::Device_Field<IDirect3DDevice9*>())->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,reinterpret_cast<IDirect3DSurface9**>(output));
}
REIMPL_REPLACE(0x1401771e0,leaf::Get_Back_Buffer_OP);





Word Destroy_Lua_Pair_Range_OP(void*,void* first,void* last) {
    auto* begin=static_cast<LuaPair*>(first); auto* end=static_cast<LuaPair*>(last); Word result=0;
    // LuaVar pair vector identified in 14024ab30 (Lua map deserialization).
    for(;begin!=end;++begin) {
        if(begin->Value) result=Release(begin->Value);
        if(begin->Key) result=Release(begin->Key);
    }
    return result;
}
REIMPL_REPLACE(0x14024c450,leaf::Destroy_Lua_Pair_Range_OP);
void* Assign_Lua_Reference_OP(void* object,void* source) {
    auto** self=static_cast<void**>(object); auto** other=static_cast<void**>(source);
    // GlobalValue::Set callers 140256f80 / 140257090 identify LuaVar.
    if(*self!=*other) {
        if(*self) Release(*self);
        *self=*other;
        if(*self) AddRef(*self);
    }
    return self;
}
REIMPL_REPLACE(0x140254840,leaf::Assign_Lua_Reference_OP);
Word SceneClass_Set_Parent_OP(void* object,void* parent) {
    return engine::graphics::Replace_Game_Scene_Owner(object,parent);
}
REIMPL_REPLACE(0x140267f10,leaf::SceneClass_Set_Parent_OP);
Word Detach_Scene_Model_OP(void* object) {
    auto* self=static_cast<SceneOwner*>(object);
    if(!self->Attached) return 0;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return 0;
    // GameModeClass slot 32: Land/Space 1403b81a0, Galactic 1404b2070.
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    // SceneClass slot 6 Remove_Model(this,ModelClass*), 140267c10.
    Slot<Word(*)(void*,void*)>(scene,6)(scene,self->Model);
    Set_Flag_Pair(self->Model,1);
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(self->Model)),0);
    // Original flag setter leaves ModelClass's owned object (+0x48) in RAX.
    struct ModelOwner { std::uint8_t Pad00[0x48]; void* Object; };
    static_assert(offsetof(ModelOwner,Object)==0x48);
    const auto result=reinterpret_cast<Word>(static_cast<ModelOwner*>(self->Model)->Object);
    self->Attached=0; return result;
}
REIMPL_REPLACE(0x1402ff190,leaf::Detach_Scene_Model_OP);
Word GameObject_Stop_Locomotor_OP(void* object) {
    auto* self=static_cast<Object*>(object); auto* type=self->Type;
    if(!type) return 0;
    if(!type->AllowStop || self->LocomotorIndex==0xff) return reinterpret_cast<Word>(type);
    auto* motion=self->Motion;
    if(motion && motion->StopBlocked) return reinterpret_cast<Word>(motion);
    void* locomotor=Locomotor(object);
    if(!locomotor) return 0;
    // LocomotorBehaviorClass slot 35: Walk 14061d300(this,bool), other
    // implementations 14001fa90 (empty). Integer/residual RAX passthrough.
    return Slot<Word(*)(void*,bool)>(locomotor,35)(locomotor,true);
}
REIMPL_REPLACE(0x140391260,leaf::GameObject_Stop_Locomotor_OP);
Word Reset_GUI_Component_OP(void* object) {
    auto* self=static_cast<GUI*>(object);
    self->Active=0; self->First=0x3fffff; self->Second=0x3fffff;
    void* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x3b9));
    if(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(component))) return 1;
    // BaseComponentClass slot 16: 14034b7c0 / 14034b7e0 / 14034b8b0;
    // slot 15: 14034cda0 / 14034cdb0. All consume (this,uint8), RAX varies.
    Slot<Word(*)(void*,std::uint8_t)>(component,16)(component,1);
    return Slot<Word(*)(void*,std::uint8_t)>(component,15)(component,1);
}
REIMPL_REPLACE(0x1403cec50,leaf::Reset_GUI_Component_OP);
bool GameObject_Can_Move_OP(void* object) {
    if(!object) return false;
    auto* type=static_cast<Object*>(object)->Type;
    if(!type) return false;
    if(type->CheckLocomotor) {
        void* locomotor=Locomotor(object);
        // Locomotor slot 72: 14013b7d0 false or 14017dc70 true.
        if(locomotor && Slot<bool(*)(void*)>(locomotor,72)(locomotor)) return false;
    }
    return true;
}
REIMPL_REPLACE(0x140509370,leaf::GameObject_Can_Move_OP);
Word TradeRouteLineClass_Clear_Render_OP(void* object) {
    auto* reference=static_cast<TradeRoute*>(object)->Render; Word result=0;
    if(reference) {
        // SceneClass slot 6 Remove_Model, 140267c10; ModelClass slot 1 is
        // RefCountClass::Release 1401f92c0 (constructor 140263a20).
        if(reference->Model && reference->Scene) result=Slot<Word(*)(void*,void*)>(reference->Scene,6)(reference->Scene,reference->Model);
        if(reference->Model) { result=Release(reference->Model); reference->Model=nullptr; }
        reference->Scene=nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x1405c3080,leaf::TradeRouteLineClass_Clear_Render_OP);
Word Forward_Container_Locomotor_OP(void* object,void* target) {
    auto* owner=static_cast<Behavior*>(object)->Owner;
    if(!owner->Container || static_cast<Object*>(target)->LocomotorIndex==0xff) return reinterpret_cast<Word>(owner);
    void* locomotor=Locomotor(target);
    if(!locomotor) return 0;
    // Locomotor slot 30: Starship 1406234d0 returns bool; others
    // 14013b7d0 false. Second argument is ignored by these implementations.
    return Slot<Word(*)(void*,void*)>(locomotor,30)(locomotor,owner);
}
REIMPL_REPLACE(0x1405c3c40,leaf::Forward_Container_Locomotor_OP);
bool LandTeamInfantryLocomotorBehaviorClass_Has_Orders_OP(void* object,std::int32_t value) {
    void* parent=static_cast<Behavior*>(object)->Owner->Parent;
    if(!parent) return false;
    auto* locomotor=static_cast<game::LocomotorInterface*>(Locomotor(parent));
    // Shared LocomotorVTable slot 56 signature, implementations 14042cbd0,
    // 14063c290, 140640ff0, 140645ba0 and false stub 14013b7d0.
    return locomotor && locomotor->VTable->Unknown_Slot_56(locomotor,value);
}
REIMPL_REPLACE(0x14062c980,leaf::LandTeamInfantryLocomotorBehaviorClass_Has_Orders_OP);
Word Set_Plan_Behavior_OP(void* object,void* behavior) {
    auto* self=static_cast<PlanOwner*>(object); auto* plan=static_cast<Plan*>(behavior); Word result=0;
    // PlanBehaviorClass constructor 1405f6870 installs RefCountClass +0x10.
    if(self->Behavior!=plan) {
        if(self->Behavior) result=Release(&self->Behavior->ReferenceVtable);
        self->Behavior=plan;
        if(plan) result=AddRef(&plan->ReferenceVtable);
    }
    return result;
}
REIMPL_REPLACE(0x140693970,leaf::Set_Plan_Behavior_OP);
bool SpaceGoalSystemClass_Contains_Target_OP(void* object,void* target) {
    // Goal-system predicate map: InstantiatedGoalClass's RefCountClass
    // slots 0/1 (1401f92b0 / 1401f92c0); helper 140721a50.
    void* reference=target;
    if(reference) AddRef(reference);
    const bool found=Contains_Target_Predicate_KT(&static_cast<GoalSystem*>(object)->TargetPredicates,&reference);
    if(reference) Release(reference);
    return found;
}
REIMPL_REPLACE(0x1406b8900,leaf::SpaceGoalSystemClass_Contains_Target_OP);
Word SquadronCombatantClass_Set_Disabled_OP(void* object,std::uint8_t disabled) {
    auto* self=static_cast<Squadron*>(object);
    auto* owner=self->Owner; owner->Disabled=disabled;
    Word result=reinterpret_cast<Word>(owner);
    if(disabled==1 && !self->Disabled) {
        // SquadronCombatantClass slot 26 1406cbbd0(this) returns bool;
        // slot 37 1406cbbf0(this) returns residual integer RAX, no XMM0 result.
        result=Slot<Word(*)(void*)>(object,26)(object);
        if(!static_cast<std::uint8_t>(result)) {
            self->Disabled=1;
            return Slot<Word(*)(void*)>(object,37)(object);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1406cbb30,leaf::SquadronCombatantClass_Set_Disabled_OP);
} // namespace leaf
