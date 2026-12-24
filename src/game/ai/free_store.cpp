#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/lua/lua_bb/leaf_api_lua_bb.hpp"
#include "free_store.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/lua/lua_at/leaf_api_lua_at.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstring>
#include <exception>
#include <stdexcept>
namespace engine::ai {
namespace {
using Kind=Free_Store_Kind;
struct Table {engine::lua::User_Method_Table Common;std::array<void*,13> Methods;};
struct Listener_Table {void*(*Delete)(void*,std::uint32_t);void(*Signal)(void*,void*,std::int32_t);bool(*Valid)(void*);};
static_assert(sizeof(Table)==32*8&&sizeof(Listener_Table)==3*8);
void* Require(std::uintptr_t id){for(auto* p=reimpl::replacements();p;p=p->next)if(p->va==id)return p->target;throw std::logic_error("Unregistered native free-store method");}
const void* Base_Type(void*){return Free_Store_Type(Kind::Base);}
const void* Space_Type(void*){return Free_Store_Type(Kind::Space);}
const void* Land_Type(void*){return Free_Store_Type(Kind::Land);}
struct Destruction {
 void* Self;bool Remove;std::uint64_t Bytes;Destruction* Previous;static thread_local Destruction* Active;
 Destruction(void* p,bool remove,std::uint64_t bytes):Self(p),Remove(remove),Bytes(bytes),Previous(Active){Active=this;}
 ~Destruction(){Active=Previous;if(Remove)foundation::Deallocate_Sized(Self,Bytes);}
};
thread_local Destruction* Destruction::Active=nullptr;
struct Delivery {
 void* Self;bool Destroy=false,Remove=false;Delivery* Previous;static thread_local Delivery* Active;
 explicit Delivery(void* p):Self(p),Previous(Active){Active=this;}
 ~Delivery(){Active=Previous;}
};
thread_local Delivery* Delivery::Active=nullptr;
void* Finish(void*,bool);
void* Delete_Space(void* p,std::uint32_t f){return Delete_Free_Store(p,f);}
void* Delete_Land(void* p,std::uint32_t f){return Delete_Free_Store(p,f);}
void* Delete_Listener(void* p,std::uint32_t f){return Delete_Free_Store(static_cast<char*>(p)-0x28,f);}
bool True(void*){return true;}
template<Kind K> void Signal(void* p,void* source,std::int32_t signal){
 void* owner=static_cast<char*>(p)-0x28;bool destroy=false,remove=false;std::exception_ptr failure;
 {Delivery frame(owner);try{auto cb=reinterpret_cast<void(*)(void*,void*,std::int32_t)>(Require(K==Kind::Space?0x1406907c0:0x1404d4aa0));cb(p,source,signal);}catch(...){failure=std::current_exception();}destroy=frame.Destroy;remove=frame.Remove;}
 if(destroy)try{Finish(owner,remove);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
}
const Table& Get_Table(Kind kind){
 static const auto tables=[] {
  const std::uintptr_t ids[4][13]{
   {0x1404d2c90,0x1404d5000,0x1404d3a80,0x14018cec0,0x14001fa90,0x14001fa90,0x1404d5250,0x1404d3d10,0x140245690,0x1404d3040,0x1404d3cf0,0x1404d3510,0x1404d6520},
   {0x1406904b0,0x1406907d0,0x1406905c0,0x1406908f0,0x140690770,0x14001fa90,0x140690840,0x140690690,0x140245690,0x1404d3040,0x1404d3cf0,0x1404d3510,0x1404d6520},
   {0x140690a10,0x1404d5000,0x1406905c0,0x1406908f0,0x14001fa90,0x14001fa90,0x140690840,0x140690690,0x140245690,0x1404d3040,0x1404d3cf0,0x1404d3510,0x1404d6520},
   {0x14068ece0,0x1404d5000,0x14068eda0,0x140690240,0x14001fa90,0x14068fde0,0x1406900d0,0x14068f090,0x140245690,0x1404d3040,0x1404d3cf0,0x1404d3510,0x1404d6520}};
  std::array<Table,4> result{};
  for(unsigned k=0;k<4;++k){result[k].Common=engine::lua::User_Table();for(unsigned n=0;n<13;++n)result[k].Methods[n]=Require(ids[k][n]);}
  result[0].Common.Delete=Delete_Free_Store;result[0].Common.Descriptor=Base_Type;
  result[1].Common.Delete=Delete_Space;result[1].Common.Descriptor=Space_Type;
  result[2].Common.Delete=Delete_Land;result[2].Common.Descriptor=Land_Type;
  result[3].Common.Delete=Delete_Free_Store;result[3].Common.Descriptor=Galactic_Free_Store_Type;
  return result;
 }();return tables[static_cast<unsigned>(kind)];
}
const Listener_Table listeners[]{
 {Delete_Listener,Signal<Kind::Base>,True},{Delete_Listener,Signal<Kind::Space>,True},{Delete_Listener,Signal<Kind::Land>,True},{Delete_Listener,Signal<Kind::Galactic>,True}};
void Initialize_Map(Free_Store_Hash& m,std::size_t node_size,float load){
 m.Flag=0;m.Load=0;m.Head=nullptr;m.Size=0;m.Buckets={};m.Mask=7;m.Count=8;
 auto* head=static_cast<game_stl::ListNode*>(foundation::Allocate(node_size));head->Next=head;head->Prev=head;m.Head=head;m.Load=load;
 leaf::Assign_Qword_Storage_KO(&m.Buckets,16,reinterpret_cast<std::uint64_t>(head));
}
template<class F> void Protect(std::exception_ptr& failure,F&& f){try{f();}catch(...){if(!failure)failure=std::current_exception();}}
void Tidy_Record(Free_Store_Record& r){
 auto v=r.References;r.References={};std::exception_ptr failure;
 if(v.First){for(auto* p=v.First;p!=v.Last;++p)if(*p)Protect(failure,[&]{auto* face=static_cast<char*>(*p)+0x30;(*static_cast<void(***)(void*)>(static_cast<void*>(face)))[1](face);});Protect(failure,[&]{game_stl::Free_Storage(&v);});}
 if(failure)std::rethrow_exception(failure);
}
void Tidy_Map(Free_Store_Hash& m,std::size_t node_size,bool records){
 auto* head=m.Head;m.Head=nullptr;m.Size=0;auto buckets=m.Buckets;m.Buckets={};std::exception_ptr failure;
 if(buckets.First)Protect(failure,[&]{const auto bytes=static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(buckets.Last)-reinterpret_cast<std::uintptr_t>(buckets.First))&~std::uint64_t{7};game_stl::Deallocate_Bytes(buckets.First,bytes);});
 if(head){head->Prev->Next=nullptr;for(auto* n=head->Next;n;){auto* next=n->Next;if(records)Protect(failure,[&]{Tidy_Record(*reinterpret_cast<Free_Store_Record*>(reinterpret_cast<char*>(n)+0x18));});foundation::Deallocate_Sized(n,node_size);n=next;}foundation::Deallocate_Sized(head,node_size);}
 if(failure)std::rethrow_exception(failure);
}
template<class T> void Tidy_Vector(game_stl::Vector<T>& vector){auto old=vector;vector={};if(old.First)game_stl::Free_Storage(&old);}
void* Tidy(Free_Store& s){
 Install_Free_Store_Tables(&s,Kind::Base);std::exception_ptr failure;
 auto* index=s.Index;s.Index=nullptr;if(index){Protect(failure,[&]{Tidy_Map(*index,0x38,true);});foundation::Deallocate_Sized(index,0x40);}
 Protect(failure,[&]{Tidy_Vector(s.Tail);});Protect(failure,[&]{Tidy_Map(s.SecondMap,0x38,false);});Protect(failure,[&]{Tidy_Map(s.FirstMap,0x18,false);});Protect(failure,[&]{Tidy_Vector(s.Pending);});
 auto* script=s.Script;s.Script=nullptr;if(script)Protect(failure,[&]{(*static_cast<void(***)(void*)>(script))[1](script);});
 auto records=s.Records;s.Records={};if(records.First){for(auto* p=records.First;p!=records.Last;++p)Protect(failure,[&]{Tidy_Record(*p);});Protect(failure,[&]{game_stl::Free_Storage(&records);});}
 Protect(failure,[&]{Tidy_Vector(s.Contexts);});
 engine::lua::Install_Script_Proxy_Listener_Base(&s.Listener);Protect(failure,[&]{reinterpret_cast<MultiLinkedListMember*>(&s.Listener)->Unlink_All();});
 void* result=nullptr;Protect(failure,[&]{result=engine::lua::Destroy_User_Base(&s);});if(failure)std::rethrow_exception(failure);return result;
}
void* Finish(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=remove;return nullptr;}
 Delivery* outer=nullptr;for(auto* d=Delivery::Active;d;d=d->Previous)if(d->Self==p)outer=d;
 if(outer){outer->Destroy=true;outer->Remove|=remove;return nullptr;}
 const bool galactic=static_cast<Free_Store*>(p)->Table==&Get_Table(Kind::Galactic);
 Destruction scope(p,remove,galactic?0x150:0x138);
 if(galactic)Tidy_Vector(*reinterpret_cast<game_stl::Vector<void*>*>(static_cast<char*>(p)+0x138));
 return Tidy(*static_cast<Free_Store*>(p));
}
}
const void* Free_Store_Type(Kind kind) noexcept {
 struct Type {std::uint64_t Unused;const void* Parent;};static const Type base{0,engine::lua::User_Type()};static const Type space{0,&base},land{0,&base},galactic{0,&base};return kind==Kind::Base?&base:kind==Kind::Space?&space:kind==Kind::Galactic?&galactic:&land;
}
void Install_Free_Store_Tables(void* p,Kind kind){auto& s=*static_cast<Free_Store*>(p);s.Table=&Get_Table(kind);s.Listener=&listeners[static_cast<unsigned>(kind)];}
void* Construct_Free_Store(void* p,void* owner,std::uint8_t flag){
 (void)Get_Table(Kind::Base);leaf::Construct_Lua_User_WI(p,0,1);auto& s=*static_cast<Free_Store*>(p);Install_Free_Store_Tables(p,Kind::Base);
 s.Chain=nullptr;s.Owner=owner;s.Index=nullptr;s.Flag=flag;s.Contexts={};s.Records={};s.Script=nullptr;s.Pending={};s.Tail={};
 // Clear owned fields before any allocation so failed construction can unwind.
 s.FirstMap.Head=s.SecondMap.Head=nullptr;s.FirstMap.Buckets={};s.SecondMap.Buckets={};
 try{
  Initialize_Map(s.FirstMap,0x18,1.0f);Initialize_Map(s.SecondMap,0x38,1.0f);
  s.Index=static_cast<Free_Store_Hash*>(foundation::Allocate(0x40));s.Index->Head=nullptr;s.Index->Buckets={};Initialize_Map(*s.Index,0x38,0.0f);const float load=4.0f;std::memcpy(s.Index,&load,sizeof load);
  engine::lua::Bind_Adjusted_Script_Member(p,"Is_Object_On_Free_Store",reinterpret_cast<engine::lua::Adjusted_Member_Call>(leaf::AIFreeStoreClass_Is_Object_On_Free_Store),0);
  engine::lua::Bind_Adjusted_Script_Member(p,"Get_Object_Count",reinterpret_cast<engine::lua::Adjusted_Member_Call>(leaf::AIFreeStoreClass_Get_Object_Count),0);
 }catch(...){auto first=std::current_exception();try{Finish(p,false);}catch(...){}std::rethrow_exception(first);}
 return p;
}
const void* Galactic_Free_Store_Type(void*) noexcept{return Free_Store_Type(Kind::Galactic);}
void* Construct_Galactic_Free_Store(void* p,void* owner){
 Construct_Free_Store(p,owner,1);Install_Free_Store_Tables(p,Kind::Galactic);
 *reinterpret_cast<game_stl::Vector<void*>*>(static_cast<char*>(p)+0x138)={};
 try{
  engine::lua::Bind_Adjusted_Script_Member(p,"Move_Object",reinterpret_cast<engine::lua::Adjusted_Member_Call>(leaf::GalacticFreeStoreClass_Move_Object),0);
  engine::lua::Bind_Adjusted_Script_Member(p,"Is_Unit_In_Transit",reinterpret_cast<engine::lua::Adjusted_Member_Call>(leaf::GalacticFreeStoreClass_Is_Unit_In_Transit),0);
  engine::lua::Bind_Adjusted_Script_Member(p,"Is_Unit_Safe",reinterpret_cast<engine::lua::Adjusted_Member_Call>(leaf::GalacticFreeStoreClass_Is_Unit_Safe),0);
 }catch(...){auto failure=std::current_exception();try{Finish(p,false);}catch(...){}std::rethrow_exception(failure);}
 return p;
}
void* Destroy_Free_Store(void* p){return Finish(p,false);}
void* Delete_Free_Store(void* p,std::uint32_t flags){Finish(p,(flags&1)!=0);return p;}
REIMPL_REPLACE(0x1404d2960,Delete_Free_Store);
REIMPL_REPLACE(0x1404d294c,Delete_Listener);
REIMPL_REPLACE(0x1404d3a70,Base_Type);
REIMPL_REPLACE(0x140690460,Delete_Space);
REIMPL_REPLACE(0x140690450,Delete_Listener);
REIMPL_REPLACE(0x1406905b0,Space_Type);
REIMPL_REPLACE(0x1406909c0,Delete_Land);
REIMPL_REPLACE(0x1406909b0,Delete_Listener);
REIMPL_REPLACE(0x140690be0,Land_Type);
}
