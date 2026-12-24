#pragma once
#include "game/lua/script/lua_script.hpp"
namespace engine::lua {
// Recovered SpaceReinforceBlockStatus (140722d50); no instance cache.
struct Space_Reinforcement_Status {
 unsigned char Base[0x28];luascript::LuaVar* Source;
 void* Listener;void* Links;luascript::LuaTable* Results;void* Script;
 game_stl::Vector<std::int32_t> IDs;float Position[3];std::int32_t Deadline;
 std::int32_t Pending;float Radius;std::int32_t Player;std::uint8_t Find_Position;
};
static_assert(sizeof(Space_Reinforcement_Status)==0x88);
static_assert(offsetof(Space_Reinforcement_Status,Listener)==0x30 && offsetof(Space_Reinforcement_Status,IDs)==0x50);
static_assert(offsetof(Space_Reinforcement_Status,Deadline)==0x74 && offsetof(Space_Reinforcement_Status,Pending)==0x78);
const void* Space_Reinforcement_Status_Type() noexcept;
void* Construct_Space_Reinforcement_Status(void*);
void* New_Space_Reinforcement_Status(std::uint32_t);
void* Delete_Space_Reinforcement_Status(void*,std::uint32_t);
}
