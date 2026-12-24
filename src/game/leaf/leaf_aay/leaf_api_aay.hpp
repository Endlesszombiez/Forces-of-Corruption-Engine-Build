#pragma once
#include <cstdint>
namespace leaf {
void Match_Story_Object_Kind_AAY(void* self,void* object,const std::int32_t* kind); // 0x1404544e0
void Match_Story_String_Pair_AAY(void* self,const void* first, const void* second); // 0x140454e70
void Match_Story_String_Object_AAY(void* self,const void* name,void* object); // 0x140454fc0
void Count_Story_String_Object_AAY(void* self,const void* name,void* object); // 0x1404555f0
void Update_Disable_Radius_AAY(void* self,void* source); // 0x1407120f0
}

namespace leaf {
void Update_Battle_Production_AAY(void* self,std::int32_t player,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14028f520
std::uintptr_t Select_Global_Camera_Table_AAY(std::uintptr_t pass_rcx,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140347100
void Find_And_Select_Campaign_Planet_AAY(void* self); // 0x1403d2330
void Resume_Campaign_Mode_AAY(void* self,std::uint8_t activate,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14028c7e0
bool Start_Next_Selected_Cinematic_AAY(void* self); // 0x1402cda20
}
namespace leaf {
void Refresh_Galactic_Key_Bindings_AAY(); // 0x1400aa370
void Refresh_Tactical_Key_Bindings_AAY(); // 0x1400ad900
void Load_Recording_Map_AAY(const char* filename); // 0x1400c1830
}
namespace leaf {
void Update_Demo_Timer_AAY(void* self,std::uint32_t now); // 0x140022c50
std::uint32_t Benchmark_And_Apply_Graphics_AAY(); // 0x14025de70
}
namespace leaf {
void Publish_Fleet_Task_AAY(void* self); // 0x140647ee0
void Advance_Fleet_Task_AAY(void* self); // 0x140648120
}
namespace leaf {
void Fleet_Chart_Event_AAY(void* event); // 0x140114df0
}
namespace leaf {
void Update_Projectile_Effects_AAY(void* self,void* object,const float* position,std::uint8_t forced,std::uint8_t elapsed); // 0x1404c7050
}
namespace leaf {
void Update_Active_Mode_AAY(void* self,std::uint32_t frame); // 0x14028d400
}

namespace leaf {
void* Assemble_Fleet_AAY(void* self,void* script,void* args); // 0x1406a62d0
}

namespace leaf {
std::uint32_t Load_Map_Dialog_AAY(const char* filename); // 0x1400c0110
}

namespace leaf {
std::uint32_t Quick_Load_Map_AAY(); // 0x140068b20
}

namespace leaf {
std::uint32_t Update_Combat_Target_AAY(void* self,void* object,std::uint32_t frame); // 0x140634810
}

namespace leaf {
void Show_Main_Menu_AAY(); // 0x1400c58e0
}

namespace leaf {
void Dispatch_Mouse_Command_AAY(void* self,std::int32_t command,const float* mouse,void* object,void* ability); // 0x140041f70
}
