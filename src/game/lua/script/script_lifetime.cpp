#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstring>
#include "game/lua/lua_api.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include <new>
#include <stdexcept>
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
constinit std::uint32_t next_id=1;
constinit std::uint8_t debug_enabled=0;
constinit void* observer=nullptr;
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return engine::lua::Script_Type();}
bool Equal(void* a,void* b){return leaf::LuaScriptClass_Equals_MW(a,b)!=0;}
std::uintptr_t Proxy(void* p,std::uintptr_t key,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Get_Script_Proxy_Enabled_XB(p,reinterpret_cast<void*>(key)));}
const auto& Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Delete=engine::lua::Delete_Script;t.Descriptor=Descriptor;t.Equal=Equal;t.Format=leaf::Describe_Named_Object_US;t.Other=Proxy;return t;}();return table;}
void* Delete_Secondary(void* p,std::uint32_t flags){return engine::lua::Delete_Script(static_cast<char*>(p)-0x28,flags);}
using Secondary_Delete=void*(*)(void*,std::uint32_t);
Secondary_Delete secondary[]={Delete_Secondary};
struct Member{char Base[0x28];engine::lua::User_Call Method;std::int32_t Adjustment;std::uint32_t Padding;void* Owner;std::uint8_t Bound;};
static_assert(offsetof(Member,Owner)==0x38 && offsetof(Member,Bound)==0x40);
void* Delete_Member(void* p,std::uint32_t f){return engine::lua::Destroy_User_Value(p,f,0x48);}
std::uint8_t Bound(void* p){return static_cast<Member*>(p)->Bound;}
// Recovered folded function 14017d070 returns zero for this exact binding.
std::uintptr_t Null_Query(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return 0;}
const auto& Member_Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Delete=Delete_Member;t.Invoke=leaf::Invoke_Adjusted_Member_SD;t.Bound=Bound;return t;}();return table;}
}
const void* engine::lua::Script_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void engine::lua::Install_Script_Tables(void* p) noexcept{*static_cast<const User_Method_Table**>(p)=&Table();*reinterpret_cast<Secondary_Delete**>(static_cast<char*>(p)+0x28)=secondary;}
void* engine::lua::Delete_Script(void* p,std::uint32_t flags){leaf::LuaScriptClass_Destroy_RO(p);if(flags&1)game_stl::Game_Delete(p,0x138);return p;}
void engine::lua::Bind_Adjusted_Script_Member(void* p,const char* name,Adjusted_Member_Call method,std::uint8_t bound){auto* member=static_cast<Member*>(game_stl::Game_New(0x48));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;*reinterpret_cast<const User_Method_Table**>(member)=&Member_Table();member->Method=method;member->Adjustment=0;member->Owner=p;member->Bound=bound;leaf::Set_Named_Reference_TZ(p,name,member);}
 catch(...){if(ready)Destroy_User_Value(member,1,0x48);else game_stl::Game_Delete(member,0x48);throw;}
}
void engine::lua::Bind_Script_Debug_Query(void* p){Bind_Adjusted_Script_Member(p,"Debug_Should_Issue_Event_Alert",Null_Query,0);}
std::uint32_t& engine::lua::Next_Script_ID() noexcept{return next_id;}
std::uint8_t& engine::lua::Script_Debug_Enabled() noexcept{return debug_enabled;}
void*& engine::lua::Script_Debug_Observer() noexcept{return observer;}
void engine::lua::Release_Script_Debug_Observer(){if(observer){static_cast<luascript::LuaVar*>(observer)->Release();}}
void engine::lua::Tidy_Script_Records(void* p){
 auto* v=static_cast<game_stl::Vector<std::uint8_t>*>(p);if(!v->First)return;
 auto* last=v->Last;for(auto* cursor=v->First;cursor!=last;cursor+=0x40)leaf::Destroy_Lua_Record_RI(cursor);
 game_stl::Free_Storage(v);
}
namespace {
struct Initializing_Script {
 char Base[0x28];char Signal[0x18];game_stl::Vector<std::uint8_t> Records;lua50::lua_State* State;
 char Pad60[8];game_stl::String Name,Path,Description;char PadC8[0x10];luascript::LuaVar* Event;
 char PadE0[0x50];std::uint32_t ID;
};
static_assert(offsetof(Initializing_Script,State)==0x58 && offsetof(Initializing_Script,Event)==0xd8 && offsetof(Initializing_Script,ID)==0x130);
foundation::IdentityNode* Registered_Node(Initializing_Script* s) noexcept {
 auto* map=const_cast<foundation::IdentityMap*>(engine::lua::Peek_Instance_Registry());if(!map)return nullptr;
 void* node;leaf::Find_Node_By_Dword_Key_JK(map,&node,&s->ID);return node==map->sentinel?nullptr:static_cast<foundation::IdentityNode*>(node);
}
}
engine::lua::Script_Initialization_Hold::Script_Initialization_Hold(void* p) noexcept:Script(p){++static_cast<RefCountClass*>(p)->RefCount;}
engine::lua::Script_Initialization_Hold::~Script_Initialization_Hold(){--static_cast<RefCountClass*>(Script)->RefCount;}
engine::lua::Script_Registration_Snapshot engine::lua::Capture_Script_Registration(void* p) noexcept {
 return Capture_Script_Registration_For_ID(static_cast<Initializing_Script*>(p)->ID);
}
engine::lua::Script_Registration_Snapshot engine::lua::Capture_Script_Registration_For_ID(std::uint32_t id) noexcept {
 auto* map=const_cast<foundation::IdentityMap*>(Peek_Instance_Registry());if(!map)return {false,0};
 void* node;leaf::Find_Node_By_Dword_Key_JK(map,&node,&id);
 if(node==map->sentinel)return {false,0};
 return {true,static_cast<foundation::IdentityNode*>(node)->value};
}
void engine::lua::Rollback_Script_State(void* p,Script_Registration_Snapshot previous) noexcept {
 auto* s=static_cast<Initializing_Script*>(p);
 // Keep the self userdata and member callbacks valid until close has finalized them.
 if(s->Event){s->Event->Release();s->Event=nullptr;}
 if(s->State){leaf::lua_close(s->State);s->State=nullptr;}
 if(auto* n=Registered_Node(s);n && n->value==reinterpret_cast<std::uint64_t>(p)){
  if(previous.Existed)n->value=previous.Value;
  else {void* output;leaf::Erase_Integer_Pointer_GL(const_cast<foundation::IdentityMap*>(Peek_Instance_Registry()),&output,n);}
 }
}
void engine::lua::Destroy_Partial_Script(void* p,Script_Registration_Snapshot previous) noexcept {
 auto* s=static_cast<Initializing_Script*>(p);Rollback_Script_State(p,previous);
 game_stl::Tidy(&s->Description);game_stl::Tidy(&s->Path);game_stl::Tidy(&s->Name);Tidy_Script_Records(&s->Records);
 game::Destroy_Signal_Generator(s->Signal);Destroy_User_Base(p);
}
[[noreturn]] void engine::lua::Throw_Script_Initialization_Error(lua50::lua_State* L,int status){
 if(status==lua50::LUA_ERRMEM)throw std::bad_alloc();
 if(status==lua50::LUA_ERRERR)throw std::runtime_error("error in error handling");
 const char* message=(status==lua50::LUA_ERRRUN || status==lua50::LUA_ERRSYNTAX) && leaf::lua_type(L,-1)==lua50::LUA_TSTRING?leaf::lua_tostring(L,-1):nullptr;
 throw std::runtime_error(message?message:"Script initialization failed");
}
void* engine::lua::New_Script(){
 auto* p=game_stl::Game_New(0x138);try{return leaf::Construct_Lua_Script_ZD(p);}catch(...){game_stl::Game_Delete(p,0x138);throw;}
}

// Copy the recovered basename/last-extension range directly into owned storage.
// Unlike Thread_Path_Stem_UC, this path needs no original executable TLS block.
void engine::lua::Assign_Module_Stem(game_stl::String* output,const game_stl::String* input) {
    const char* begin=input->c_str();
    const char* slash=std::strrchr(begin,'/');const char* back=std::strrchr(begin,'\\');
    if(slash)begin=slash+1;if(back && back>=begin)begin=back+1;
    const char* dot=std::strrchr(begin,'.');
    leaf::Assign_String_TA(output,begin,dot?dot-begin:std::strlen(begin));
}
