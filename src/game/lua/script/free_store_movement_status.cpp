#include "free_store_movement_status.hpp"
#include "blocking_status.hpp"
#include "user_value.hpp"
#include "script_proxy.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
namespace engine::lua {
namespace {
struct Status {char Base[0x28];luascript::LuaVar* Target;void* Listener;void* Chain;std::uint8_t Done,NeedsUpdate,Padding[6];luascript::LuaVar* Fleet;luascript::LuaVar* Destination;void* Player;std::uint32_t Threshold,Trailing;};
struct Table {User_Method_Table Base;User_Call Finished,Result;};
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::uint32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Status)==0x68&&offsetof(Status,Listener)==0x30&&offsetof(Status,Done)==0x40&&offsetof(Status,Fleet)==0x48&&offsetof(Status,Player)==0x58&&offsetof(Status,Threshold)==0x60);
static_assert(sizeof(Table)==21*8&&sizeof(Listener)==24);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x68);}};
thread_local Destruction* Destruction::Active=nullptr;
const void* Descriptor(void*){return Free_Store_Movement_Status_Type();}
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Next_Hop_Bool_UX(p));}
std::uintptr_t Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Collect_Referenced_Object_TX(p));}
std::uint32_t Save(void* p,void* s,void* w){return leaf::Save_Command_References_YV(p,s,w);}
std::uint32_t Load(void* p,void* s,void* r){return leaf::Load_Serialized_Block_WI(p,s,r);}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Free_Store_Movement_Status(static_cast<char*>(p)-0x30,flags);}
bool True(void*){return true;}
void Receive(void* p,void* object,std::uint32_t signal,void*){leaf::FreeStore_Receive_Movement_Signal_SS(p,object,signal);}
const Listener listener{Delete_Listener,Receive,True};
const Table& Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Finished,Result};t.Base.Delete=Delete_Free_Store_Movement_Status;t.Base.Descriptor=Descriptor;t.Base.B=Save;t.Base.C=Load;return t;}();return table;}
}
const void* Free_Store_Movement_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
void* Construct_Free_Store_Movement_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Status*>(p);s->Chain=nullptr;s->Done=0;s->NeedsUpdate=0;s->Fleet=nullptr;s->Destination=nullptr;s->Player=nullptr;s->Threshold=0;*static_cast<const Table**>(p)=&Methods();s->Listener=const_cast<Listener*>(&listener);return p;}
void* Delete_Free_Store_Movement_Status(void* p,std::uint32_t flags){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Status*>(p);
 if(s->Destination)s->Destination->Release();if(s->Fleet)s->Fleet->Release();
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->Target)s->Target->Release();Destroy_User_Base(p);return p;
}
}
