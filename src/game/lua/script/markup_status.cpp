#include "markup_status.hpp"
#include "blocking_status.hpp"
#include "user_value.hpp"
#include "script_proxy.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include <bit>
namespace engine::lua {
namespace {
struct Target {char Pad[0x80];double Markup;};
struct Status {char Base[0x28];luascript::LuaVar* Reference;void* Listener;void* Chain;float Amount;std::uint32_t Padding;game_stl::Vector<Target*> Targets;};
struct Table {User_Method_Table Base;User_Call Finished,Result;};
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::int32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Status)==0x60&&sizeof(Table)==21*8&&sizeof(Listener)==24);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x60);}};
thread_local Destruction* Destruction::Active=nullptr;
std::uintptr_t Finished(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_False_TT());}
std::uintptr_t Null(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return 0;}
std::uint32_t Save(void* p,void* s,void* w){return leaf::MarkupBlockStatus_Save(p,s,w);}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Markup_Status(static_cast<char*>(p)-0x30,flags);}
void Receive(void* p,void* target,std::int32_t,void*){leaf::MarkupBlockStatus_Clear_Reference_RB(p,target);}
bool True(void*){return true;}
const Listener listener{Delete_Listener,Receive,True};
const Table& Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Finished,Null};t.Base.Delete=Delete_Markup_Status;t.Base.Descriptor=Markup_Status_Descriptor;t.Base.B=Save;t.Base.C=leaf::Load_Nested_Reference_Collection_TL;return t;}();return table;}
}
const void* Markup_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
const void* Markup_Status_Descriptor(void*){return Markup_Status_Type();}
void* New_Markup_Status(std::uint32_t type){
 auto* p=static_cast<Status*>(game_stl::Game_New(sizeof(Status)));try{Construct_Blocking_Status(p);}catch(...){game_stl::Game_Delete(p,sizeof(Status));throw;}
 *reinterpret_cast<const Table**>(p)=&Methods();p->Listener=const_cast<Listener*>(&listener);p->Chain=nullptr;p->Amount=0;p->Padding=0;p->Targets={};reinterpret_cast<luascript::LuaUserVar*>(p)->Pool_Index=type;return p;
}
void* Delete_Markup_Status(void* value,std::uint32_t flags){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==value){d->Remove|=(flags&1)!=0;return value;}
 Destruction scope(value,(flags&1)!=0);auto* p=static_cast<Status*>(value);
 const float inverse=std::bit_cast<float>(std::bit_cast<std::uint32_t>(p->Amount)^0x80000000u);
 for(auto* target=p->Targets.First;target!=p->Targets.Last;++target)if(*target)(*target)->Markup=static_cast<double>(inverse)+(*target)->Markup;
 game_stl::Free_Storage(&p->Targets);Install_Script_Proxy_Listener_Base(&p->Listener);reinterpret_cast<MultiLinkedListMember*>(&p->Listener)->Unlink_All();
 if(p->Reference)p->Reference->Release();Destroy_User_Base(p);return value;
}
}
