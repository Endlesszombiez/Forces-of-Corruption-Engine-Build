#pragma once
#include <cstdint>
namespace leaf {
void* Create_Unit_Ability_Registry_XG(); // 0x1405dea20
void Refresh_Lobby_Players_XG(void* first, void* second, std::int32_t mode, std::int32_t dialog, std::uint32_t extra); // 0x1400fe7c0
void Refresh_Players_Command_XG(void* object); // 0x14001fc40
}
