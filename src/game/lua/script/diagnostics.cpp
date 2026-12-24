#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/net/primary_network.hpp"
#include <cstdlib>
#include <stdexcept>
#include <utility>
#include "game/lua/script/diagnostics.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/lua_d/lua_d_internal.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace {
engine::lua::Script_Callbacks callbacks;
constinit void* network_debugger=nullptr;
struct Connection_Debug_Owner {void* Manager=nullptr;bool Busy=false,Registered=false;};
constinit Connection_Debug_Owner connection_debug;
struct Debug_Guard {Debug_Guard(){if(connection_debug.Busy)throw std::logic_error("Connection debugger synchronous reentry");connection_debug.Busy=true;}~Debug_Guard(){connection_debug.Busy=false;}};
// Preserve the original shared scratch record and its complete debug ABI.
lua_d::LuaDebug debug_record{};
static_assert(sizeof(debug_record)==0x78);
struct Error_Owner { unsigned char Prefix[0xa8]; game_stl::String Last_Error; };
static_assert(offsetof(Error_Owner,Last_Error)==0xa8);
struct Text {
    game_stl::String Value{};
    explicit Text(bool reserve=false) {
        Value.Capacity=15;
        if(reserve) {
            auto* data=static_cast<char*>(game_stl::Allocate_Bytes(0x2010));
            Value.Pointer=data;Value.Capacity=0x200f;data[0]=0;
        }
    }
    ~Text(){game_stl::Tidy(&Value);}
    Text(const Text&)=delete;Text& operator=(const Text&)=delete;
};
int Panic(lua50::lua_State* state){return static_cast<int>(leaf::Report_Lua_Errors_UZ(state));}
int Alert(lua50::lua_State* state){return static_cast<int>(leaf::Report_Lua_Errors_WC(state));}
}
engine::lua::Script_Callbacks& engine::lua::Callbacks() noexcept {return callbacks;}
void*& engine::lua::Network_Debugger() noexcept{return network_debugger;}
void* engine::lua::Connection_Debugger() noexcept{return connection_debug.Manager;}
void engine::lua::Adopt_Connection_Debugger(void* owned){
 Debug_Guard guard;if(!owned)throw std::invalid_argument("Connection debugger owned reference");
 if(connection_debug.Manager)throw std::logic_error("Connection debugger already owned");
 if(!connection_debug.Registered){
  // A published debugger may hold primary connection records. Release it first.
  (void)net::Primary_Connections();
  if(std::atexit([]{try{engine::lua::Release_Connection_Debugger();}catch(...){/* Retain failed cleanup until process termination. */}}))throw std::runtime_error("Connection debugger shutdown registration");
  connection_debug.Registered=true;
 }
 connection_debug.Manager=owned;
}
void engine::lua::Service_Connection_Debugger(){Debug_Guard guard;if(connection_debug.Manager)leaf::Service_Debug_Connections_WT(connection_debug.Manager);}
void engine::lua::Release_Connection_Debugger(){
 Debug_Guard guard;auto* manager=std::exchange(connection_debug.Manager,nullptr);if(!manager)return;
 using Release=void(*)(void*);
 try{(*static_cast<Release**>(manager))[1](manager);}catch(...){connection_debug.Manager=manager;throw;}
}

void engine::lua::Reset_Callbacks() noexcept {callbacks={};}
lua50::lua_CFunction engine::lua::Panic_Handler() noexcept {return Panic;}
lua50::lua_CFunction engine::lua::Alert_Handler() noexcept {return Alert;}
void engine::lua::Publish_Alert(lua50::lua_State* state) {
    leaf::lua_pushstring(state,"_ALERT");leaf::lua_pushcclosure(state,Alert,0);
    leaf::lua_settable(state,lua50::LUA_GLOBALSINDEX);
}
void leaf::Print_Lua_Callstack_UR(void* state,std::uint8_t warning) {
    auto* debug=&debug_record;std::int32_t depth=0;
    while(Lua_Get_Stack_CU(state,depth,debug)==1)++depth;
    for(std::int32_t frame=1;frame<=depth;++frame) {
        if(Lua_Get_Stack_CU(state,frame,debug)!=1)return;
        if(lua_getinfo(static_cast<lua50::lua_State*>(state),"lSn",debug)!=1)return;
        Text text;
        Format_String_UA(&text.Value,"LuaScript::CALLSTACK -- %2d: [%s:%s] %s:%d",frame,
            debug->NameWhat,debug->Name,debug->Source ? debug->Source+1 : nullptr,debug->CurrentLine);
        auto print=warning?callbacks.Warning:callbacks.Error;
        if(print)engine::lua::With_Cleanup(&text.Value,engine::lua::Tidy_String,[&]{print(text.Value.c_str());});
    }
}
REIMPL_REPLACE(0x140252be0,leaf::Print_Lua_Callstack_UR);
std::uint32_t leaf::Report_Lua_Errors_UZ(void* state) {
    if(!callbacks.Error)return 0;
    auto* L=static_cast<lua50::lua_State*>(state);const auto count=lua_gettop(L);
    for(int i=1;i<=count;++i) {
        const char* message=lua_tostring(L,i);if(!message)continue;
        Print_Lua_Callstack_UR(L,0);Text text(true);
        Format_String_UA(&text.Value,"LuaScriptClass::ERROR -- %s",message);
        callbacks.Error(text.Value.c_str());
    }
    return 0;
}
REIMPL_REPLACE(0x140246dd0,leaf::Report_Lua_Errors_UZ);
std::uint32_t leaf::Report_Lua_Errors_WC(void* state) {
    if(!callbacks.Error)return 0;
    auto* L=static_cast<lua50::lua_State*>(state);const auto count=lua_gettop(L);
    if(count<1)return 0;const char* message=nullptr;
    for(int i=1;i<=count;++i) {
        message=lua_tostring(L,i);if(!message)continue;
        Print_Lua_Callstack_UR(L,0);Text text(true);
        Format_String_UA(&text.Value,"LuaScriptClass::ERROR -- %s",message);
        callbacks.Error(text.Value.c_str());
    }
    if(message) {
        Debug_Printf("LuaScriptClass::ALERT -- %s\n",message);
        auto* hooks=Lua_Get_File_Hooks(L);auto* script=static_cast<Error_Owner*>(hooks?hooks->reserved_38:nullptr);
        Assign_String_TA(&script->Last_Error,message,std::strlen(message));
    }
    return 0;
}
REIMPL_REPLACE(0x140246940,leaf::Report_Lua_Errors_WC);
