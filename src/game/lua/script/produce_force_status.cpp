#include "produce_force_status.hpp"
#include "blocking_status.hpp"
#include "user_value.hpp"
#include "script_proxy.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstring>
namespace engine::lua {
namespace {
struct Status {char Base[0x30];void* Listener;void* Chain;game_stl::Vector<void*> Tasks;};
struct Table {User_Method_Table Base;User_Call Finished,Result;};
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::int32_t,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Status)==0x58&&sizeof(Table)==21*8&&sizeof(Listener)==24);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x58);}};
thread_local Destruction* Destruction::Active=nullptr;
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Remove_Finished_Objects_TK(p));}
std::uintptr_t Result(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaUserVar_Is_Pool_Safe(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
std::uint32_t Save(void* p,void* s,void* w){return leaf::ProduceForceBlockStatus_Save_NP(p,s,w);}
std::uint32_t Load(void* p,void* s,void* r){return leaf::Load_Reference_Collection_TL(p,s,r);}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Produce_Force_Status(static_cast<char*>(p)-0x30,flags);}
void Receive(void*,void*,std::int32_t,void*){} // Shipped listener slot1 is an empty body.
bool True(void*){return true;}
const Listener listener{Delete_Listener,Receive,True};
const Table& Methods(){static const Table table=[] {Table t{Blocking_Status_Table(),Finished,Result};t.Base.Delete=Delete_Produce_Force_Status;t.Base.Descriptor=Produce_Force_Status_Descriptor;t.Base.B=Save;t.Base.C=Load;return t;}();return table;}
}
const void* Produce_Force_Status_Type() noexcept{struct Type {std::uint64_t Id;const void* Parent;};static const Type type{0,Blocking_Status_Type()};return &type;}
const void* Produce_Force_Status_Descriptor(void*){return Produce_Force_Status_Type();}
void Install_Produce_Force_Status_Tables(void* p){auto* status=static_cast<Status*>(p);*static_cast<const Table**>(p)=&Methods();status->Listener=const_cast<Listener*>(&listener);}
void* Construct_Produce_Force_Status(void* p){Construct_Blocking_Status(p);auto* status=static_cast<Status*>(p);status->Chain=nullptr;status->Tasks={};Install_Produce_Force_Status_Tables(p);return p;}
void* Delete_Produce_Force_Status(void* p,std::uint32_t flags){for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}Destruction scope(p,(flags&1)!=0);leaf::Destroy_Produce_Force_Status_Contents_UV(p);return p;}
}
