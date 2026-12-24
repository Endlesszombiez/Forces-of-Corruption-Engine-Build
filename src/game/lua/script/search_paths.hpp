#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/lua/lua50.hpp"
namespace engine::lua {
game_stl::String& Search_Path();
game_stl::Vector<game_stl::String>& Search_Directories();
void Publish_Search_Path(lua50::lua_State*,void* value);
int Initialize_Search_Path();
int Initialize_Search_Directories();
void Destroy_Search_Path() noexcept;
void Destroy_Search_Directories() noexcept;
// Scoped recovered string, including partially constructed (capacity zero) states.
struct Path_Text {
    game_stl::String Value{};
    Path_Text() noexcept {Value.Capacity=15;}
    ~Path_Text(){game_stl::Tidy(&Value);}
    Path_Text(const Path_Text&)=delete;
    Path_Text& operator=(const Path_Text&)=delete;
};
}
