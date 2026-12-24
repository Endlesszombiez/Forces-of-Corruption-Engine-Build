#include "game/modes/world_callbacks.hpp"
namespace leaf {void Restore_Fog_Cell_Codes(void*,void*);}
#include "fog_reveal.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/lua/lua_ao/leaf_api_lua_ao.hpp"
namespace leaf_ec {std::int32_t LuaFOWCellsClass_Refresh_Cell_Then_Copy_Qword(void*);}
namespace {
using engine::lua::User_Call;
struct Type {std::uint64_t Unused;const void* Parent;};
struct Member {char Base[0x28];User_Call Call;void* Owner;std::uint8_t Bound;};
static_assert(sizeof(Member)==0x40 && offsetof(Member,Owner)==0x30 && offsetof(Member,Bound)==0x38);
template<auto F> std::uintptr_t Invoke(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(F(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t Undo(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return static_cast<std::uintptr_t>(leaf_ec::LuaFOWCellsClass_Refresh_Cell_Then_Copy_Qword(p));}
void Bind(void* p,const char* name,User_Call call){
 auto* member=static_cast<Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Call=call;member->Owner=p;member->Bound=0;leaf::Set_Named_Reference_TZ(p,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
const void* Descriptor(void*){return engine::lua::Fog_Cells_Type();}
std::uint32_t Save(void* p,void* s,void* w){return leaf::LuaFOWCellsClass_Save(p,s,w);}
const auto& Table(){static const auto table=[] {auto t=engine::lua::User_Table();t.Delete=engine::lua::Delete_Fog_Cells;t.Descriptor=Descriptor;t.Invoke=Undo;t.B=Save;t.C=leaf::Load_Id_List_TF;return t;}();return table;}
}
void engine::lua::Bind_Fog_Members(void* p){Bind(p,"Reveal",Invoke<leaf::LuaFOWRevealCommandClass_Reveal>);Bind(p,"Reveal_All",Invoke<leaf::LuaFOWRevealCommandClass_Reveal_All>);Bind(p,"Disable_Rendering",Invoke<leaf::LuaFOWRevealCommandClass_Disable_Rendering>);Bind(p,"Temporary_Reveal",Invoke<leaf::LuaFOWRevealCommandClass_Temporary_Reveal>);}
const void* engine::lua::Fog_Cells_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void* engine::lua::New_Fog_Cells(std::int32_t pool){
 auto* cells=static_cast<Fog_Cells*>(game_stl::Game_New(0x48));bool ready=false;
 try{leaf::Construct_Lua_User_WI(cells,0,1);ready=true;cells->Cells={};cells->Player=-1;*reinterpret_cast<const User_Method_Table**>(cells)=&Table();Bind(cells,"Undo_Reveal",Undo);cells->Pool_Index=pool;return cells;}
 catch(...){if(ready)Delete_Fog_Cells(cells,1);else game_stl::Game_Delete(cells,0x48);throw;}
}
void* engine::lua::Delete_Fog_Cells(void* p,std::uint32_t flags){engine::modes::Cancel_World_Callback(leaf::Restore_Fog_Cell_Codes,p);auto* cells=static_cast<Fog_Cells*>(p);*reinterpret_cast<const User_Method_Table**>(p)=&Table();if(cells->Cells.First)game_stl::Free_Storage(&cells->Cells);return Destroy_User_Value(p,flags,0x48);}
