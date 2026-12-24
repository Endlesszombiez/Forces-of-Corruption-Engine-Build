#include "game/lua/cleanup.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_ac/leaf_api_lua_ac.hpp"
#include "game/lua/lua_ae/leaf_api_lua_ae.hpp"
#include "game/lua/lua_bc/leaf_api_lua_bc.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/application/development_session.hpp"
#include "game/lua/lua50.hpp"
#include <cstdio>
#include <array>
#include <cstring>
namespace {
using Kind=engine::lua::Startup_Builtin;
constexpr unsigned count=static_cast<unsigned>(Kind::Count);
struct Type {std::uint64_t Unused;const void* Parent;};
const std::array<Type,count>& Types(){static const auto values=[] {std::array<Type,count> v{};for(auto& type:v)type.Parent=engine::lua::User_Type();return v;}();return values;}
// Original descriptor identities are metadata, never image resolutions.
constexpr std::uintptr_t identities[]={0x140a158a8,0x140a15888,0x140a15858,0x140a15868,0x140a15878,0x140a158d8,0x140a158f8,0x140a158b8,0x140a15908,0x140a157a0,0x140a158c8};
template<Kind K> const void* Descriptor(void*){return engine::lua::Startup_Builtin_Type(K);}
template<Kind K> std::uintptr_t Invoke(void* raw,std::uintptr_t context,std::uintptr_t args,std::uintptr_t){
 auto* self=static_cast<luascript::LuaUserVar*>(raw);auto* script=reinterpret_cast<luascript::LuaScriptClass*>(context);auto* params=reinterpret_cast<luascript::LuaTable*>(args);
 if constexpr(K==Kind::StringCompare)return reinterpret_cast<std::uintptr_t>(leaf::LuaStringCompare_Function_Call(self,script,params));
 else if constexpr(K==Kind::Exit)return reinterpret_cast<std::uintptr_t>(leaf::LuaScriptExit_Function_Call(self,script,params));
 else if constexpr(K==Kind::Message)return reinterpret_cast<std::uintptr_t>(leaf::LuaScriptMessage_Function_Call(self,script,params));
 else if constexpr(K==Kind::CustomMessage)return reinterpret_cast<std::uintptr_t>(leaf::LuaCustomScriptMessage_Function_Call(self,script,params));
 else if constexpr(K==Kind::GlobalValue)return leaf::Get_Global_Lua_Forward_WD(raw,script,params);
 else if constexpr(K==Kind::DebugPrint)return reinterpret_cast<std::uintptr_t>(leaf::LuaDebugPrint_Function_Call(self,script,params));
 else if constexpr(K==Kind::GetThreadID)return reinterpret_cast<std::uintptr_t>(leaf::LuaGetThreadID_Function_Call(self,script,params));
 else if constexpr(K==Kind::DumpCallStack)return reinterpret_cast<std::uintptr_t>(leaf::Return_Thread_Callstacks_VC(raw,script));
 else if constexpr(K==Kind::ConsolePrint)return reinterpret_cast<std::uintptr_t>(leaf::LuaConsolePrint_Function_Call(self,script,params));
 // Recovered DebugBreak and MessagePopup slot10 both point to the exact return-null body.
 else {static_assert(K==Kind::DebugBreak || K==Kind::MessagePopup);return 0;}
}
template<Kind K> engine::lua::User_Method_Table Table(){auto table=engine::lua::User_Table();table.Descriptor=Descriptor<K>;table.Invoke=Invoke<K>;return table;}
const auto& Tables(){static const std::array values={Table<Kind::StringCompare>(),Table<Kind::Exit>(),Table<Kind::Message>(),Table<Kind::DebugBreak>(),Table<Kind::CustomMessage>(),Table<Kind::GlobalValue>(),Table<Kind::MessagePopup>(),Table<Kind::DebugPrint>(),Table<Kind::GetThreadID>(),Table<Kind::DumpCallStack>(),Table<Kind::ConsolePrint>()};return values;}
struct Member {void* Table;std::uint32_t References,Padding;void* Members;void* Cache;std::uint32_t Type,Padding24;void* Method;void* Owner;std::uint8_t Bound;};
static_assert(offsetof(Member,Method)==0x28 && offsetof(Member,Owner)==0x30 && offsetof(Member,Bound)==0x38);
void Bind(void* owner,const char* name,void* method){
 auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Method=method;member->Owner=owner;member->Bound=0;leaf::Set_Named_Reference_TZ(owner,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
}
const void* engine::lua::Startup_Builtin_Type(Startup_Builtin kind) noexcept{if(kind==Kind::DumpCallStack)return User_Type();return &Types()[static_cast<unsigned>(kind)];}
bool engine::lua::Startup_Builtin_Identity(const void* type,std::uintptr_t& original) noexcept{for(unsigned i=0;i<count;++i)if(i!=static_cast<unsigned>(Kind::DumpCallStack) && type==&Types()[i]){original=identities[i];return true;}return false;}
void* engine::lua::New_Startup_Builtin(Startup_Builtin kind){
 void* value=game_stl::Game_New(0x28);bool ready=false;
 if(kind!=Kind::GlobalValue)std::memset(value,0,0x28); // Same basic-builtin zeroing; GlobalValue preserves unwritten padding.
 try{leaf::Construct_Lua_User_WI(value,0,1);ready=true;*static_cast<const User_Method_Table**>(value)=&Tables()[static_cast<unsigned>(kind)];
  if(kind==Kind::GlobalValue){Bind(value,"Get",reinterpret_cast<void*>(&leaf::Get_Global_Lua_Value_WB));Bind(value,"Set",reinterpret_cast<void*>(&leaf::Set_Global_Lua_Value_WM));}
 }catch(...){if(ready)Destroy_User_Value(value,1,0x28);else game_stl::Game_Delete(value,0x28);throw;}
 return value;
}

// Inspect the actual global slot after registration without pushing a Lua value,
// invoking a metamethod, changing reference counts or making the collector run.
namespace {
void Trace_Global(void* script,void* value,const char* name) {
 static const bool enabled=engine::development::Background()&&
     engine::development::Environment("EAW_FORK_VM_AUDIT")=="1";
 if(!enabled||!name)return;
 // Only the first publication of each startup symbol is sampled per thread.
 static thread_local std::array<std::array<char,128>,512> seen{};
 static thread_local std::size_t sample_count=0;
 for(std::size_t i=0;i<sample_count;++i)if(!std::strcmp(seen[i].data(),name))return;
 if(sample_count==seen.size()||std::strlen(name)>=seen.front().size()){
  std::fprintf(stderr,"Fork Lua global overflow\n");return;
 }
 std::memcpy(seen[sample_count++].data(),name,std::strlen(name)+1);
 lua50::lua_State* state=nullptr;
 std::memcpy(&state,static_cast<char*>(script)+0x58,sizeof(state));
 const auto* globals=lua50::gt(state);
 int tag=-1;
 bool same=false;
 if(globals->tt==lua50::LUA_TTABLE){
  auto* table=reinterpret_cast<const lua50::Table*>(globals->value.gc);
  for(std::size_t i=0;i<(std::size_t{1}<<table->lsizenode);++i){
   const auto& node=table->node[i];
   if(node.i_key.tt!=lua50::LUA_TSTRING)continue;
   const auto* key=reinterpret_cast<const lua50::TString*>(node.i_key.value.gc);
   if(key->len!=std::strlen(name)||std::memcmp(key+1,name,key->len))continue;
   tag=node.i_val.tt;
   if(tag==lua50::LUA_TUSERDATA){
    auto* data=reinterpret_cast<const lua50::Udata*>(node.i_val.value.gc);
    void* wrapped=nullptr;
    if(data->len==2*sizeof(void*))std::memcpy(&wrapped,data+1,sizeof(wrapped));
    same=wrapped&&wrapped==value;
   }
   break;
  }
 }
 std::fprintf(stderr,"Fork Lua global: name=%s tag=%d same=%d\n",name,tag,int(same));
}
}
void engine::lua::Publish_Startup_Builtin(void* script,void* value,const char* name){
 auto* owned=static_cast<RefCountClass*>(value);if(owned)owned->AddRef();
 With_Reference(owned,[&]{leaf::Forward_Object58_Two_Pointers_Entry(script,value,const_cast<char*>(name));Trace_Global(script,value,name);});
}
