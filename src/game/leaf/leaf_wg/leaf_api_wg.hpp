#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Evaluate_Weighted_Output_WG(void* self,void* input,double* output); // 0x1406db250
bool Average_Default_Entries_WG(void* self,void* source,double* output); // 0x1406682b0
void Handle_Lobby_Membership_WG(void* self,void* event); // 0x1400726d0
std::uintptr_t Destroy_AI_Diagnostics_WG(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1405f6540
void Play_Music_Name_WG(const char* name); // 0x140105c90
void Disable_Named_Ability_WG(void* self,void* object); // 0x1406f5cc0
void Handle_Evaluation_Event_WG(void* self,std::uintptr_t unused_rdx,std::uintptr_t unused_r8,void* event); // 0x140661a50
std::uintptr_t Open_Mouse_Preview_WG(); // 0x1400c6e80
void Set_Revert_Countdown_WG(float seconds); // 0x14012ad20
void Print_Owner_Diagnostics_WG(void* self); // 0x1405f6cf0
void* Merge_Curve_Keys_WG(void* self,void* output,void* source); // 0x14016f230
}
namespace leaf {
std::uint32_t Load_Waypoint_Collections_WG(void* self,void* input); // 0x1405389d0
void* Any_Static_Collider_WG(void* self,void* script,void* args); // 0x1406a4980
void Print_Proposed_Set_WG(void* self); // 0x1406c7ff0
void Print_Target_Perception_WG(void* self); // 0x1404db8d0
std::uint32_t Evaluate_Normalized_Tokens_WG(void* self,void* request,std::uint32_t key,double* output); // 0x1406dc940
std::uint32_t Evaluate_Request_Ratio_WG(void* self,void* request,double* output,std::uint8_t alternate); // 0x14072e530
}
namespace leaf {
void* Create_Difficulty_Conversion_WG(); // 0x1405de400
void* Create_Occupation_Conversion_WG(); // 0x1405e1820
void Parse_Campaign_Database_WG(void* self,void* cursor); // 0x1404af4a0
void Apply_Quantized_Position_WG(void* self); // 0x1405aec70
}
namespace leaf {
void* Set_GUI_Text_Color_WG(void* self,void* script,void* arguments); // 0x1406a8650
void Add_Land_Unit_Evaluation_WG(void* self,void* object); // 0x1406b8b40
}
namespace leaf {
std::uint32_t Assign_Contrast_Group_WG(void* self,void* owner,void* type,std::int32_t start,void* order); // 0x140729830
std::int32_t Collect_Radius_Targets_WG(void* self,void* source,void* center,void* output); // 0x1406fcd60
std::uint32_t Evaluate_Relative_Unit_Value_WG(void* self,void* request,double* output); // 0x14065b450
}
namespace leaf {
std::int32_t Find_Occupying_Owner_WG(void* self,std::uint8_t* contested,std::int32_t selector); // 0x140500a00
void Share_Contained_Visibility_WG(void* self,void* source,void* target); // 0x1404309a0
}
namespace leaf {
void Print_Scored_Set_WG(void* self); // 0x1404dbff0
void Print_All_Player_Diagnostics_WG(); // 0x140475f30
void Toggle_Player_Allegiance_WG(void* self); // 0x140689be0
}
namespace leaf {
bool Place_Grid_Object_WG(void* self,void* object,std::int32_t gridX,std::int32_t gridY,const float* matrix,float angle,std::uint8_t skipTerrain,std::uint8_t apply,float* output,std::int32_t index,std::uint8_t defer); // 0x1403c0800
}
