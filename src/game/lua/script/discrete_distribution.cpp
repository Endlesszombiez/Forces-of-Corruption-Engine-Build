#include "game/lua/script/script_lifetime.hpp"
#include "discrete_distribution.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace engine::lua {
const void* Distribution_Type() noexcept {struct Type{std::uint64_t Unused;const void* Parent;};static const Type type{0,User_Type()};return &type;}
namespace {
const void* Descriptor(void*){return Distribution_Type();}
const auto& Table(){static const auto table=[] {auto t=User_Table();t.Delete=leaf::LuaDiscreteDistributionClass_Delete_QW;t.Descriptor=Descriptor;t.B=leaf::Save_Timed_Values_YV;t.C=leaf::Load_Weighted_References_VS;return t;}();return table;}
}
void* Construct_Distribution(void* raw){
 leaf::Construct_Lua_User_WI(raw,0,1);auto* p=static_cast<leaf::lua_ai::LuaDiscreteDistributionClass*>(raw);p->Entries={};*reinterpret_cast<const User_Method_Table**>(p)=&Table();
 try{Bind_Adjusted_Script_Member(p,"Create",reinterpret_cast<User_Call>(leaf::LuaDiscreteDistributionClass_Create),0);Bind_Adjusted_Script_Member(p,"Insert",reinterpret_cast<User_Call>(leaf::LuaDiscreteDistributionClass_Insert),1);Bind_Adjusted_Script_Member(p,"Sample",reinterpret_cast<User_Call>(leaf::LuaDiscreteDistributionClass_Sample),0);}
 catch(...){leaf::LuaDiscreteDistributionClass_Delete_QW(p,0);throw;}return p;
}
void* New_Distribution(std::uint32_t kind){auto* p=game_stl::Game_New(0x40);try{Construct_Distribution(p);static_cast<luascript::LuaUserVar*>(p)->Pool_Index=kind;return p;}catch(...){game_stl::Game_Delete(p,0x40);throw;}}
void Publish_Distribution(void* script){Publish_Startup_Builtin(script,New_Distribution(),"DiscreteDistribution");}
}
