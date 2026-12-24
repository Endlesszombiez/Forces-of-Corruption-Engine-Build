#include "game/lua/script/thread_value.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct Map {char Bytes[0x40];};
struct Value {char Base[0x20];std::uint32_t Id,Padding;game_stl::Vector<Map> Maps;};
static_assert(sizeof(Value)==0x40 && offsetof(Value,Maps)==0x28);
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return engine::lua::Thread_Value_Type();}
std::uintptr_t Get(void* self,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Get_Thread_Value_WW(self,reinterpret_cast<void*>(script),reinterpret_cast<void*>(args)));}
std::uintptr_t Get_Member(void* self,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Get_Thread_Value_VZ(self,reinterpret_cast<void*>(script),reinterpret_cast<void*>(args)));}
std::uintptr_t Set(void* self,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return leaf::Set_Thread_Value_WD(self,reinterpret_cast<void*>(script),reinterpret_cast<void*>(args));}
std::uintptr_t Reset(void* self,std::uintptr_t,std::uintptr_t,std::uintptr_t){return engine::lua::Reset_Thread_Value(self);}
const auto& Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Delete=engine::lua::Delete_Thread_Value;t.Descriptor=Descriptor;t.Invoke=Get;t.B=leaf::Save_Script_Records_YY;t.C=leaf::Load_Lua_Map_Vector_VU;return t;}();return table;}
struct Member {char Base[0x28];engine::lua::User_Call Method;void* Owner;std::uint8_t Bound;};
void Bind(void* self,const char* name,engine::lua::User_Call method){auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Method=method;member->Owner=self;member->Bound=0;leaf::Set_Named_Reference_TZ(self,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
}
const void* engine::lua::Thread_Value_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void* engine::lua::New_Thread_Value(std::uint32_t id){auto* self=static_cast<Value*>(game_stl::Game_New(sizeof(Value)));bool ready=false;
 try{leaf::Construct_Lua_User_WI(self,0,1);ready=true;self->Maps={};*reinterpret_cast<const User_Method_Table**>(self)=&Table();Bind(self,"Get",Get_Member);Bind(self,"Set",Set);Bind(self,"Reset",Reset);self->Id=id;}
 catch(...){if(ready)Delete_Thread_Value(self,0);game_stl::Game_Delete(self,sizeof(Value));throw;}
 return self;
}
void* engine::lua::Construct_Thread_Maps(void* first,std::uint64_t count){auto* begin=static_cast<Map*>(first);auto* out=begin;
 try{for(;count;--count,++out)Initialize_Member_Map(out);}catch(...){for(auto* p=begin;p!=out;++p)Tidy_Member_Map(p);throw;}return out;
}
std::uint32_t engine::lua::Reset_Thread_Value(void* self){auto& v=static_cast<Value*>(self)->Maps;for(auto* p=v.First,*last=v.Last;p!=last;++p)Tidy_Member_Map(p);v.Last=v.First;return 0;}
void engine::lua::Tidy_Thread_Map_Vector(void* storage){auto* v=static_cast<game_stl::Vector<Map>*>(storage);for(auto* p=v->First,*last=v->Last;p!=last;++p)Tidy_Member_Map(p);if(v->First)game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Map));*v={};}
void* engine::lua::Delete_Thread_Value(void* self,std::uint32_t flags){Tidy_Thread_Map_Vector(&static_cast<Value*>(self)->Maps);Destroy_User_Base(self);if(flags&1)game_stl::Game_Delete(self,sizeof(Value));return self;}
