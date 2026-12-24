#include "game/lua/script/position_value.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <bit>
namespace leaf_ed {bool PositionWrapper_Save_Bytes_28_12_In_Micro_Chunk(void*,void*,ChunkWriterClass*);}
namespace {
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return engine::lua::Position_Type();}
std::uint32_t Save(void* p,void* script,void* out){return leaf_ed::PositionWrapper_Save_Bytes_28_12_In_Micro_Chunk(p,script,static_cast<ChunkWriterClass*>(out));}
std::uintptr_t Valid(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::PositionWrapper_Is_Valid(static_cast<leaf::lua_ag::PositionWrapper*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
std::uintptr_t XYZ(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::PositionWrapper_Get_XYZ(static_cast<leaf::lua_ag::PositionWrapper*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
const auto& Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Delete=engine::lua::Delete_Position_Value;t.Descriptor=Descriptor;t.Equal=leaf::PositionWrapper_Equals_MQ;t.B=Save;t.C=leaf::PositionWrapper_Load;return t;}();return table;}
}
const void* engine::lua::Position_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void* engine::lua::Delete_Position_Value(void* p,std::uint32_t flags){return Destroy_User_Value(p,flags,0x38);}
void* engine::lua::New_Position_Value(std::uint32_t type){
 auto* value=static_cast<luascript::PositionWrapper*>(game_stl::Game_New(0x38));bool ready=false;
 try{if(value){leaf::Construct_Lua_User_WI(value,0,1);ready=true;*reinterpret_cast<const User_Method_Table**>(value)=&Table();
  value->X=value->Y=value->Z=std::bit_cast<float>(std::uint32_t{0x5d5e0b6b});
  Bind_Adjusted_Script_Member(value,"Is_Valid",Valid,0);Bind_Adjusted_Script_Member(value,"Get_XYZ",XYZ,0);}
  // Keep the recovered null-return boundary at the final +0x20 store.
  value->Pool_Index=static_cast<std::int32_t>(type);return value;
 }catch(...){if(ready)Delete_Position_Value(value,1);else game_stl::Game_Delete(value,0x38);throw;}
}
