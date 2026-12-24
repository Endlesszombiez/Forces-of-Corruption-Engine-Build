#pragma once
#include <cstdint>
namespace leaf {
void Initialize_Internet_Staging_ACT(std::uint8_t host, std::int32_t mode); // 0x1400271b0
void Refresh_Game_Options_Display_ACT(std::int32_t mode, std::uint8_t force); // 0x1400fcba0
}
namespace leaf {
void Notify_Map_Changed_ACT(void* unused, std::uint8_t notify); // 0x14002b0e0
void Enter_Steam_Staging_ACT(void* self); // 0x140073600
void Apply_LAN_Options_ACT(const void* options, std::uint8_t force); // 0x1400b9b30
void Enter_LAN_Staging_ACT(void* self); // 0x140072fe0
void Apply_Internet_Options_ACT(std::int32_t credits, std::int32_t timer, std::uint8_t flags, std::int32_t win, std::int32_t start_tech, std::int32_t max_tech, std::int32_t autoresolve); // 0x14002b1f0
}
namespace leaf {
void Refresh_Steam_Staging_ACT(void* self); // 0x140077410
void Update_Steam_Lobby_ACT(void* self); // 0x14006d1d0
void Add_Workshop_Shader_Paths_ACT(void* self, const void* identifier); // 0x140072210
}
namespace leaf {
void Process_Loading_Event_ACT(void* event); // 0x14008df00
}
namespace leaf {
void Process_Campaign_Menu_Event_ACT(void* event); // 0x1400c5250
}
namespace leaf {
std::uint8_t Parse_Command_Line_ACT(const char* command_line); // 0x140067d70
}
namespace leaf {
std::int32_t Run_Game_ACT(void* instance, std::uintptr_t unused, const char* command_line, std::int32_t show); // 0x14005d990
}
