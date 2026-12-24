#include "space_ambush_status.hpp"
#include "blocking_status.hpp"
#include "user_value.hpp"
#include "script_proxy.hpp"
#include "lua_script.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include <bit>
#include <cstddef>
namespace {
struct Type {std::uint64_t Unused;const void* Parent;};
struct Status {
 char Base[0x28];luascript::LuaVar* Force;void* Listener;void* Chain;
 std::uint32_t Start;std::uint16_t Flags,Padding46;void* Target;
 std::int32_t Direction;std::uint32_t Phase;float Distance;std::uint32_t Padding5c;
 void* First;void* Second;
};
static_assert(sizeof(Status)==0x70&&offsetof(Status,Force)==0x28&&offsetof(Status,Listener)==0x30);
static_assert(offsetof(Status,Chain)==0x38&&offsetof(Status,Start)==0x40&&offsetof(Status,Flags)==0x44);
static_assert(offsetof(Status,Target)==0x48&&offsetof(Status,Direction)==0x50&&offsetof(Status,Phase)==0x54);
static_assert(offsetof(Status,Distance)==0x58&&offsetof(Status,First)==0x60&&offsetof(Status,Second)==0x68);
struct Table {engine::lua::User_Method_Table Base;engine::lua::User_Call Finished,Result;};
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::int32_t);bool(*Enabled)(void*);};
static_assert(sizeof(Table)==21*8&&sizeof(Listener)==3*8);
std::uint32_t Save(void* p,void* context,void* out){return leaf::SpaceAmbushBlockStatus_Save(p,context,out);}
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Poll_Group_Move_Result_AAD(p));}
std::uintptr_t Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Flag44_TF(p));}
void* Delete_Listener(void* p,std::uint32_t flags){return engine::lua::Delete_Space_Ambush_Status(static_cast<char*>(p)-0x30,flags);}
bool Enabled(void*){return true;}
const Listener listener{Delete_Listener,leaf::Space_Movement_Receive_Signal_ZD,Enabled};
const Table& Methods(){static const Table table=[] {
 // The original ambush table inherits User's PoolSafe, unlike base BlockingStatus.
 Table t{engine::lua::User_Table(),Finished,Result};t.Base.Delete=engine::lua::Delete_Space_Ambush_Status;
 t.Base.Descriptor=engine::lua::Space_Ambush_Status_Descriptor;t.Base.B=Save;t.Base.C=leaf::Load_State_Chunks_UD;return t;
}();return table;}
struct Destruction {
 void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;
 Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}
 ~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x70);}
};
thread_local Destruction* Destruction::Active=nullptr;
}
const void* engine::lua::Space_Ambush_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
const void* engine::lua::Space_Ambush_Status_Descriptor(void*){return Space_Ambush_Status_Type();}
void* engine::lua::Construct_Space_Ambush_Status(void* p){
 Construct_Blocking_Status(p);auto* s=static_cast<Status*>(p);s->Listener=const_cast<Listener*>(&listener);s->Chain=nullptr;
 s->Start=0;s->Flags=0;s->Target=nullptr;s->Direction=-1;s->Phase=0;s->Distance=std::bit_cast<float>(0x5d5e0b6bu);s->First=s->Second=nullptr;
 // Original construction leaves +46..47 and +5c..5f unwritten.
 *static_cast<const Table**>(p)=&Methods();return p;
}
void* engine::lua::New_Space_Ambush_Status(std::int32_t type){
 void* p=game_stl::Game_New(0x70);try{Construct_Space_Ambush_Status(p);}catch(...){game_stl::Game_Delete(p,0x70);throw;}
 static_cast<luascript::LuaUserVar*>(p)->Pool_Index=type;return p;
}
void* engine::lua::Delete_Space_Ambush_Status(void* p,std::uint32_t flags){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Status*>(p);*static_cast<const Table**>(p)=&Methods();s->Listener=const_cast<Listener*>(&listener);
 using Delete=void*(*)(void*,std::uint32_t);
 if(s->First)(*static_cast<Delete**>(s->First))[1](s->First,1);s->First=nullptr;
 if(s->Second)(*static_cast<Delete**>(s->Second))[1](s->Second,1);s->Second=nullptr;
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->Force)s->Force->Release();Destroy_User_Base(p);return p;
}
