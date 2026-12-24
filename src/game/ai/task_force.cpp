#include "task_force.hpp"
#include "diagnostics.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/leaf/leaf_aco/leaf_api_aco.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/signal_listener.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstring>
#include <exception>
#include <stdexcept>
namespace engine::ai {
namespace {
// Verified shipped registration order, including the Fleet_Destoyed spelling.
constexpr std::array<const char*,24> event_defaults{"Space_Conflict_Begin","Space_Conflict_End","Unit_Destroyed","Fleet_Destoyed","Production_Failed","Original_Target_Owner_Changed","Current_Target_Owner_Changed","No_Units_Remaining","Ground_Conflict_Begin","Ground_Conflict_End","Original_Target_Destroyed","Current_Target_Destroyed","Target_In_Range","Reached_System_On_Path","Unit_Damaged","Special_Weapon_Online","Hardpoint_Target_In_Range","Hardpoint_Opportunity_Target_Acquired","Unit_Move_Finished","Unit_Ability_Finished","Unit_Diversion_Finished","Unit_Ability_Cancelled","Unit_Ability_Ready","Unit_No_Threat"};
std::array<const char*,24> event_names=event_defaults;
using Delete=void*(*)(void*,std::uint32_t);
struct Table {engine::lua::User_Method_Table Common;std::array<void*,31> Methods;};
struct Listener {Delete Destroy;void(*Receive)(void*,void*,std::int32_t,void*);bool(*Enabled)(void*);};
struct Diagnostic {Delete Destroy;void*(*Node)(void*);};
static_assert(sizeof(Table)==50*8&&sizeof(Listener)==24&&sizeof(Diagnostic)==16);
void* Require(std::uintptr_t id){for(auto* p=reimpl::replacements();p;p=p->next)if(p->va==id)return p->target;throw std::logic_error("Unregistered native task-force method");}
struct Destruction {void* Self;bool Remove;std::uint64_t Bytes;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove,std::uint64_t bytes):Self(p),Remove(remove),Bytes(bytes),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,Bytes);}};
thread_local Destruction* Destruction::Active=nullptr;
struct Delivery {void* Self;bool Destroy=false,Remove=false;Delivery* Previous;static thread_local Delivery* Active;explicit Delivery(void* p):Self(p),Previous(Active){Active=this;}~Delivery(){Active=Previous;}};
thread_local Delivery* Delivery::Active=nullptr;
void* Finish(void*,bool);
void* Delete_Listener(void* p,std::uint32_t f){return Delete_Task_Force(static_cast<char*>(p)-0x28,f);}
void* Delete_Diagnostics(void* p,std::uint32_t f){return Delete_Task_Force(static_cast<char*>(p)-0x38,f);}
bool True(void*){return true;}
template<unsigned Kind> void Receive(void* p,void* source,std::int32_t signal,void* data){
 void* owner=static_cast<char*>(p)-0x28;bool destroy=false,remove=false;std::exception_ptr failure;
 {Delivery frame(owner);try{if constexpr(Kind==1)leaf::GalacticTaskForce_Receive_Signal_ACO(p,source,signal,data);else if constexpr(Kind==2)leaf::SpaceTaskForce_Receive_Signal_ACO(p,source,signal,data);else if constexpr(Kind==3)leaf::LandTaskForce_Receive_Signal_ACO(p,source,signal,data);else leaf::TaskForce_Receive_Signal_ACO(p,source,signal,data);}catch(...){failure=std::current_exception();}destroy=frame.Destroy;remove=frame.Remove;}
 if(destroy)try{Finish(owner,remove);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
}
const Table& Get_Table(unsigned kind){
 static const auto tables=[] {
  // Shipped corruption table slots19..49; inherited LuaUserVar slots are native.
  const std::uintptr_t ids[4][31]{
  {0x1405fd2c0,0x1405f9a90,0x1405fe240,0x1405fefd0,0x1405fc3b0,0x1405fc3b0,0x1405fdbd0,0x1405fdd50,0x1405fc040,0x1405fa150,0x140600a50,0x1405fda50,0x1405fdc80,0x140600060,0x1406003a0,0x1405fd320,0x1405f9dc0,0x1405ff430,0x1405fc010,0x1405fc4d0,0x1405f9890,0x1405fffd0,0x1405fff40,0x1405fd100,0x1405fcda0,0x1405fcec0,0x1406008f0,0x1405fcc60,0x14013b7d0,0x14018cea0,0x1405ff610},
  {0x1405fd2c0,0x1406cd1a0,0x1405fe240,0x1406d0320,0x1406cd5b0,0x1406cf370,0x1405fdbd0,0x1405fdd50,0x1405fc040,0x1405fa150,0x140600a50,0x1405fda50,0x1405fdc80,0x140600060,0x1406003a0,0x1405fd320,0x1405f9dc0,0x1405ff430,0x1405fc010,0x1405fc4d0,0x1406cd180,0x1405fffd0,0x1405fff40,0x1405fd100,0x1405fcda0,0x1405fcec0,0x1406008f0,0x1405fcc60,0x14013b7d0,0x14018cea0,0x1406d0370},
  {0x1405fd2c0,0x1406e4e30,0x1405fe240,0x1405fefd0,0x1405fc3b0,0x1406e7940,0x1405fdbd0,0x1406e77e0,0x1405fc040,0x1405fa150,0x140600a50,0x1405fda50,0x1405fdc80,0x140600060,0x1406003a0,0x1405fd320,0x1405f9dc0,0x1405ff430,0x1405fc010,0x1405fc4d0,0x1405f9890,0x1405fffd0,0x1405fff40,0x1405fd100,0x1405fcda0,0x1405fcec0,0x1406008f0,0x1405fcc60,0x1406e5aa0,0x14018cea0,0x1406e8aa0},
  {0x1405fd2c0,0x1406e9240,0x1405fe240,0x1405fefd0,0x1405fc3b0,0x1406ec410,0x1405fdbd0,0x1406ec2b0,0x1405fc040,0x1405fa150,0x140600a50,0x1405fda50,0x1405fdc80,0x140600060,0x1406003a0,0x1405fd320,0x1405f9dc0,0x1405ff430,0x1405fc010,0x1405fc4d0,0x1405f9890,0x1405fffd0,0x1405fff40,0x1405fd100,0x1405fcda0,0x1405fcec0,0x1406008f0,0x1405fcc60,0x1406e5aa0,0x1406ebc60,0x1406ee5e0}};
  std::array<Table,4> result{};
  for(unsigned k=0;k<result.size();++k){auto& common=result[k].Common;common=engine::lua::User_Table();common.Delete=Delete_Task_Force;common.Descriptor=k==3?Land_Task_Force_Descriptor:k==2?Space_Task_Force_Descriptor:k==1?Galactic_Task_Force_Descriptor:Task_Force_Descriptor;
   common.B=reinterpret_cast<decltype(common.B)>(Require(k==1?0x1406d0530:0x1405ffb70));common.C=reinterpret_cast<decltype(common.C)>(Require(k==1?0x1406cebe0:0x1405fd470));
   for(unsigned n=0;n<31;++n)result[k].Methods[n]=Require(ids[k][n]);
  }return result;
 }();return tables[kind];
}
const Listener listeners[]={{Delete_Listener,Receive<0>,True},{Delete_Listener,Receive<1>,True},{Delete_Listener,Receive<2>,True},{Delete_Listener,Receive<3>,True}};
const Diagnostic diagnostic{Delete_Diagnostics,New_Task_Force_Diagnostic};
void* Finish(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=remove;return nullptr;}
 Delivery* outer=nullptr;for(auto* d=Delivery::Active;d;d=d->Previous)if(d->Self==p)outer=d;
 if(outer){outer->Destroy=true;outer->Remove|=remove;return nullptr;}
 const auto* table=*static_cast<const Table**>(p);const bool galactic=table==&Get_Table(1),space=table==&Get_Table(2);Destruction scope(p,remove,space?0x138:galactic?0x128:0x120);
 if(space)game_stl::Free_Storage(reinterpret_cast<game_stl::Vector<std::uint32_t>*>(static_cast<char*>(p)+0x120));
 if(galactic){auto** reference=reinterpret_cast<void**>(static_cast<char*>(p)+0x120);auto* old=*reference;*reference=nullptr;if(old)(*static_cast<void(***)(void*)>(old))[1](old);}
 return leaf::Destroy_Task_Force_Contents_WL(p);
}
struct Line {game_stl::String Text;std::int32_t Indent;std::uint32_t Padding;};
struct Node {const void* Table;void* Owner;game_stl::Vector<Line> Lines;};
struct Node_Table {const void*(*Type)(void*);Delete Destroy;void(*Text)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);void(*Children)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);void*(*Name)(void*,void*);};
static_assert(sizeof(Node)==0x28&&sizeof(Line)==0x28);
const void* Node_Type(void*){struct Type {std::uint64_t Id;const void* Parent;};static Type type{0,Diagnostics_Node_Descriptor()};return &type;}
void* Delete_Node(void* p,std::uint32_t flags){auto* n=static_cast<Node*>(p);for(auto* line=n->Lines.First;line!=n->Lines.Last;++line)game_stl::Tidy(&line->Text);game_stl::Free_Storage(&n->Lines);return Delete_Diagnostics_Node(p,flags,0x28);}
void Empty(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){}
const Node_Table node{Node_Type,Delete_Node,leaf::Print_Plan_Composition_UY,Empty,leaf::Get_Task_Force_Label_TI};
}
const char* Task_Event_Name(std::int32_t index){if(index<0||index>=24)throw std::out_of_range("Task event index");const auto* name=event_names[index];if(!name)throw std::logic_error("Unregistered task event name");return name;}
void Set_Task_Event_Name(std::int32_t index,const char* name){if(index<0||index>=24)throw std::out_of_range("Task event index");event_names[index]=name;}
void Reset_Task_Event_Names() noexcept{event_names=event_defaults;}
const void* Task_Force_Type(bool galactic) noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type base{0,engine::lua::User_Type()},derived{0,&base};return galactic?&derived:&base;}
const void* Land_Task_Force_Descriptor(void*){
 struct Type {std::uint64_t Id;const void* Parent;};
 static const Type type{0,Task_Force_Type()};
 return &type;
}
void Install_Land_Task_Force_Tables(void* p){
 auto* b=static_cast<char*>(p);
 *reinterpret_cast<const Table**>(b)=&Get_Table(3);
 *reinterpret_cast<const Listener**>(b+0x28)=listeners+3;
 *reinterpret_cast<const Diagnostic**>(b+0x38)=&diagnostic;
}
const void* Space_Task_Force_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Task_Force_Type()};return &type;}
const void* Space_Task_Force_Descriptor(void*){return Space_Task_Force_Type();}
void Install_Space_Task_Force_Tables(void* p){auto* b=static_cast<char*>(p);*reinterpret_cast<const Table**>(b)=&Get_Table(2);*reinterpret_cast<const Listener**>(b+0x28)=listeners+2;*reinterpret_cast<const Diagnostic**>(b+0x38)=&diagnostic;}
const void* Task_Force_Descriptor(void*){return Task_Force_Type();}
const void* Galactic_Task_Force_Descriptor(void*){return Task_Force_Type(true);}
void Install_Task_Force_Tables(void* p,bool galactic){auto* b=static_cast<char*>(p);*reinterpret_cast<const Table**>(b)=&Get_Table(galactic);*reinterpret_cast<const Listener**>(b+0x28)=listeners+(galactic?1:0);*reinterpret_cast<const Diagnostic**>(b+0x38)=&diagnostic;}
void Install_Task_Force_Listener_Base(void* p) noexcept{SignalListenerClass listener;std::memcpy(p,&listener,sizeof(void*));}
void Bind_Task_Force_Member(void* p,const char* name,std::uintptr_t method){engine::lua::Bind_Adjusted_Script_Member(p,name,reinterpret_cast<engine::lua::Adjusted_Member_Call>(Require(method)),0);}
// A pooled Lua state may retain its userdata after the plan is gone.
 // The plan link set by TaskForceClass_Set_Definition_OT is non-owning.
 // Invalidate it before storage reuse. Pool_Index zero is the existing
 // non-serializable representation in both the VM and direct user writer.
void Retire_Plan_Task_Force(void* task,void* plan){
 if(!task||!plan)return;
 const auto* table=*static_cast<const Table**>(task);
 if(table!=&Get_Table(0)&&table!=&Get_Table(1)&&table!=&Get_Table(2)&&table!=&Get_Table(3))return;
 auto& owner=*reinterpret_cast<void**>(static_cast<char*>(task)+0xf0);
 if(owner!=plan)return;
 owner=nullptr;
 static_cast<luascript::LuaUserVar*>(task)->Pool_Index=0;
}
void* Delete_Task_Force(void* p,std::uint32_t flags){Finish(p,(flags&1)!=0);return p;}
void* Destroy_Task_Force(void* p){return Finish(p,false);}
void* New_Task_Force_Diagnostic(void* p){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));n->Table=&node;n->Owner=static_cast<char*>(p)-0x38;n->Lines={};try{leaf::Load_Lua_Source_Lines_XQ(n);}catch(...){Delete_Node(n,1);throw;}return n;}
}
