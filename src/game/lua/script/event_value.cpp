#include "game/lua/script/event_value.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/lua/lua_az/leaf_api_lua_az.hpp"
namespace {
struct Event {char Base[0x28];game_stl::Vector<game_stl::List> Events,Params;};
static_assert(sizeof(Event)==0x58 && offsetof(Event,Params)==0x40);
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return engine::lua::Event_Type();}
std::uintptr_t Pop(void* self,std::uintptr_t script,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::GetEvent_Pop_MB(self,reinterpret_cast<void*>(script)));}
std::uintptr_t Params(void* self,std::uintptr_t script,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::GetEvent_Params(static_cast<luascript::LuaUserVar*>(self),reinterpret_cast<void*>(script)));}
std::uint32_t Save(void* self,void* script,void* writer){return leaf::Save_Value_List_Pair_YV(self,script,writer);}
std::uint32_t Load(void* self,void* script,void* reader){return leaf::Load_Reference_List_Vectors_XS(self,script,reader);}
const auto& Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Delete=engine::lua::Delete_Event_Value;t.Descriptor=Descriptor;t.Invoke=Pop;t.B=Save;t.C=Load;return t;}();return table;}
struct Member {char Base[0x28];engine::lua::User_Call Method;void* Owner;std::uint8_t Bound;};
void Bind(void* self,const char* name,engine::lua::User_Call method){
 auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Method=method;member->Owner=self;member->Bound=0;leaf::Set_Named_Reference_TZ(self,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
}
const void* engine::lua::Event_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void* engine::lua::Construct_Event_Value(void* storage){
 leaf::Construct_Lua_User_WI(storage,0,1);auto* self=static_cast<Event*>(storage);self->Events={};self->Params={};*static_cast<const User_Method_Table**>(storage)=&Table();
 try{Bind(self,"Params",Params);Bind(self,"Reset",Reset_Event_Value);}
 catch(...){Delete_Event_Value(self,0);throw;}
 return self;
}
void* engine::lua::Delete_Event_Value(void* storage,std::uint32_t flags){
 auto* self=static_cast<Event*>(storage);leaf::Tidy_Reference_Lists_QD(&self->Params);leaf::Tidy_Reference_Lists_QD(&self->Events);Destroy_User_Base(self);if(flags&1)game_stl::Game_Delete(self,0x58);return self;
}
std::uintptr_t engine::lua::Reset_Event_Value(void* storage,std::uintptr_t,std::uintptr_t,std::uintptr_t){auto* self=static_cast<Event*>(storage);leaf::Resize_Reference_Lists_UC(&self->Events,0);leaf::Resize_Reference_Lists_UC(&self->Params,0);return 0;}
game_stl::List* engine::lua::Construct_Event_Lists(game_stl::List* first,std::uint64_t count){
 auto* end=first;
 try{for(;count;--count,++end){end->Head=nullptr;end->Size=0;auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18));head->Next=head;head->Prev=head;end->Head=head;}}
 catch(...){leaf::Destroy_Reference_List_Range_MC(first,end);throw;}
 return end;
}
