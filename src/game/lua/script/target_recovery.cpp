#include "game/lua/script/target_recovery.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
namespace {
thread_local lua50::lua_State* invocation=nullptr;
[[noreturn]] void Raise(lua50::lua_State* state,int status){
 if(status==lua50::LUA_ERRRUN)leaf::lua_error(state); // Apply the caller's restored error handler once.
 leaf::luaD_throw(state,status);
}
}
lua50::lua_State*& engine::lua::User_Invocation_State() noexcept{return invocation;}
void engine::lua::Run_Target_Protected(lua50::lua_State* target,void(*operation)(lua50::lua_State*,void*),void* context){
 auto* caller=User_Invocation_State();const auto top=leaf::lua_gettop(target);
 const auto offset=reinterpret_cast<char*>(target->top)-reinterpret_cast<char*>(target->stack);
 const auto status=leaf::luaD_pcall(target,operation,context,offset,0);
 if(!status)return;
 // Same-state errors already have the correct Lua error object on that stack.
 if(caller==target)Raise(caller,status);
 struct Restore{lua50::lua_State* State;int Top;} restore{target,top};
 With_Cleanup(&restore,+[](void* p) noexcept{auto* r=static_cast<Restore*>(p);r->State->top=r->State->base+r->Top;},[&]{
  if(!caller)Throw_Script_Initialization_Error(target,status);
  if(status==lua50::LUA_ERRMEM || status==lua50::LUA_ERRERR)leaf::luaD_throw(caller,status);
  // Native map/scalar/userdata marshalling copies the error into the calling VM.
  struct Error_Read{luascript::LuaVar* Value;} read{};
  const auto error_offset=reinterpret_cast<char*>(target->top)-reinterpret_cast<char*>(target->stack);
  const auto relay_status=leaf::luaD_pcall(target,+[](lua50::lua_State* state,void* p){static_cast<Error_Read*>(p)->Value=static_cast<luascript::LuaVar*>(leaf::Read_Lua_Value_YJ(state,1,0,0));},&read,error_offset,0);
  // A Lua failure while converting an error is Lua's error-in-error-handling case.
  if(relay_status)leaf::luaD_throw(caller,relay_status==lua50::LUA_ERRMEM?relay_status:lua50::LUA_ERRERR);
  auto* error=read.Value;if(error)error->AddRef();
  With_Reference(error,[&]{
   if(!leaf::lua_checkstack(caller,1))leaf::luaD_throw(caller,lua50::LUA_ERRMEM);
   leaf::Push_Script_Value_WF(caller,error);
   Raise(caller,status);
  });
 });
}
