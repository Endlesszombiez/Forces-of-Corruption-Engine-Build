#pragma once
#include <cstdint>
namespace leaf {
void Clear_Preview_And_Reset_Lobby_YJ(); // 0x140028810
void Reset_Lobby_Connection_YJ(void* self); // 0x14006dc90
void Read_Lua_Map_YJ(void* state, void* destination); // 0x140247050
void Read_Lua_Table_YJ(void* state, void* destination); // 0x140247240
void* Read_Lua_Value_YJ(void* state, std::uint8_t map, std::uint8_t pop, std::uint8_t recursive); // 0x1402473e0
void Invoke_Selected_Ability_YJ(void* self, std::int32_t ability, std::uint32_t argument, std::uint8_t check_enabled, std::int32_t source); // 0x1402e0730
void Toggle_Selected_Ability_YJ(void* self, std::int32_t ability, std::int32_t source); // 0x140307190
}
