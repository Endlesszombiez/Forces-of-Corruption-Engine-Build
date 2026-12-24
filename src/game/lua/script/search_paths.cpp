#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/foundation/string_records.hpp"
#include <cstdlib>
#include <cstring>
#include <type_traits>
namespace {
struct Storage {
    game_stl::String Path{};
    game_stl::Vector<game_stl::String> Directories{};
    bool Path_Registered{},Directories_Registered{};
    int Path_Status{},Directories_Status{};
    Storage(){Path.Size=14;Path.Capacity=15;std::memcpy(Path.Buffer,"./?.lua;./?.lc",15);}
};
// Explicit native atexit callbacks own the two independent lifetimes. No C++
// destructor ends Storage's lifetime before those callbacks access its fields.
static_assert(std::is_trivially_destructible_v<Storage>);
Storage& State(){static Storage value;return value;}
}
int engine::lua::Initialize_Search_Path(){
    auto& s=State();if(!s.Path_Registered){s.Path_Status=std::atexit(Destroy_Search_Path);s.Path_Registered=true;}return s.Path_Status;
}
int engine::lua::Initialize_Search_Directories(){
    auto& s=State();if(!s.Directories_Registered){s.Directories_Status=std::atexit(Destroy_Search_Directories);s.Directories_Registered=true;}return s.Directories_Status;
}
game_stl::String& engine::lua::Search_Path(){Initialize_Search_Path();return State().Path;}
game_stl::Vector<game_stl::String>& engine::lua::Search_Directories(){Initialize_Search_Directories();return State().Directories;}
void engine::lua::Destroy_Search_Path() noexcept {game_stl::Tidy(&State().Path);}
void engine::lua::Destroy_Search_Directories() noexcept {foundation::Destroy_String_Records(&State().Directories);}
void engine::lua::Publish_Search_Path(lua50::lua_State* state,void* value){
    leaf::lua_pushstring(state,"LUA_PATH");leaf::Push_Script_Value_WF(state,value);leaf::lua_settable(state,lua50::LUA_GLOBALSINDEX);
}
