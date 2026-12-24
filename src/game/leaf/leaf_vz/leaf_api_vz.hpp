#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Broadcast_Player_List_VZ(); // 0x1400b9960
void Get_Graphics_Detail_VZ(std::uint32_t* level, void* output); // 0x14025e4b0
void Refresh_List_Visibility_VZ(void* self); // 0x1402b59b0
void* Destroy_Tree_Cull_Array_VZ(void* self, std::uint32_t flags); // 0x14029b720
void* Get_Ability_State_VZ(void* self, void* output, void* object, std::int32_t ability); // 0x1402f6410
std::uintptr_t Remove_Planet_Highlight_VZ(void* self, void* script, void* arguments); // 0x1406a8ae0
std::uintptr_t Set_Minimap_Bounds_VZ(void* self, const float* first, const float* second); // 0x14026a570
void* Get_Localized_Name_VZ(void* self, void* output); // 0x1404aef60
void Initialize_World_And_Fog_VZ(void* self); // 0x1403b86f0
bool Dismiss_Nonchat_Dialog_VZ(); // 0x140065d00
void Refresh_Terrain_Shader_Set_VZ(void* self); // 0x14018fe80
bool Average_Enemy_Entries_VZ(void* self,void* source,double* output,std::uint32_t token); // 0x140666b00
bool Average_Owner_Entries_VZ(void* self,void* source,double* output,std::uint32_t token); // 0x140667bf0
std::uint32_t Evaluate_Owner_Difference_VZ(void* self,void* source,double* output); // 0x14066a420
std::uint32_t Evaluate_Token_Ratio_VZ(void* self,void* source,double* output); // 0x1406dabc0
void Destroy_Space_Path_Finder_VZ(void* self); // 0x140596ba0
std::uintptr_t Hide_Game_Object_VZ(void* self,void* script,void* arguments); // 0x14057a5b0
void* Get_Thread_Value_VZ(void* self,void* script,void* arguments); // 0x140255970
void Upload_Minimap_Pixels_VZ(void* self); // 0x14026b060
void Calculate_Spline_Derivatives_VZ(void* self); // 0x1402c8a30
bool Can_Start_Build_VZ(void* self,void* object); // 0x14054c910
void Refresh_Slow_Frame_Profile_VZ(float elapsed); // 0x140215b90
float Get_Production_Deficit_VZ(void* self,std::int32_t index,void* source); // 0x14072a170
void Propagate_Unteamed_Objects_VZ(void* self,void* source,void* target); // 0x1404f3430
void Refresh_Evaluation_Cache_VZ(void* self,void* object); // 0x14065ac40
void Update_Fleet_Widget_VZ(void* self,void* source,void* target,std::uint8_t raid,std::uint8_t fleet_only); // 0x1403df060
void* Find_Or_Add_Lowercase_Key_Map_VZ(void* self,void* source); // 0x140526f60
void Initialize_Credits_VZ(); // 0x14044e5a0
}
