#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "result_pool.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "movement_status.hpp"
#include "blocking_status.hpp"
#include "user_value.hpp"
#include "script_proxy.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
namespace engine::lua {
namespace {
struct Status {char Base[0x28];luascript::LuaVar* Target;void* Listener;void* Chain;std::uint8_t Done,NeedsUpdate,Padding[6];luascript::LuaVar* Fleet;luascript::LuaVar* Destination;std::uint32_t Flags,Trailing;};
struct Table {User_Method_Table Base;User_Call Finished,Result;};
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::uint32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Status)==0x60&&offsetof(Status,Listener)==0x30&&offsetof(Status,Done)==0x40&&offsetof(Status,Fleet)==0x48&&offsetof(Status,Flags)==0x58);
static_assert(sizeof(Table)==21*8&&sizeof(Listener)==24);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x60);}};
thread_local Destruction* Destruction::Active=nullptr;
const void* Descriptor(void*){return Movement_Status_Type();}
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Blocking_Is_Finished_ZV(p));}
std::uintptr_t Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Collect_Referenced_Object_TX(p));}
std::uint32_t Save(void* p,void* s,void* w){return leaf::Save_Blocking_Status_YX(p,s,w);}
std::uint32_t Load(void* p,void* s,void* r){return leaf::Load_Target_State_VT(p,s,r);}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Movement_Status(static_cast<char*>(p)-0x30,flags);}
bool True(void*){return true;}
const Listener listener{Delete_Listener,leaf::Movement_Receive_Signal_ZD,True};
const Table& Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Finished,Result};t.Base.Delete=Delete_Movement_Status;t.Base.Descriptor=Descriptor;t.Base.B=Save;t.Base.C=Load;return t;}();return table;}
}
const void* Movement_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
void* Construct_Movement_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Status*>(p);s->Chain=nullptr;s->Done=0;s->NeedsUpdate=0;s->Fleet=nullptr;s->Destination=nullptr;*static_cast<const Table**>(p)=&Methods();s->Listener=const_cast<Listener*>(&listener);return p;}
void* Delete_Movement_Status(void* p,std::uint32_t flags){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Status*>(p);
 if(s->Destination)s->Destination->Release();if(s->Fleet)s->Fleet->Release();
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->Target)s->Target->Release();Destroy_User_Base(p);return p;
}
}

namespace engine::lua {
namespace {
struct Space_Status {char Base[0x28];luascript::LuaVar* Script;void* Listener;void* Chain;std::uint8_t Done,CancelOnOwner,Update,Padding[5];luascript::LuaVar* Target;luascript::LuaVar* TaskForce;void* TargetData;std::uint64_t Position;std::uint32_t Z,Category;void* Moving;void* All;};
struct Space_Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::uint32_t);bool(*Enabled)(void*);};
static_assert(sizeof(Space_Status)==0x80&&offsetof(Space_Status,Listener)==0x30&&offsetof(Space_Status,Target)==0x48&&offsetof(Space_Status,Moving)==0x70);
struct Space_Destruction {void* Self;bool Remove;Space_Destruction* Previous;static thread_local Space_Destruction* Active;Space_Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Space_Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x80);}};
thread_local Space_Destruction* Space_Destruction::Active=nullptr;
std::uintptr_t Space_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Get_Move_Completion_AAG(p));}
std::uint32_t Space_Save(void* p,void* s,void* w){return leaf::SpaceMovementBlockStatus_Save(p,s,w);}
void* Delete_Space_Listener(void* p,std::uint32_t flags){return Delete_Space_Movement_Status(static_cast<char*>(p)-0x30,flags);}
const Space_Listener space_listener{Delete_Space_Listener,leaf::Handle_Space_Movement_Signal_ZB,True};
const Table& Space_Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Space_Finished,Result};t.Base.Delete=Delete_Space_Movement_Status;t.Base.Descriptor=Space_Movement_Status_Descriptor;t.Base.B=Space_Save;t.Base.C=leaf::Load_Membership_State_UK;return t;}();return table;}
}
const void* Land_Movement_Status_Descriptor(void*){
 struct Type {std::uint64_t Id;const void* Parent;};
 static const Type type{0,Blocking_Status_Type()};
 return &type;
}
void Install_Land_Movement_Status_Tables(void* p){
 // 0x1408cf030 has the ordinary blocking base, a land-specific finished
 // query and an empty result. Listener callbacks receive the +0x30 subobject.
 struct Land_Table {Table Common; void (*Setup)(void*);};
 static_assert(offsetof(Land_Table,Setup)==21*sizeof(void*));
 static const Land_Table table=[] {
  Table t{Blocking_Status_Table(),
   [](void* s,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Query_Group_Empty_AAH(s));},
   [](void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return std::uintptr_t{};}};
  t.Base.Delete=leaf::LandMovementBlockStatus_Delete_MX;
  t.Base.Descriptor=Land_Movement_Status_Descriptor;
  t.Base.B=[](void* s,void* context,void* writer){return std::uint32_t(leaf::LandMovementBlockStatus_Save(s,context,writer));};
  t.Base.C=leaf::Load_Script_State_UM;
  return Land_Table{t,leaf::Setup_Movement_Signals_UE};
 }();
 static const Space_Listener land_listener{
  [](void* s,std::uint32_t flags){return leaf::LandMovementBlockStatus_Delete_MX(static_cast<char*>(s)-0x30,flags);},
  leaf::Handle_Land_Movement_Signal_ZB,True};
 *static_cast<const Land_Table**>(p)=&table;
 *reinterpret_cast<const Space_Listener**>(static_cast<char*>(p)+0x30)=&land_listener;
}
const void* Space_Movement_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
const void* Space_Movement_Status_Descriptor(void*){return Space_Movement_Status_Type();}
void Install_Space_Movement_Status_Tables(void* p){*static_cast<const Table**>(p)=&Space_Methods();static_cast<Space_Status*>(p)->Listener=const_cast<Space_Listener*>(&space_listener);}
void* Delete_Space_Movement_Status(void* p,std::uint32_t flags){
 for(auto* d=Space_Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Space_Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Space_Status*>(p);Install_Space_Movement_Status_Tables(p);
 using Delete=void*(*)(void*,std::uint32_t);
 if(s->Moving)(*static_cast<Delete**>(s->Moving))[1](s->Moving,1);
 if(s->All)(*static_cast<Delete**>(s->All))[1](s->All,1);
 if(s->TaskForce)s->TaskForce->Release();if(s->Target)s->Target->Release();
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->Script)s->Script->Release();Destroy_User_Base(p);return p;
}
}

namespace engine::lua {
namespace {
struct Unit_Status {char Base[0x28];luascript::LuaVar* User;void* Listener;void* Chain;std::uint8_t Done,Padding[7];luascript::LuaTable* Results;void* Object;std::int32_t Player;std::uint32_t Tail;};
struct Unit_Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::uint32_t);bool(*Enabled)(void*);};
static_assert(sizeof(Unit_Status)==0x60&&offsetof(Unit_Status,Results)==0x48&&offsetof(Unit_Status,Object)==0x50&&offsetof(Unit_Status,Player)==0x58);
struct Unit_Destruction {void* Self;bool Remove;Unit_Destruction* Previous;static thread_local Unit_Destruction* Active;Unit_Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Unit_Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x60);}};
thread_local Unit_Destruction* Unit_Destruction::Active=nullptr;
void* Delete_Unit_Listener(void* p,std::uint32_t flags){return Delete_Unit_Movement_Status(static_cast<char*>(p)-0x30,flags);}
std::uintptr_t Unit_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Bool_Table_TW(p));}
std::uintptr_t Unit_Result(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return 0;}
std::uint32_t Unit_Save(void* p,void* script,void* output){return leaf::Save_Script_Callback_ZA(p,script,static_cast<ChunkWriterClass*>(output));}
const Unit_Listener unit_listener{Delete_Unit_Listener,leaf::Notify_Object_Subscription_VF,True};
const Table& Unit_Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Unit_Finished,Unit_Result};t.Base.Delete=Delete_Unit_Movement_Status;t.Base.Descriptor=Unit_Movement_Status_Descriptor;t.Base.B=Unit_Save;t.Base.C=leaf::Load_Reference_Object_VU;return t;}();return table;}
}
const void* Unit_Movement_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
const void* Unit_Movement_Status_Descriptor(void*){return Unit_Movement_Status_Type();}
void* Construct_Unit_Movement_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Unit_Status*>(p);*static_cast<const Table**>(p)=&Unit_Methods();s->Listener=const_cast<Unit_Listener*>(&unit_listener);s->Chain=nullptr;s->Done=0;s->Results=nullptr;s->Object=nullptr;s->Player=-1;return p;}
void* Delete_Unit_Movement_Status(void* p,std::uint32_t flags){
 for(auto* d=Unit_Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Unit_Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Unit_Status*>(p);*static_cast<const Table**>(p)=&Unit_Methods();s->Listener=const_cast<Unit_Listener*>(&unit_listener);
 if(s->Results){Queue_Result_Table_Slot(reinterpret_cast<void**>(&s->Results));if(s->Results){s->Results->Release();s->Results=nullptr;}}
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->User)s->User->Release();Destroy_User_Base(p);return p;
}
}
REIMPL_REPLACE(0x1406ad950,engine::lua::Unit_Movement_Status_Descriptor);
