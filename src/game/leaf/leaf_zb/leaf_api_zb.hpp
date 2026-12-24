#pragma once
#include <cstdint>
namespace leaf {
void Select_Global_Preview_Scenario_ZB(std::int32_t index); // 0x1400378e0
void Initialize_Execution_Stores_ZB(void* self); // 0x1405250c0
void Release_Execution_Stores_ZB(void* self); // 0x140526730
void Send_Player_Quit_Event_ZB(void* self,void* player); // 0x140488190
void Send_Game_Mode_Ending_Event_ZB(void* self,void* mode); // 0x140487cd0
void Send_Game_Mode_Starting_Event_ZB(void* self,void* mode); // 0x140487ec0
void** Get_Game_Stat_For_Control_ID_ZB(void* self,void** result,void* player,const void* control,std::uint8_t flag); // 0x140485760
void Shutdown_Script_Globals_ZB(); // 0x140248c60
}
namespace leaf {
void Handle_Invasion_Signal_ZB(void* self,std::uintptr_t source,std::uint32_t event,void* data); // 0x140511bf0
bool Remove_Particle_By_Index_ZB(void* self,std::int32_t index); // 0x1401728b0
void Force_Story_Victory_ZB(void* self); // 0x140462b70
void Service_Global_Script_ZB(); // 0x14001dc60
}
namespace leaf {
std::uint32_t Update_Nebula_Behavior_ZB(void* self,void* object,std::int32_t frame); // 0x140437b60
void Remove_Object_From_Terrain_Grid_ZB(void* unused,void* object); // 0x1404f9100
}
namespace leaf {
void Handle_Land_Movement_Signal_ZB(void* self,void* source,std::uint32_t event); // 0x14073ce80
void Handle_Space_Movement_Signal_ZB(void* self,void* source,std::uint32_t event); // 0x140739890
}
namespace leaf {
void Create_Technology_Display_ZB(void* self,std::int32_t faction,std::int32_t level); // 0x1402ed140
}
namespace leaf {
void Update_Build_Icons_ZB(void* self); // 0x140317480
}

namespace leaf {
void Service_Free_Store_ZB(void* self); // 0x1404d5a70
}

namespace leaf {
void Update_Object_Overlays_ZB(void* self); // 0x14031de70
}
