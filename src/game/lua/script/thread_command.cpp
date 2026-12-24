#include "game/lua/script/thread_command.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_qv/leaf_api_qv.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/lua/lua_ac/leaf_api_lua_ac.hpp"
#include "game/lua/lua_aj/leaf_api_lua_aj.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"
namespace {
using engine::lua::User_Call;
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return engine::lua::Thread_Command_Type();}
template<auto Method> std::uintptr_t Call(void* self,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(Method(static_cast<luascript::LuaUserVar*>(self),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
std::uintptr_t Kill(void* self,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return leaf::Kill_Lua_Thread_WB(self,reinterpret_cast<void*>(script),reinterpret_cast<void*>(args));}
std::uintptr_t Kill_All(void* self,std::uintptr_t script,std::uintptr_t,std::uintptr_t){return leaf::Clear_Other_Lua_Threads_QV(self,reinterpret_cast<void*>(script));}
struct Method_Table {engine::lua::User_Method_Table Base;User_Call Extra[5];};
static_assert(sizeof(Method_Table)==24*8 && offsetof(Method_Table,Extra)==19*8);
const auto& Table(){static const auto table=[] {Method_Table t{engine::lua::User_Table(),{Call<leaf::LuaGetThreadID_Function_Call>,Call<leaf::LuaCreateThread_Get_Name>,Kill_All,Kill,Call<leaf::LuaCreateThread_Is_Thread_Active>}};t.Base.Descriptor=Descriptor;t.Base.Invoke=Call<leaf::LuaCreateThread_Function_Call>;return t;}();return table;}
struct Member {char Base[0x28];User_Call Method;void* Owner;std::uint8_t Bound;};
void Bind(void* owner,const char* name,User_Call callback){auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Method=callback;member->Owner=owner;member->Bound=0;leaf::Set_Named_Reference_TZ(owner,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
}
const void* engine::lua::Thread_Command_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void* engine::lua::Construct_Thread_Command(void* self){
 leaf::Construct_Lua_User_WI(self,0,1);*static_cast<const Method_Table**>(self)=&Table();
 try{
  Bind(self,"Create",reinterpret_cast<User_Call>(&leaf::Invoke_Create_Thread_RY));
  Bind(self,"Get_Current_ID",reinterpret_cast<User_Call>(&leaf::Forward_Lua_Slot_19_RZ));
  Bind(self,"Get_Name",reinterpret_cast<User_Call>(&leaf::Lua_Thread_Get_Name_SA));
  Bind(self,"Kill",leaf::Invoke_Lua_Thread_Slot_SC);
  Bind(self,"Kill_All",leaf::Dispatch_Kill_All_Or_Produce_Force_SB);
  Bind(self,"Is_Thread_Active",leaf::Lua_Form_Units_Or_Thread_Active_SD);
 }catch(...){Destroy_User_Value(self,0,0x28);throw;}
 return self;
}
void* engine::lua::New_Thread_Command(){void* self=game_stl::Game_New(0x28);try{return Construct_Thread_Command(self);}catch(...){game_stl::Game_Delete(self,0x28);throw;}}

void engine::lua::Initialize_Thread_Handler(lua50::lua_State* main,lua50::lua_State* thread){
 const int status=leaf::luaD_rawrunprotected(thread,+[](lua50::lua_State* state,void*){leaf::lua_pushcclosure(state,Alert_Handler(),0);},nullptr);
 if(status){
  // Main-state recovery reads its own top[-1], not the coroutine's stack.
  if(status==lua50::LUA_ERRRUN || status==lua50::LUA_ERRSYNTAX)leaf::lua_xmove(thread,main,1);
  leaf::luaD_throw(main,status);
 }
}
