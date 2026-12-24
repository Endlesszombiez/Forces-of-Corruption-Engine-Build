#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_abw/leaf_api_abw.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include <cstring>
namespace {
using namespace engine::lua;
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return Space_Reinforcement_Status_Type();}
std::uint32_t Save(void* p,void* s,void* out){return leaf::Save_Large_Script_State_YZ(p,s,out);}
std::uint32_t Load(void* p,void* s,void* in){return leaf::Load_Task_Fields_WH(p,s,in);}
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Space_Reinforce_Is_Finished_ABW(p));}
std::uintptr_t Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Take_Blocking_Result_TS(p));}
struct Complete_Table {User_Method_Table Base;User_Call Finished,Result;};
static_assert(sizeof(Complete_Table)==21*8);
const auto& Table(){static const Complete_Table t=[] {Complete_Table t;std::memcpy(&t,&Blocking_Status_Table(),sizeof(t));t.Base.Delete=Delete_Space_Reinforcement_Status;t.Base.Descriptor=Descriptor;t.Base.B=Save;t.Base.C=Load;t.Finished=Finished;t.Result=Result;return t;}();return t;}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Space_Reinforcement_Status(static_cast<char*>(p)-0x30,flags);}
void Receive(void* p,void* generator,std::int32_t,void*){leaf::Notify_Target_Arrival_UX(p,generator);}
std::uint8_t Persist(void*){return 1;}
struct Listener_Table {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::int32_t,void*);std::uint8_t(*Persist)(void*);};
const Listener_Table listener{Delete_Listener,Receive,Persist};
void Install(Space_Reinforcement_Status* p){*reinterpret_cast<const Complete_Table**>(p)=&Table();p->Listener=const_cast<Listener_Table*>(&listener);}
}
const void* engine::lua::Space_Reinforcement_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
void* engine::lua::Construct_Space_Reinforcement_Status(void* raw){
 Construct_Blocking_Status(raw);auto* p=static_cast<Space_Reinforcement_Status*>(raw);Install(p);
 p->Links=nullptr;p->Results=nullptr;p->Script=nullptr;p->IDs={};p->Deadline=-1;p->Pending=0;p->Radius=0;p->Player=-1;p->Find_Position=1;return p;
}
void* engine::lua::New_Space_Reinforcement_Status(std::uint32_t id){auto* p=game_stl::Game_New(0x88);try{Construct_Space_Reinforcement_Status(p);}catch(...){game_stl::Game_Delete(p,0x88);throw;}reinterpret_cast<luascript::LuaUserVar*>(p)->Pool_Index=static_cast<std::int32_t>(id);return p;}
void* engine::lua::Delete_Space_Reinforcement_Status(void* raw,std::uint32_t flags){auto* p=static_cast<Space_Reinforcement_Status*>(raw);Install(p);
 if(p->IDs.First)game_stl::Free_Storage(&p->IDs);if(p->Results)p->Results->Release();
 Install_Script_Proxy_Listener_Base(&p->Listener);reinterpret_cast<MultiLinkedListMember*>(&p->Listener)->Unlink_All();
 if(p->Source)p->Source->Release();Destroy_User_Base(p);if(flags&1)game_stl::Game_Delete(p,0x88);return p;
}
