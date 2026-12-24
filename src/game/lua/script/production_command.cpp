#include "game/lua/script/production_command.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_qv/leaf_api_qv.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <cstring>
namespace leaf_ed {bool ProduceObjectClass_Save_Global_Dword_In_Micro_Chunk(void*,void*,ChunkWriterClass*);}
namespace {
using namespace engine::lua;
struct Type {std::uint64_t Unused;const void* Parent;};
struct Status {char Base[0x28];luascript::LuaVar* Callback;void* Listener_Table;void* Chain;luascript::LuaVar* Player;luascript::LuaVar* Type;luascript::LuaVar* Planet;luascript::LuaVar* Result;luascript::LuaVar* Budget;std::uint16_t Flags;std::uint8_t Notified,Padding;std::int32_t ID;};
static_assert(sizeof(Status)==0x70 && offsetof(Status,Listener_Table)==0x30 && offsetof(Status,Player)==0x40 && offsetof(Status,Flags)==0x68 && offsetof(Status,ID)==0x6c);
const void* Command_Descriptor(void*){return Produce_Command_Type();}
const void* Status_Descriptor(void*){return Production_Status_Type();}
std::uintptr_t Produce(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Produce_Object_YY(p,reinterpret_cast<void*>(script),reinterpret_cast<void*>(args)));}
std::uint32_t Save_Command(void* p,void* script,void* out){return leaf_ed::ProduceObjectClass_Save_Global_Dword_In_Micro_Chunk(p,script,static_cast<ChunkWriterClass*>(out));}
std::uint32_t Load_Command(void* p,void* script,void* in){return leaf::ProduceObjectClass_Load(p,script,in);}
std::uint32_t Save_Status(void* p,void* script,void* out){return leaf::ProductionBlockStatus_Save_YW(p,script,out);}
std::uintptr_t Finished(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Both_Flags_TN(p));}
std::uintptr_t Result(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Return_Held_Lua_Value_TO(p));}
void Attach(void* p){leaf::ProductionBlockStatus_Attach_Signals_QV(p);}
bool Listener_Flag(void*){return true;}
struct Listener {void*(*Delete)(void*,std::uint32_t);std::uintptr_t(*Receive)(void*,std::uintptr_t,std::uint32_t,void*);bool(*Flag)(void*);};
const Listener listener{Delete_Production_Status_Listener,leaf::Receive_Task_Event_WH,Listener_Flag};
const auto& Command_Table(){static const auto table=[] {auto t=User_Table();t.Descriptor=Command_Descriptor;t.Invoke=Produce;t.B=Save_Command;t.C=Load_Command;return t;}();return table;}
struct Status_Table {User_Method_Table Base;User_Call Finished,Result;};
const auto& Status_Methods(){static const auto table=[] {Status_Table t{Blocking_Status_Table(),Finished,Result};t.Base.Delete=Delete_Production_Status;t.Base.Descriptor=Status_Descriptor;t.Base.B=Save_Status;t.Base.C=leaf::Load_Perception_Lua_Map_WR;t.Base.Empty=Attach;return t;}();return table;}
}
std::uint32_t& engine::lua::Next_Production_Request() noexcept{static std::uint32_t value=1;return value;}
const void* engine::lua::Produce_Command_Type() noexcept{static const Type type{0,User_Type()};return &type;}
const void* engine::lua::Production_Status_Type() noexcept{static const Type type{0,Blocking_Status_Type()};return &type;}
void* engine::lua::New_Produce_Command(std::int32_t type){
 void* p=game_stl::Game_New(0x28);if(!p){*reinterpret_cast<volatile std::int32_t*>(std::uintptr_t{0x20})=type;return nullptr;}
 std::memset(p,0,0x28);try{leaf::Construct_Lua_User_WI(p,0,1);}catch(...){game_stl::Game_Delete(p,0x28);throw;}
 *static_cast<const User_Method_Table**>(p)=&Command_Table();static_cast<luascript::LuaUserVar*>(p)->Pool_Index=type;return p;
}
void engine::lua::Publish_Produce_Command(void* script){Publish_Startup_Builtin(script,New_Produce_Command(0x806),"_ProduceObject");}
void* engine::lua::New_Production_Status(std::uint32_t type){
 auto* p=static_cast<Status*>(game_stl::Game_New(0x70));if(!p){*reinterpret_cast<volatile std::uint32_t*>(std::uintptr_t{0x20})=type;return nullptr;}
 try{Construct_Blocking_Status(p);}catch(...){game_stl::Game_Delete(p,0x70);throw;}
 *reinterpret_cast<const Status_Table**>(p)=&Status_Methods();p->Listener_Table=const_cast<Listener*>(&listener);p->Chain=nullptr;p->Player=p->Type=p->Planet=p->Result=p->Budget=nullptr;p->Flags=0;p->Notified=0;p->ID=-1;static_cast<luascript::LuaUserVar*>(static_cast<void*>(p))->Pool_Index=static_cast<std::int32_t>(type);return p;
}
void* engine::lua::Delete_Production_Status(void* value,std::uint32_t flags){
 auto* p=static_cast<Status*>(value);if(p->Budget)p->Budget->Release();if(p->Result)p->Result->Release();if(p->Planet)p->Planet->Release();if(p->Type)p->Type->Release();if(p->Player)p->Player->Release();
 Install_Script_Proxy_Listener_Base(&p->Listener_Table);reinterpret_cast<MultiLinkedListMember*>(&p->Listener_Table)->Unlink_All();if(p->Callback)p->Callback->Release();Destroy_User_Base(p);if(flags&1)game_stl::Game_Delete(p,0x70);return value;
}
void* engine::lua::Delete_Production_Status_Listener(void* p,std::uint32_t flags){return Delete_Production_Status(static_cast<char*>(p)-0x30,flags);}
