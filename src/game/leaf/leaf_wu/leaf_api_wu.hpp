#pragma once
#include <cstdint>
namespace leaf {
void Update_Selected_Global_WU(void* input); // 0x140346930
bool Evaluate_Default_Maximum_WU(void* self,void* request,double* output); // 0x1406e39f0
std::uint8_t Evaluate_Alternate_Context_Ratio_WU(void* self,void* request,double* output); // 0x14072de50
void Send_Steam_Chat_Kind8_WU(void* self,std::uintptr_t data); // 0x1400785c0
void Reset_And_Queue_Speech_WU(const char* name); // 0x1401098e0
void* Create_Lua_FOW_Cells_WU(std::int32_t pool_index); // 0x1406a5480
void* Destroy_AI_Template_System_WU(void* self,std::uint32_t flags); // 0x1406bba30
void* Destroy_AI_Perception_System_WU(void* self,std::uint32_t flags); // 0x1404db190
void Print_AI_Diagnostic_List_WU(void* self); // 0x140611120
void Play_Intro_Movie_WU(const char* name,std::uint8_t loop); // 0x140105e00
std::uintptr_t Enable_Distance_Fog_WU(void* self,void* script,void* parameters); // 0x1406aab90
}
namespace leaf {
void* Create_Formation_Formup_Wait_Enum_WU(); // 0x1405dddc0
void* Create_Light_Effect_Enum_WU(); // 0x1405e4a80
void* Create_Space_Collision_Enum_WU(); // 0x1405eacd0
void* Create_Cell_Passability_Enum_WU(); // 0x1405dd090
void* Create_Corruption_Type_Enum_WU(); // 0x1405e0590
}
namespace leaf {
void Destroy_Container_Owner_WU(void* self); // 0x140526d00
bool Initialize_Editor_Context_WU(void* self,std::uint32_t mode,void* window); // 0x14028ab50
void Update_Collision_Command_WU(void* self); // 0x140684cf0
void* Find_Nearest_Space_Field_WU(void* self,void* script,void* parameters); // 0x14069f060
}
namespace leaf {
bool Load_Music_Event_Database_WU(void* self,const void* filename); // 0x1402d2370
void Shutdown_Text_ID_Tracking_WU(); // 0x140120800
void Attack_Target_If_In_Range_WU(void* self,void* target); // 0x1404f5e30
}
namespace leaf {
void* Find_Nearest_WU(void* self,void* script,void* parameters); // 0x14069e7c0
}
namespace leaf {
std::uint32_t Place_Formation_Members_WU(void* self,std::uint8_t move,const float* direction); // 0x1405ac970
}
namespace leaf {
void Refresh_Ground_Threat_Map_WU(void* self); // 0x14053a400
}
namespace leaf {
void* Create_Movement_Class_Enum_WU(const void* prefix,const void* enumName); // 0x14046c120
}
namespace leaf {
bool Load_Campaign_Database_WU(void* self,const void* input,std::uint8_t update); // 0x140479fe0
}
namespace leaf {
bool Load_SFX_Event_Database_WU(void* self,const void* input,std::uint8_t update); // 0x1402d5df0
void Update_Object_Render_Color_WU(void* self,std::uint8_t use_owner,const float* override_color,std::uint8_t force); // 0x1403935b0
bool Find_Perception_Connection_WU(void* self,void* player,void* candidates,std::uint32_t source,void* output,std::uint8_t simple); // 0x1403ef6a0
}
