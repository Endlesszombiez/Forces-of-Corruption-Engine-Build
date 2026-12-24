#pragma once
#include "game/foundation/hash_map_layout.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
using Hint_Values=foundation::HashMapLayout<std::int32_t,std::uint64_t>;
using Hint_Set_Map=foundation::HashMapLayout<game_stl::String,Hint_Values>;
static_assert(sizeof(Hint_Values::Node)==0x20 && sizeof(Hint_Set_Map::Node)==0x70);
static_assert(offsetof(Hint_Set_Map::Node,Value)==0x30);
Hint_Set_Map& Hint_Sets();
void Clear_Hint_Sets() noexcept;
void Shutdown_Hint_Sets() noexcept;
Hint_Values* Find_Hint_Set(const void* name);
bool Load_Hint_Sets();
}

namespace engine::ai {
// Former shared player-hint vectors at 0x140b31ad0 and 0x140b31ae8.
void* Player_Hint_Names_Vector();
void* Player_Hint_Maps_Vector();
void Shutdown_Player_Hint_Names() noexcept;
void Shutdown_Player_Hint_Maps() noexcept;
}
