#include "formation_status.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "blocking_status.hpp"
#include "user_value.hpp"
#include "script_proxy.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
namespace engine::lua {
namespace {
struct Status {char Base[0x28];luascript::LuaVar* Target;void* Listener;void* Chain;game_stl::Vector<std::int32_t> Members;luascript::LuaVar* Reference;};
struct Table {User_Method_Table Base;User_Call Finished,Result;};
struct Listener {void*(*Delete)(void*,std::uint32_t);std::uintptr_t(*Receive)(void*,void*,std::int32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Status)==0x60&&offsetof(Status,Listener)==0x30&&offsetof(Status,Members)==0x40&&offsetof(Status,Reference)==0x58);
static_assert(sizeof(Table)==21*8&&sizeof(Listener)==24);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x60);}};
thread_local Destruction* Destruction::Active=nullptr;
const void* Descriptor(void*){return Formation_Status_Type();}
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Query_Dword_Vector_Empty_TQ(p));}
std::uintptr_t Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Held_Lua_Value_TO(p));}
std::uint32_t Save(void* p,void* s,void* w){return leaf::FormationBlockStatus_Save_YW(p,s,w);}
std::uint32_t Load(void* p,void* s,void* r){return leaf::Load_Saved_Value_Vector_WE(p,s,r);}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Formation_Status(static_cast<char*>(p)-0x30,flags);}
bool True(void*){return true;}
// Landing shares the formation status layout, result, completion query and
// serialization. Its descriptor and the listener's signal protocol differ.
const void* Land_Descriptor(void*){return Land_Units_Status_Type();}
std::uintptr_t Land_Signal(void* self,void* source,std::int32_t code,void*) {
    return leaf::Handle_Target_Signal_RS(self,source,static_cast<std::uint32_t>(code));
}
const Listener land_listener{Delete_Listener,Land_Signal,True};
const Listener listener{Delete_Listener,leaf::FormationBlockStatus_Receive_Signal_MO,True};
const Table& Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Finished,Result};t.Base.Delete=Delete_Formation_Status;t.Base.Descriptor=Descriptor;t.Base.B=Save;t.Base.C=Load;return t;}();return table;}
}
const void* Formation_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
void* Construct_Formation_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Status*>(p);s->Chain=nullptr;s->Members={};s->Reference=nullptr;*static_cast<const Table**>(p)=&Methods();s->Listener=const_cast<Listener*>(&listener);return p;}
const void* Land_Units_Status_Type() noexcept {
    struct Type {std::uint64_t Id;const void* Parent;};
    static const Type type{0,Blocking_Status_Type()};
    return &type;
}
void* Construct_Land_Units_Status(void* p) {
    static const Table methods=[] {auto t=Methods();t.Base.Descriptor=Land_Descriptor;return t;}();
    Construct_Formation_Status(p);
    *static_cast<const Table**>(p)=&methods;
    static_cast<Status*>(p)->Listener=const_cast<Listener*>(&land_listener);
    return p;
}
void* Delete_Formation_Status(void* p,std::uint32_t flags){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Status*>(p);
 if(s->Reference)s->Reference->Release();game_stl::Free_Storage(&s->Members);
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->Target)s->Target->Release();Destroy_User_Base(p);return p;
}
}
