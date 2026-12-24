#pragma once
#include <cstdint>

namespace leaf {
void Handle_Lan_Staging_Event_ACU(void* event); // 0x1400b6410
void Open_Lan_Staging_ACU(const void* name, std::uint8_t host, std::int32_t mode); // 0x1400b4b10
void Create_Network_Game_ACU(const void* name, std::int32_t mode, const void* password); // 0x1400a6e20
void Join_Selected_Lan_Game_ACU(const void* password); // 0x1400b3b30
void Handle_Game_Password_Event_ACU(void* event); // 0x1400a4130
void Handle_Create_Game_Event_ACU(void* event); // 0x1400a61c0
void Handle_Lan_Lobby_Event_ACU(void* event); // 0x1400b1cd0
}
