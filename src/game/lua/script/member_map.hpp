#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::lua {
void* Initialize_Member_Map(void* storage);
void* Create_Member_Map();
std::int64_t Member_Name_Hash(const game_stl::String& key);
void Destroy_Member_List(void* list);
void Tidy_Member_Map(void* map);
void* Find_Member(void* map,const game_stl::String& key);
}
