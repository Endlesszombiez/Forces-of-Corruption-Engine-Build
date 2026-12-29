#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_mk/leaf_api_mk.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/lua/script/invasion_status.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/lua/script/desire_status.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "script_proxy.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/lua/lua_ac/leaf_api_lua_ac.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include <cstring>
#include "game/leaf/leaf_lc/leaf_api_lc.hpp"
namespace {
using engine::lua::User_Call;
struct Type {std::uint64_t Unused;const void* Parent;};
struct Status {char Base[0x28];luascript::LuaVar* Callback;};
static_assert(sizeof(Status)==0x30 && offsetof(Status,Callback)==0x28);
struct Table {engine::lua::User_Method_Table Base;User_Call Finished,Result;};
static_assert(sizeof(Table)==21*8);
const void* Descriptor(void*){return engine::lua::Blocking_Status_Type();}
const void* Forever_Descriptor(void*){return engine::lua::Blocking_Status_Type(true);}
std::uintptr_t True(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaUserVar_Is_Pool_Safe(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t False(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_False_TT());}
luascript::LuaTable* Pool_False(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
std::uintptr_t Null(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return 0;} // Recovered 14017d070 returns null.
std::uintptr_t Self(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaFOWRevealCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uint32_t Save(void* p,void* s,void* w){return leaf::Write_Chunk_With_Callback(p,s,w);}
std::uint32_t Load(void* p,void* s,void* r){return leaf::Walk_Chunks_With_Callback_LF_Entry(p,s,r);}
std::uint32_t Forever_Save(void* p,void* s,void* w){auto* out=static_cast<ChunkWriterClass*>(w);const auto begin=out->Begin_Chunk(0);const auto saved=Save(p,s,w);const auto end=out->End_Chunk();return begin & saved & end;}
std::uint32_t Forever_Load(void* p,void* s,void* r){return leaf::Read_Chunk_Sequence_RJ(p,s,r);}
const Table& Methods(bool forever){
 static const Table base=[] {Table t{engine::lua::User_Table(),True,True};t.Base.Delete=engine::lua::Delete_Blocking_Status;t.Base.Descriptor=Descriptor;t.Base.B=Save;t.Base.C=Load;t.Base.PoolSafe=Pool_False;return t;}();
 static const Table derived=[] {auto t=base;t.Base.Descriptor=Forever_Descriptor;t.Base.Invoke=Self;t.Base.B=Forever_Save;t.Base.C=Forever_Load;t.Finished=False;t.Result=Null;return t;}();
 return forever?derived:base;
}
struct Member {char Base[0x28];User_Call Method;void* Owner;std::uint8_t Bound;};
void Bind(void* owner,const char* name,User_Call callback){auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Method=callback;member->Owner=owner;member->Bound=0;leaf::Set_Named_Reference_TZ(owner,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
}
const void* engine::lua::Blocking_Status_Type(bool forever) noexcept{static const Type base{0,User_Type()},derived{0,&base};return forever?&derived:&base;}
void* engine::lua::Construct_Blocking_Status(void* self,bool forever){
 leaf::Construct_Lua_User_WI(self,0,1);static_cast<Status*>(self)->Callback=nullptr;*static_cast<const Table**>(self)=&Methods(false);
 try{Bind(self,"IsFinished",reinterpret_cast<User_Call>(&leaf::Forward_Lua_Slot_19_RZ));Bind(self,"Result",reinterpret_cast<User_Call>(&leaf::Lua_Thread_Get_Name_SA));}
 catch(...){Destroy_User_Value(self,0,0x30);throw;}
 *static_cast<const Table**>(self)=&Methods(forever);return self;
}
void* engine::lua::New_Blocking_Status(std::uint32_t type,bool forever){void* self=game_stl::Game_New(0x30);try{Construct_Blocking_Status(self,forever);}catch(...){game_stl::Game_Delete(self,0x30);throw;}*reinterpret_cast<std::uint32_t*>(static_cast<char*>(self)+0x20)=type;return self;}
void* engine::lua::Delete_Blocking_Status(void* self,std::uint32_t flags){if(auto* callback=static_cast<Status*>(self)->Callback)callback->Release();return Destroy_User_Value(self,flags,0x30);}
void engine::lua::Publish_Block_Forever(void* script){Publish_Startup_Builtin(script,New_Blocking_Status(0x80d,true),"BlockForever");}

const engine::lua::User_Method_Table& engine::lua::Blocking_Status_Table() noexcept{return Methods(false).Base;}

const void* engine::lua::Bink_Movie_Status_Type() noexcept {
    static const Type type{0, Blocking_Status_Type()};
    return &type;
}
namespace {
const void* Bink_Movie_Descriptor(void*) { return engine::lua::Bink_Movie_Status_Type(); }
std::uintptr_t Bink_Movie_Finished(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Query_No_Active_Object_TJ());
}
}

void* engine::lua::New_Bink_Movie_Status(std::int32_t type) {
    // No extra fields. Keep the base callback, serialization and pool policy.
    static const Table methods = [] {
        Table table{Blocking_Status_Table(), Bink_Movie_Finished, Null};
        table.Base.Descriptor = Bink_Movie_Descriptor;
        return table;
    }();
    void* status = New_Blocking_Status(type);
    *static_cast<const Table**>(status) = &methods;
    return status;
}

namespace {
const void* Lightning_Descriptor(void*){return engine::lua::Lightning_Status_Type();}
std::uintptr_t Lightning_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Object_Dead_TF(p));}
const Table& Lightning_Methods(){static const Table table=[] {Table t{engine::lua::Blocking_Status_Table(),Lightning_Finished,Null};t.Base.Delete=leaf::LightningEffectBlockStatus_Delete_ME;t.Base.Descriptor=Lightning_Descriptor;t.Base.Invoke=Null;return t;}();return table;}
}
const void* engine::lua::Lightning_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
void* engine::lua::New_Lightning_Status(std::uint32_t type){
 void* p=game_stl::Game_New(0x38);std::memset(p,0,0x38);
 try{Construct_Blocking_Status(p);}catch(...){game_stl::Game_Delete(p,0x38);throw;}
 *static_cast<const Table**>(p)=&Lightning_Methods();static_cast<luascript::LuaUserVar*>(p)->Pool_Index=type;return p;
}

namespace {
const void* Budget_Descriptor(void*){return engine::lua::Budget_Status_Type();}
std::uint32_t Budget_Save(void* p,void* s,void* out){return leaf::BudgetBlockStatus_Save(p,s,out);}
std::uintptr_t Budget_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Budget_Threshold_TF(p));}
void* Delete_Budget_Status(void* p,std::uint32_t flags){if(auto* callback=static_cast<Status*>(p)->Callback)callback->Release();return engine::lua::Destroy_User_Value(p,flags,0x48);}
const Table& Budget_Methods(){static const Table table=[] {Table t{engine::lua::Blocking_Status_Table(),Budget_Finished,Null};t.Base.Delete=Delete_Budget_Status;t.Base.Descriptor=Budget_Descriptor;t.Base.Invoke=Null;t.Base.B=Budget_Save;t.Base.C=leaf::BudgetBlockStatus_Load;return t;}();return table;}
}
const void* engine::lua::Budget_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
void* engine::lua::New_Budget_Status(std::int32_t type){
 void* p=game_stl::Game_New(0x48);std::memset(p,0,0x48);
 try{Construct_Blocking_Status(p);}catch(...){game_stl::Game_Delete(p,0x48);throw;}
 *static_cast<const Table**>(p)=&Budget_Methods();static_cast<luascript::LuaUserVar*>(p)->Pool_Index=type;return p;
}

namespace {
struct Tactical_Build_Status {char Base[0x30];void* Listener;void* Chain;void* Objects;};
struct Tactical_Build_Listener {void*(*Delete)(void*,std::uint32_t);void(*Removed)(void*,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Tactical_Build_Status)==0x48&&offsetof(Tactical_Build_Status,Objects)==0x40);
struct Tactical_Build_Destruction {void* Self;bool Remove;Tactical_Build_Destruction* Previous;static thread_local Tactical_Build_Destruction* Active;Tactical_Build_Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Tactical_Build_Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x48);}};
thread_local Tactical_Build_Destruction* Tactical_Build_Destruction::Active=nullptr;
std::uint32_t Tactical_Build_Save(void* p,void* s,void* w){return leaf::TacticalBuildBlockStatus_Save(p,s,w);}
std::uint32_t Tactical_Build_Load(void* p,void* s,void* r){return leaf::Load_Multi_Object_References_TM(p,s,r);}
std::uintptr_t Tactical_Build_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Empty_List_TT(p));}
void* Delete_Tactical_Build_Listener(void* p,std::uint32_t flags){return engine::lua::Delete_Tactical_Build_Status(static_cast<char*>(p)-0x30,flags);}
bool Tactical_Build_True(void*){return true;}
const Tactical_Build_Listener tactical_build_listener{Delete_Tactical_Build_Listener,leaf::TacticalBuildBlockStatus_Object_Removed,Tactical_Build_True};
const Table& Tactical_Build_Methods(){static const Table table=[] {Table t{engine::lua::Blocking_Status_Table(),Tactical_Build_Finished,True};t.Base.Delete=engine::lua::Delete_Tactical_Build_Status;t.Base.Descriptor=engine::lua::Tactical_Build_Status_Descriptor;t.Base.B=Tactical_Build_Save;t.Base.C=Tactical_Build_Load;return t;}();return table;}
}
const void* engine::lua::Tactical_Build_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
const void* engine::lua::Tactical_Build_Status_Descriptor(void*){return Tactical_Build_Status_Type();}
void* engine::lua::Construct_Tactical_Build_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Tactical_Build_Status*>(p);s->Listener=const_cast<Tactical_Build_Listener*>(&tactical_build_listener);s->Chain=nullptr;s->Objects=nullptr;*static_cast<const Table**>(p)=&Tactical_Build_Methods();return p;}
void* engine::lua::New_Tactical_Build_Status(std::int32_t type){void* p=game_stl::Game_New(0x48);try{Construct_Tactical_Build_Status(p);}catch(...){game_stl::Game_Delete(p,0x48);throw;}*reinterpret_cast<std::int32_t*>(static_cast<char*>(p)+0x20)=type;return p;}
void* engine::lua::Delete_Tactical_Build_Status(void* p,std::uint32_t flags){for(auto* d=Tactical_Build_Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}Tactical_Build_Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Tactical_Build_Status*>(p);*static_cast<const Table**>(p)=&Tactical_Build_Methods();s->Listener=const_cast<Tactical_Build_Listener*>(&tactical_build_listener);
 // Attach_New_GameObject_List and load each allocate this private non-reference list.
 if(s->Objects){using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(s->Objects))[1](s->Objects,1);s->Objects=nullptr;}
 return leaf::InvasionBlockStatus_Delete_ME(p,0);}

namespace {
struct Base_Level_Status {
    Status Base;
    void* Planet;
    std::uint8_t Ground;
    std::int32_t Level;
};
static_assert(sizeof(Base_Level_Status)==0x40 && offsetof(Base_Level_Status,Planet)==0x30 &&
              offsetof(Base_Level_Status,Ground)==0x38 && offsetof(Base_Level_Status,Level)==0x3c);
const void* Base_Level_Descriptor(void*) { return engine::lua::Base_Level_Status_Type(); }
template<class T> void* Delete_Goal_Status(void* p,std::uint32_t flags) {
    if(auto* callback=static_cast<T*>(p)->Base.Callback)callback->Release();
    return engine::lua::Destroy_User_Value(p,flags,sizeof(T));
}
std::uint32_t Base_Level_Save(void* p,void* script,void* writer) {
    return leaf::BaseBlockStatus_Save(p,script,writer);
}
std::uintptr_t Base_Level_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Test_Task_Force_Count_TO(p));
}
const Table& Base_Level_Methods() {
    static const Table table=[] {
        Table t{engine::lua::Blocking_Status_Table(),Base_Level_Finished,True};
        t.Base.Delete=Delete_Goal_Status<Base_Level_Status>;
        t.Base.Descriptor=Base_Level_Descriptor;
        t.Base.B=Base_Level_Save;
        t.Base.C=[](void* p,void* context,void* reader){
            auto result=leaf::BaseBlockStatus_Load(p,context,reader);
            if(engine::development::Background()&&engine::development::Environment("EAW_FORK_BYSS_ASSAULT")=="1"){
                auto* status=static_cast<Base_Level_Status*>(p);
                std::fprintf(stderr,"Fork assault base status: loaded=%u level=%d ground=%u planet_ref=%u\n",
                    result,status->Level,unsigned(status->Ground),unsigned(status->Planet!=nullptr));
            }
            return result;
        };
        return t;
    }();
    return table;
}
template<class T> T* New_Goal_Status(std::uint32_t type,const Table& methods) {
    auto* status=static_cast<T*>(game_stl::Game_New(sizeof(T)));
    std::memset(status,0,sizeof(T));
    try { engine::lua::Construct_Blocking_Status(status); }
    catch(...) { game_stl::Game_Delete(status,sizeof(T)); throw; }
    *reinterpret_cast<const Table**>(status)=&methods;
    reinterpret_cast<luascript::LuaUserVar*>(status)->Pool_Index=type;
    return status;
}
}
const void* engine::lua::Base_Level_Status_Type() noexcept {
    static const Type type{0,Blocking_Status_Type()};
    return &type;
}
void* engine::lua::New_Base_Level_Status(std::int32_t type) {
    return New_Goal_Status<Base_Level_Status>(type,Base_Level_Methods());
}

namespace {
// The target system, goal and location are borrowed references. The Lua
// callback in the blocking status base is the only retained object.
struct Desire_Status {
    Status Base;
    std::int32_t Expiration;
    void *Targets, *Goal, *Location;
    float Bonus;
};
static_assert(sizeof(Desire_Status)==0x58 && offsetof(Desire_Status,Expiration)==0x30 &&
              offsetof(Desire_Status,Targets)==0x38 && offsetof(Desire_Status,Bonus)==0x50);
const void* Desire_Descriptor(void*) { return engine::lua::Desire_Status_Type(); }
std::uint32_t Desire_Save(void* p,void* script,void* writer) {
    return leaf::GiveDesireBlockStatus_Save(p,script,writer);
}
std::uintptr_t Desire_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Return_Goal_Threshold_Bool_TV(p));
}
const Table& Desire_Methods() {
    static const Table table=[] {
        Table t{engine::lua::Blocking_Status_Table(),Desire_Finished,Null};
        t.Base.Delete=Delete_Goal_Status<Desire_Status>;
        t.Base.Descriptor=Desire_Descriptor;
        t.Base.B=Desire_Save;
        t.Base.C=leaf::Load_Named_Reference_Status_VA;
        return t;
    }();
    return table;
}
}
const void* engine::lua::Desire_Status_Type() noexcept {
    static const Type type{0,Blocking_Status_Type()};
    return &type;
}
void* engine::lua::New_Desire_Status(std::uint32_t type) {
    return New_Goal_Status<Desire_Status>(type,Desire_Methods());
}

namespace {
// The invasion listener is a secondary base. Its signal receiver expects
// the listener address, while Lua calls use the enclosing status object.
struct Invasion_Listener {
    void* (*Delete)(void*,std::uint32_t);
    void (*Receive)(void*,std::uintptr_t,std::uint32_t,void*);
    bool (*Enabled)(void*);
};
struct Invasion_Status {
    Status Base;
    const Invasion_Listener* Listener;
    void* Chain;
    std::uint8_t Result,Finished;
};
static_assert(sizeof(Invasion_Status)==0x48 && offsetof(Invasion_Status,Listener)==0x30 &&
              offsetof(Invasion_Status,Result)==0x40 && offsetof(Invasion_Status,Finished)==0x41);
const void* Invasion_Descriptor(void*) { return engine::lua::Invasion_Status_Type(); }
void* Delete_Invasion(void* p,std::uint32_t flags) {
    for(auto* d=Tactical_Build_Destruction::Active;d;d=d->Previous) {
        if(d->Self==p) { d->Remove|=(flags&1)!=0; return p; }
    }
    Tactical_Build_Destruction scope(p,(flags&1)!=0);
    return leaf::InvasionBlockStatus_Delete_ME(p,0);
}
void* Delete_Invasion_Listener(void* p,std::uint32_t flags) {
    return Delete_Invasion(static_cast<char*>(p)-offsetof(Invasion_Status,Listener),flags);
}
const Invasion_Listener invasion_listener{Delete_Invasion_Listener,leaf::Handle_Invasion_Signal_ZB,Tactical_Build_True};
std::uint32_t Invasion_Save(void* p,void* s,void* w) { return leaf::InvasionBlockStatus_Save(p,s,w); }
std::uintptr_t Invasion_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Return_Enabled_Bool_TV(p));
}
std::uintptr_t Invasion_Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Return_Owner_Flag_TK(p));
}
const Table& Invasion_Methods() {
    static const Table table=[] {
        Table t{engine::lua::Blocking_Status_Table(),Invasion_Finished,Invasion_Result};
        t.Base.Delete=Delete_Invasion;
        t.Base.Descriptor=Invasion_Descriptor;
        t.Base.B=Invasion_Save;
        t.Base.C=[](void* p,void* context,void* reader){
            auto result=leaf::InvasionBlockStatus_Load(p,context,reader);
            if(engine::development::Background()&&engine::development::Environment("EAW_FORK_BYSS_ASSAULT")=="1"){
                auto* status=static_cast<Invasion_Status*>(p);
                std::fprintf(stderr,"Fork assault invasion status: loaded=%u finished=%u result=%u\n",
                    result,unsigned(status->Finished),unsigned(status->Result));
            }
            return result;
        };
        return t;
    }();
    return table;
}
}
const void* engine::lua::Invasion_Status_Type() noexcept {
    static const Type type{0,Blocking_Status_Type()};
    return &type;
}
void* engine::lua::Construct_Invasion_Status(void* p) {
    Construct_Blocking_Status(p);
    auto* status=static_cast<Invasion_Status*>(p);
    status->Listener=&invasion_listener;
    status->Chain=nullptr;
    status->Finished=status->Result=0;
    *static_cast<const Table**>(p)=&Invasion_Methods();
    return p;
}
void* engine::lua::New_Invasion_Status(std::int32_t type) {
    void* p=game_stl::Game_New(sizeof(Invasion_Status));
    try { Construct_Invasion_Status(p); }
    catch(...) { game_stl::Game_Delete(p,sizeof(Invasion_Status)); throw; }
    *reinterpret_cast<std::int32_t*>(static_cast<char*>(p)+0x20)=type;
    return p;
}

namespace {
struct Ability_Status {char Base[0x30];void* Listener;void* Chain;std::int32_t Pending;};
struct Ability_Listener {void*(*Delete)(void*,std::uint32_t);std::uintptr_t(*Detach)(void*,void*);bool(*Enabled)(void*);};
static_assert(sizeof(Ability_Status)==0x48&&offsetof(Ability_Status,Pending)==0x40);
std::uint32_t Ability_Save(void* p,void* s,void* w){return leaf::AbilityBlockStatus_Save(p,s,w);}
std::uintptr_t Ability_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Is_Idle_TR(p));}
void* Delete_Ability_Listener(void* p,std::uint32_t flags){return engine::lua::Delete_Ability_Status(static_cast<char*>(p)-0x30,flags);}
const Ability_Listener ability_listener{Delete_Ability_Listener,leaf::AbilityBlockStatus_Detach_RD,Tactical_Build_True};
const Table& Ability_Methods(){static const Table table=[] {Table t{engine::lua::Blocking_Status_Table(),Ability_Finished,Null};t.Base.Delete=engine::lua::Delete_Ability_Status;t.Base.Descriptor=engine::lua::Ability_Status_Descriptor;t.Base.B=Ability_Save;t.Base.C=leaf::AbilityBlockStatus_Load;return t;}();return table;}
}
const void* engine::lua::Ability_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
const void* engine::lua::Ability_Status_Descriptor(void*){return Ability_Status_Type();}
void* engine::lua::Construct_Ability_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Ability_Status*>(p);s->Listener=const_cast<Ability_Listener*>(&ability_listener);s->Chain=nullptr;s->Pending=0;*static_cast<const Table**>(p)=&Ability_Methods();return p;}
void* engine::lua::New_Ability_Status(std::int32_t type){void* p=game_stl::Game_New(0x48);try{Construct_Ability_Status(p);}catch(...){game_stl::Game_Delete(p,0x48);throw;}*reinterpret_cast<std::int32_t*>(static_cast<char*>(p)+0x20)=type;return p;}
void* engine::lua::Delete_Ability_Status(void* p,std::uint32_t flags){for(auto* d=Tactical_Build_Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}Tactical_Build_Destruction scope(p,(flags&1)!=0);return leaf::InvasionBlockStatus_Delete_ME(p,0);}

namespace {
struct Explore_Status {char Base[0x28];luascript::LuaVar* Force;void* Listener;void* Chain;void* Objects;void* Target;std::uint8_t Move,Done,Padding[2];std::uint32_t Start;};
static_assert(sizeof(Explore_Status)==0x58&&offsetof(Explore_Status,Listener)==0x30&&offsetof(Explore_Status,Move)==0x50);
struct Explore_Listener {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::uint32_t);bool(*Enabled)(void*);};
struct Explore_Destruction {void* Self;bool Remove;Explore_Destruction* Previous;static thread_local Explore_Destruction* Active;Explore_Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Explore_Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x58);}};
thread_local Explore_Destruction* Explore_Destruction::Active=nullptr;
void* Delete_Explore_Listener(void* p,std::uint32_t flags){return engine::lua::Delete_Explore_Status(static_cast<char*>(p)-0x30,flags);}
const Explore_Listener explore_listener{Delete_Explore_Listener,leaf::ExploreAreaBlockStatus_Receive_Signal,Tactical_Build_True};
std::uint32_t Explore_Save(void* p,void* s,void* out){return leaf::ExploreAreaBlockStatus_Save(p,s,out);}
std::uintptr_t Explore_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Movement_Flag_AAC(p));}
const Table& Explore_Methods(){static const Table table=[] {Table t{engine::lua::Blocking_Status_Table(),Explore_Finished,True};t.Base.Delete=engine::lua::Delete_Explore_Status;t.Base.Descriptor=engine::lua::Explore_Status_Descriptor;t.Base.B=Explore_Save;t.Base.C=leaf::Load_Block_Status_UH;return t;}();return table;}
}
const void* engine::lua::Explore_Status_Type() noexcept {static const Type type{0,Blocking_Status_Type()};return &type;}
const void* engine::lua::Explore_Status_Descriptor(void*){return Explore_Status_Type();}
void* engine::lua::Construct_Explore_Status(void* p){Construct_Blocking_Status(p);auto* s=static_cast<Explore_Status*>(p);s->Listener=const_cast<Explore_Listener*>(&explore_listener);s->Chain=nullptr;s->Objects=nullptr;s->Target=nullptr;s->Move=s->Done=0;s->Start=0;*static_cast<const Table**>(p)=&Explore_Methods();return p;}
void* engine::lua::New_Explore_Status(std::int32_t type){void* p=game_stl::Game_New(0x58);try{Construct_Explore_Status(p);}catch(...){game_stl::Game_Delete(p,0x58);throw;}*reinterpret_cast<std::int32_t*>(static_cast<char*>(p)+0x20)=type;return p;}
void* engine::lua::Delete_Explore_Status(void* p,std::uint32_t flags){
 for(auto* d=Explore_Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=(flags&1)!=0;return p;}
 Explore_Destruction scope(p,(flags&1)!=0);auto* s=static_cast<Explore_Status*>(p);*static_cast<const Table**>(p)=&Explore_Methods();s->Listener=const_cast<Explore_Listener*>(&explore_listener);
 using Delete=void*(*)(void*,std::uint32_t);if(s->Objects)(*static_cast<Delete**>(s->Objects))[1](s->Objects,1);s->Objects=nullptr;
 Install_Script_Proxy_Listener_Base(&s->Listener);reinterpret_cast<MultiLinkedListMember*>(&s->Listener)->Unlink_All();
 if(s->Force)s->Force->Release();Destroy_User_Base(p);return p;
}
REIMPL_REPLACE(0x1406b02c0,engine::lua::Explore_Status_Descriptor);

namespace {
std::uintptr_t Land_Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Release_Reservation_TQ(p));
}
std::uintptr_t Land_Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
    return reinterpret_cast<std::uintptr_t>(leaf::Consume_Cached_Result_TL(p));
}
std::uint32_t Land_Save(void* p,void* script,void* writer) {
    return leaf::Save_Small_Script_State_YZ(p,script,writer);
}
void* Delete_Land_Listener(void* p,std::uint32_t flags) {
    return leaf::ReinforceBlockStatus_Delete_MK(static_cast<char*>(p)-0x30,flags);
}
struct Land_Listener {
    void* (*Delete)(void*,std::uint32_t);
    void (*Receive)(void*,void*,std::uintptr_t,void*);
    bool (*Persist)(void*);
};
const Land_Listener land_listener{Delete_Land_Listener,leaf::Receive_Object_Array_ZV,Tactical_Build_True};
}
const void* engine::lua::Land_Reinforcement_Status_Type() noexcept {
    static const Type type{0,Blocking_Status_Type()};
    return &type;
}
const void* engine::lua::Land_Reinforcement_Descriptor(void*) { return Land_Reinforcement_Status_Type(); }
void engine::lua::Install_Land_Reinforcement_Status(void* p) {
    static const Table methods=[] {
        Table t{Blocking_Status_Table(),Land_Finished,Land_Result};
        t.Base.Delete=leaf::ReinforceBlockStatus_Delete_MK;
        t.Base.Descriptor=Land_Reinforcement_Descriptor;
        t.Base.B=Land_Save;
        t.Base.C=leaf::Load_Path_State_VT;
        return t;
    }();
    *static_cast<const Table**>(p)=&methods;
    *reinterpret_cast<const Land_Listener**>(static_cast<char*>(p)+0x30)=&land_listener;
}
