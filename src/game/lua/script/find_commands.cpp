#include "game/lua/script/find_commands.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include <cstring>
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
namespace {
using Kind=engine::lua::Find_Command;using engine::lua::User_Call;
struct Type {std::uint64_t Unused;const void* Parent;};
template<Kind K> const void* Descriptor(void*){return engine::lua::Find_Command_Type(K);}
std::uintptr_t Planet(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Find_Planet_WD(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));}
std::uintptr_t All(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::FindPlanetClass_Get_All_Planets(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t Target(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::FindTargetClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t Reachable(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Find_Target_YE(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));}
std::uintptr_t Best(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::FindTargetClass_Best_Of(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t StageArea(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Find_Stage_Area_YA(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));}
const engine::lua::User_Method_Table& Stage_Area_Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Descriptor=Descriptor<Kind::StageArea>;t.Invoke=StageArea;return t;}();return table;}
struct Table {engine::lua::User_Method_Table Base;User_Call All;};
static_assert(sizeof(Table)==20*8);
const Table& Planet_Table(){static const auto table=[] {Table t{engine::lua::User_Table(),All};t.Base.Descriptor=Descriptor<Kind::Planet>;t.Base.Invoke=Planet;return t;}();return table;}
const engine::lua::User_Method_Table& Target_Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Descriptor=Descriptor<Kind::Target>;t.Invoke=Target;return t;}();return table;}
struct Member {char Base[0x28];User_Call Method;void* Owner;std::uint8_t Bound;};
void Bind(void* owner,const char* name,User_Call callback){auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Method=callback;member->Owner=owner;member->Bound=0;leaf::Set_Named_Reference_TZ(owner,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
}
const void* engine::lua::Find_Command_Type(Find_Command kind) noexcept{static const Type planet{0,User_Type()},target{0,User_Type()},stage{0,User_Type()};return kind==Kind::Planet?&planet:kind==Kind::Target?&target:&stage;}
void* engine::lua::Construct_Find_Command(void* self,Find_Command kind){leaf::Construct_Lua_User_WI(self,0,1);
 *static_cast<const User_Method_Table**>(self)=kind==Kind::Planet?&Planet_Table().Base:kind==Kind::Target?&Target_Table():&Stage_Area_Table();
 try{if(kind==Kind::Planet)Bind(self,"Get_All_Planets",reinterpret_cast<User_Call>(&leaf::Forward_Lua_Slot_19_RZ));else if(kind==Kind::Target){Bind(self,"Reachable_Target",Reachable);Bind(self,"Best_Of",Best);}}
 catch(...){Destroy_User_Value(self,0,0x28);throw;}return self;
}
void* engine::lua::New_Find_Command(Find_Command kind){void* self=game_stl::Game_New(0x28);if(kind==Kind::StageArea)std::memset(self,0,0x28);try{return Construct_Find_Command(self,kind);}catch(...){game_stl::Game_Delete(self,0x28);throw;}}
void engine::lua::Publish_Find_Command(void* script,Find_Command kind,const char* name){Publish_Startup_Builtin(script,New_Find_Command(kind),name);}
