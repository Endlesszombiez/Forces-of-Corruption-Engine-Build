#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_ma/leaf_api_ma.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/lua/lua_aa/leaf_api_lua_aa.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/lua/lua_ah/leaf_api_lua_ah.hpp"
#include "game/lua/lua_aj/leaf_api_lua_aj.hpp"
#include "game/lua/lua_ak/leaf_api_lua_ak.hpp"
#include "game/lua/lua_an/leaf_api_lua_an.hpp"
#include "game/lua/lua_ao/leaf_api_lua_ao.hpp"
#include "game/lua/lua_ap/leaf_api_lua_ap.hpp"
#include "game/lua/lua_ar/leaf_api_lua_ar.hpp"
#include "game/lua/lua_as/leaf_api_lua_as.hpp"
#include "game/lua/lua_at/leaf_api_lua_at.hpp"
#include "game/lua/lua_au/leaf_api_lua_au.hpp"
#include "game/lua/lua_av/leaf_api_lua_av.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/lua/lua_ay/leaf_api_lua_ay.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"
#include "game/lua/lua_bc/leaf_api_lua_bc.hpp"
#include "game/lua/lua_y/leaf_api_lua_y.hpp"
#include "game/lua/lua_z/leaf_api_lua_z.hpp"
#include <cstdlib>
#include <stdexcept>
namespace luascript {LuaTable* GameObjectWrapper_Get_Object_ID(GameObjectWrapper*,LuaScriptClass*,LuaTable*);}
namespace {
using namespace engine::lua;using Wrapper=luascript::GameObjectWrapper;
constinit Object_Wrapper_Cache* cache=nullptr;constinit bool constructing=false;
struct Type {std::uint64_t Unused;const void* Parent;};
std::uint64_t Hash(std::uint64_t a,std::uint64_t b){return (a^0xdeadbeefULL)+(b^0xdeadbeefULL);}
void Free(Object_Wrapper_Cache* p) noexcept{
 if(!p)return;if(p->Buckets)game_stl::Deallocate_Bytes(p->Buckets,static_cast<std::uint64_t>(p->Capacity-p->Buckets)*sizeof(Object_Wrapper_Bucket));
 if(p->Head){auto* n=p->Head->Next;while(n!=p->Head){auto* next=n->Next;game_stl::Game_Delete(n,0x28);n=next;}game_stl::Game_Delete(p->Head,0x28);}game_stl::Game_Delete(p,0x40);
}
void Erase(Object_Wrapper_Node* n) noexcept{
 auto& b=cache->Buckets[Hash(n->Object_Key,n->Script_Key)&cache->Mask];if(b.Last==n){if(b.First==n)b.First=b.Last=cache->Head;else b.Last=n->Prev;}else if(b.First==n)b.First=n->Next;
 --cache->Count;n->Prev->Next=n->Next;n->Next->Prev=n->Prev;game_stl::Game_Delete(n,0x28);
}
const void* Descriptor(void*){return Game_Object_Wrapper_Type();}
std::uint32_t Format(void* p,void* out){return static_cast<std::uint32_t>(leaf::Format_Object_Name_UP(p,out));}
std::uint32_t Save(void* p,void* script,void* out){return leaf::Save_Command_References_YY(p,script,out);}
luascript::LuaTable* PoolSafe(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
const auto& Table(){static const auto t=[] {auto v=User_Table();v.Delete=Delete_Game_Object_Wrapper;v.Descriptor=Descriptor;v.Equal=Game_Object_Wrapper_Equals;v.Format=Format;v.B=Save;v.C=leaf::Load_Lua_Tuple_State_VV;v.PoolSafe=PoolSafe;return v;}();return t;}
void* Delete_Listener(void* p,std::uint32_t f){return Delete_Game_Object_Wrapper(static_cast<char*>(p)-0x28,f);}
std::uint8_t Persist(void* p){return static_cast<std::uint8_t*>(p)[0x48];}
void Receive(void* p,void* generator,std::int32_t signal,void*){leaf::GameObjectWrapper_Receive_Destroy_MA(p,generator,signal);}
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Signal)(void*,void*,std::int32_t,void*);std::uint8_t(*Persist)(void*);};
const Listener listener{Delete_Listener,Receive,Persist};
struct Method {const char* Name;User_Call Callback;};
const Method methods[]={
 {"Release",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Release)},
 {"Is_Transport",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Transport)},
 {"Get_Hull",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Health)},
 {"Get_Health",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Health)},
 {"Get_Shield",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Shield)},
 {"Get_Energy",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Energy)},
 {"Is_Category",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Category)},
 {"Get_Object_ID",reinterpret_cast<User_Call>(&luascript::GameObjectWrapper_Get_Object_ID)},
 {"Get_Parent_Object",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Parent_Object)},
 {"Get_Parent_Mode_Object",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Parent_Mode_Object)},
 {"Get_Parent_Mode_Object_ID",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Parent_Mode_Object_ID)},
 {"Attack_Target",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Attack_Target)},
 {"Is_Valid",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Valid)},
 {"Get_Type",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Type)},
 {"Get_Game_Scoring_Type",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Game_Scoring_Type)},
 {"Set_Prefer_Ground_Over_Space",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Prefer_Ground_Over_Space)},
 {"Set_Targeting_Priorities",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Targeting_Priorities)},
 {"Set_Targeting_Stickiness_Time_Threshold",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Targeting_Stickiness_Time_Threshold)},
 {"Get_Time_Till_Dead",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Time_Till_Dead)},
 {"Get_Rate_Of_Damage_Taken",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Rate_Of_Damage_Taken)},
 {"Move_To",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Move_To)},
 {"Guard_Target",reinterpret_cast<User_Call>(&leaf::Guard_Target_Mode_Two_SF)},
 {"Attack_Move",reinterpret_cast<User_Call>(&leaf::Guard_Target_Mode_One_SE)},
 {"Fire_Special_Weapon",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Fire_Special_Weapon)},
 {"Contains_Hero",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Contains_Hero)},
 {"Get_Contained_Heroes",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Contained_Heroes)},
 {"Are_Engines_Online",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Are_Engines_Online)},
 {"Get_Distance",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Distance)},
 {"Get_Build_Pad_Contents",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Build_Pad_Contents)},
 {"Sell",reinterpret_cast<User_Call>(&leaf::Lua_Sell_Object_AAJ)},
 {"Get_Owner",reinterpret_cast<User_Call>(&leaf::Get_Object_Player_TL)},
 {"Get_Starbase_Level",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Starbase_Level)},
 {"Get_Final_Blow_Player",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Final_Blow_Player)},
 {"Lock_Current_Orders",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Lock_Current_Orders)},
 {"Event_Object_In_Range",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Event_Object_In_Range)},
 {"Service_Wrapper",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Service_Wrapper)},
 {"Cancel_Event_Object_In_Range",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Cancel_Event_Object_In_Range)},
 {"Get_Position",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Position)},
 {"Prevent_AI_Usage",reinterpret_cast<User_Call>(&leaf::Prevent_AI_Usage_WI)},
 {"Set_Importance",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Importance)},
 {"Take_Damage",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Take_Damage)},
 {"Despawn",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Despawn)},
 {"Mark_Parent_Mode_Object_For_Death",reinterpret_cast<User_Call>(&leaf::Wrapper_Mark_Parent_HX)},
 {"Set_Selectable",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Selectable)},
 {"Get_Next_Starbase_Type",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Next_Starbase_Type)},
 {"Change_Owner",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Change_Owner)},
 {"Divert",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Divert)},
 {"Get_AI_Power_Vs_Unit",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_AI_Power_Vs_Unit)},
 {"Has_Active_Orders",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Has_Active_Orders)},
 {"Get_Contained_Object_Count",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Contained_Object_Count)},
 {"Contains_Object_Type",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Contains_Object_Type)},
 {"Destroy_Contained_Objects",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Destroy_Contained_Objects)},
 {"Is_Ability_Ready",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Ability_Ready)},
 {"Has_Ability",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Has_Ability)},
 {"Activate_Ability",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Activate_Ability)},
 {"Set_Single_Ability_Autofire",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Single_Ability_Autofire)},
 {"Set_All_Abilities_Autofire",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_All_Abilities_Autofire)},
 {"Has_Property",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Has_Property)},
 {"Unlock_Current_Orders",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Unlock_Current_Orders)},
 {"Play_Animation",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Play_Animation)},
 {"Is_On_Diversion",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_On_Diversion)},
 {"Get_Affiliated_Indigenous_Type",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Affiliated_Indigenous_Type)},
 {"Is_Planet_Destroyed",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Planet_Destroyed)},
 {"Turn_To_Face",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Turn_To_Face)},
 {"Is_Ability_Active",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Ability_Active)},
 {"Is_In_Nebula",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_In_Nebula)},
 {"Is_In_Ion_Storm",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_In_Ion_Storm)},
 {"Is_In_Asteroid_Field",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_In_Asteroid_Field)},
 {"Is_Under_Effects_Of_Ability",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Under_Effects_Of_Ability)},
 {"Build",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Build)},
 {"Make_Invulnerable",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Make_Invulnerable)},
 {"Teleport",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Teleport)},
 {"Teleport_And_Face",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Teleport_And_Face)},
 {"Hyperspace_Away",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Hyperspace_Away)},
 {"Cinematic_Hyperspace_In",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Cinematic_Hyperspace_In)},
 {"Cancel_Hyperspace",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Cancel_Hyperspace)},
 {"Lock_Build_Pad_Contents",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Lock_Build_Pad_Contents)},
 {"Get_Bone_Position",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Bone_Position)},
 {"Is_Tactical_Superweapon_Ready",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Tactical_Superweapon_Ready)},
 {"Fire_Tactical_Superweapon",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Fire_Tactical_Superweapon)},
 {"Set_Garrison_Spawn",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Garrison_Spawn)},
 {"Prevent_Opportunity_Fire",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Prevent_Opportunity_Fire)},
 {"Get_Hint",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Hint)},
 {"Set_Cannot_Be_Killed",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Cannot_Be_Killed)},
 {"Play_SFX_Event",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Play_SFX_Event)},
 {"Force_Test_Space_Conflict",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Force_Test_Space_Conflict)},
 {"Hide",reinterpret_cast<User_Call>(&leaf::Hide_Game_Object_VZ)},
 {"Face_Immediate",reinterpret_cast<User_Call>(&leaf::Face_Immediate_WB)},
 {"Reset_Ability_Counter",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Reset_Ability_Counter)},
 {"Prevent_All_Fire",reinterpret_cast<User_Call>(&leaf::Prevent_All_Fire_WD)},
 {"Disable_Capture",reinterpret_cast<User_Call>(&leaf::Disable_Capture_WN)},
 {"Suspend_Locomotor",reinterpret_cast<User_Call>(&leaf::Suspend_Locomotor_WC)},
 {"Explore_Area",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Explore_Area)},
 {"Highlight",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Highlight)},
 {"Highlight_Small",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Highlight_Small)},
 {"Show_Emitter",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Show_Emitter)},
 {"Has_Attack_Target",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Has_Attack_Target)},
 {"Stop",reinterpret_cast<User_Call>(&leaf::Stop_Wrapped_Object_ZV)},
 {"Override_Max_Speed",reinterpret_cast<User_Call>(&leaf::Override_Max_Speed_WJ)},
 {"Attach_Particle_Effect",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Attach_Particle_Effect)},
 {"Get_Planet_Location",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Planet_Location)},
 {"In_End_Cinematic",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_In_End_Cinematic)},
 {"Stop_SFX_Event",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Stop_SFX_Event)},
 {"Play_Cinematic_Engine_Flyby",reinterpret_cast<User_Call>(&leaf::Wrapper_Engine_Flyby_HX)},
 {"Get_Is_Planet_AI_Usable",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Is_Planet_AI_Usable)},
 {"Enable_Behavior",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Enable_Behavior)},
 {"Cancel_Ability",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Cancel_Ability)},
 {"Can_Land_On_Planet",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Can_Land_On_Planet)},
 {"Set_Check_Contested_Space",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_Check_Contested_Space)},
 {"Get_Attack_Target",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Attack_Target)},
 {"Garrison",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Garrison)},
 {"Can_Garrison",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Can_Garrison)},
 {"Can_Garrison_Fire",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Can_Garrison_Fire)},
 {"Leave_Garrison",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Leave_Garrison)},
 {"Eject_Garrison",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Eject_Garrison)},
 {"Has_Garrison",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Has_Garrison)},
 {"Get_Garrisoned_Units",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Garrisoned_Units)},
 {"Is_Good_Against",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Good_Against)},
 {"Should_Switch_Weapons",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Should_Switch_Weapons)},
 {"Get_Current_Projectile_Type",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_Current_Projectile_Type)},
 {"Is_Selectable",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Selectable)},
 {"Is_Ability_Autofire",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Ability_Autofire)},
 {"Get_All_Projectile_Types",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Get_All_Projectile_Types)},
 {"Set_In_Limbo",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Set_In_Limbo)},
 {"Is_In_Garrison",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_In_Garrison)},
 {"Invade",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Invade)},
 {"Can_Move",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Can_Move)},
 {"Enable_Dynamic_LOD",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Enable_Dynamic_LOD)},
 {"Force_Ability_Recharge",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Force_Ability_Recharge)},
 {"Is_Corrupted",reinterpret_cast<User_Call>(&leaf::GameObjectWrapper_Is_Corrupted)},
 {"Get_Name",reinterpret_cast<User_Call>(&leaf::Get_Wrapper_Name_TY)},
};static_assert(sizeof(methods)/sizeof(Method)==131);
void Install(Wrapper* p){*reinterpret_cast<const User_Method_Table**>(p)=&Table();p->Secondary_VTable=const_cast<Listener*>(&listener);}
}
engine::lua::Object_Wrapper_Cache& engine::lua::Game_Object_Wrapper_Cache(){
 if(cache)return *cache;if(constructing)throw std::logic_error("Recursive object wrapper cache initialization");constructing=true;Object_Wrapper_Cache* pending=nullptr;
 try{pending=static_cast<Object_Wrapper_Cache*>(game_stl::Game_New(0x40));*pending={};pending->Head=static_cast<Object_Wrapper_Node*>(game_stl::Game_New(0x28));pending->Head->Next=pending->Head->Prev=pending->Head;pending->Mask=7;pending->BucketCount=8;pending->MaximumLoad=1;
  pending->Buckets=static_cast<Object_Wrapper_Bucket*>(game_stl::Allocate_Bytes(8*sizeof(Object_Wrapper_Bucket)));pending->End=pending->Capacity=pending->Buckets+8;for(unsigned i=0;i<8;++i)pending->Buckets[i]={pending->Head,pending->Head};
  if(std::atexit(Destroy_Game_Object_Wrapper_Cache))throw std::runtime_error("Object wrapper cache exit registration failed");cache=pending;constructing=false;return *cache;
 }catch(...){Free(pending);constructing=false;throw;}
}
engine::lua::Object_Wrapper_Cache* engine::lua::Peek_Game_Object_Wrapper_Cache() noexcept{return cache;}
void engine::lua::Destroy_Game_Object_Wrapper_Cache() noexcept{auto* old=cache;cache=nullptr;Free(old);}
void engine::lua::Remove_Game_Object_Wrapper_Token(void* p) noexcept{
 auto* w=static_cast<Wrapper*>(p);if(!w->Script || !cache)return;const auto first=reinterpret_cast<std::uint64_t>(w->Object),second=reinterpret_cast<std::uint64_t>(w->Script);auto& b=cache->Buckets[Hash(first,second)&cache->Mask];auto* n=b.Last;if(n==cache->Head)return;
 for(;;){if(n->Object_Key<=first){if(n->Object_Key!=first)return;if(n->Script_Key<=second){if(n->Script_Key!=second)return;break;}}if(n==b.First)return;n=n->Prev;}if(n->Value!=w)return;Erase(n);w->Script=nullptr;
}
const void* engine::lua::Game_Object_Wrapper_Type() noexcept{static const Type type{0,User_Type()};return &type;}
bool engine::lua::Game_Object_Wrapper_Equals(void* a,void* b){auto* other=static_cast<luascript::LuaVar*>(b);if(!luascript::Is_Kind_Of(other,0x140a43b18))return false;other->AddRef();const bool same=static_cast<Wrapper*>(a)->Object==static_cast<Wrapper*>(b)->Object;other->Release();return same;}
void* engine::lua::Construct_Game_Object_Wrapper(void* p){leaf::Construct_Lua_User_WI(p,0,1);auto* w=static_cast<Wrapper*>(p);Install(w);w->Unknown30=0;w->Has_Range_Events=false;w->Range_Events={};w->Position=nullptr;w->Object=nullptr;w->Script=nullptr;w->Factory_Flag=true;
 try{for(const auto& m:methods)Bind_Adjusted_Script_Member(p,m.Name,m.Callback,0);}catch(...){Delete_Game_Object_Wrapper(p,0);throw;}return p;
}
void* engine::lua::New_Game_Object_Wrapper(std::uint32_t type){void* p=game_stl::Game_New(0x78);try{if(p)Construct_Game_Object_Wrapper(p);static_cast<Wrapper*>(p)->Pool_Index=static_cast<std::int32_t>(type);return p;}catch(...){game_stl::Game_Delete(p,0x78);throw;}}
void engine::lua::Destroy_Game_Object_Range_Events(void* vector){auto* r=static_cast<game_stl::Vector<unsigned char>*>(vector);if(r->First){leaf::Destroy_Lua_Tuples_PE(r->First,r->Last);game_stl::Free_Storage(r);}}
std::uint64_t engine::lua::Destroy_Game_Object_Range_Event_Range(std::uint64_t,std::uint64_t begin,std::uint64_t end){return leaf::Destroy_Lua_Tuples_PE(reinterpret_cast<void*>(begin),reinterpret_cast<void*>(end));}
void* engine::lua::Delete_Game_Object_Wrapper(void* p,std::uint32_t flags){auto* w=static_cast<Wrapper*>(p);Install(w);Remove_Game_Object_Wrapper_Token(w);if(w->Object)static_cast<RefCountClass*>(static_cast<void*>(w->Object))->Release();if(w->Position)w->Position->Release();
 Destroy_Game_Object_Range_Events(&w->Range_Events);Install_Script_Proxy_Listener_Base(&w->Secondary_VTable);reinterpret_cast<MultiLinkedListMember*>(&w->Secondary_VTable)->Unlink_All();Destroy_User_Base(w);if(flags&1)game_stl::Game_Delete(w,0x78);return p;
}
void* engine::lua::Wrap_Game_Object(void* object,void* script,std::uint8_t persist){if(object && (static_cast<std::uint8_t*>(object)[0x3a0]&2))object=nullptr;
 Object_Wrapper_Node* node=nullptr;
 if(script){struct Key{void* Object;void* Script;void* Value;} key{object,script,nullptr};struct Result{Object_Wrapper_Node* Node;bool Inserted;} result;leaf::Insert_Pair_Auto_Growth_QJ(&Game_Object_Wrapper_Cache(),&result,&key);if(!result.Inserted){auto* w=static_cast<Wrapper*>(result.Node->Value);w->Factory_Flag=persist;return w;}node=result.Node;}
 Wrapper* w=nullptr;try{w=static_cast<Wrapper*>(New_Game_Object_Wrapper(0x802));leaf::Set_Target_Reference_RI(w,object);if(node){node->Value=w;w->Script=static_cast<luascript::LuaScriptClass*>(script);}w->Factory_Flag=persist;return w;}
 catch(...){if(w)Delete_Game_Object_Wrapper(w,1);if(node)Erase(node);throw;}
}
