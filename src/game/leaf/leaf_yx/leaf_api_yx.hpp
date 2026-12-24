#pragma once
#include <cstdint>
namespace leaf {
void Set_Weather_Choice_YX(void* self,std::uint32_t choice,std::uint8_t update); // 0x140364f00
std::uintptr_t Append_Particle_Flag_YX(void* self,std::uint8_t flag,float time); // 0x140162660
void Rebuild_Terrain_Cell_YX(void* self,std::int32_t x,std::int32_t y,std::uint8_t geometry,std::uint8_t layers,std::uint8_t colors); // 0x14018fb60
void Free_Script_Pool_YX(); // 0x140244cc0
std::uint32_t Save_Global_Values_YX(void* writer); // 0x1402566e0
void Get_Type_Dimensions_YX(void* self,float* width,float* length); // 0x140371be0
float Get_Type_Height_YX(void* self); // 0x140372e20
std::uint32_t Save_Value_Map_YX(void* self,void* writer); // 0x1405f4a70
std::uint8_t Save_Blocking_Status_YX(void* self,void* script,void* writer); // 0x1406af9b0
void Render_Expanded_Ribbons_YX(void* self,void** camera,void* context); // 0x140191fe0
void* Find_Or_Create_Type_Icon_YX(void* self,void* type,std::uint8_t second,std::uint8_t front); // 0x1402deba0
void Create_Hero_Icons_YX(void* self); // 0x1402fa890
void Create_Corruption_Icon_YX(void* self); // 0x1402e0370
void Show_Production_Summary_YX(void* mode); // 0x140117c80
std::uintptr_t Update_Stopped_Collision_YX(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140687570
bool Check_Path_Overrun_YX(void* self,void* path,const float* position); // 0x140646c90
void Create_UI_Effect_YX(void* self,const float* position,float lifetime,std::uint32_t style,std::uint8_t highlight,void* context); // 0x1402de700
float Evaluate_Production_Priority_YX(void* self,std::int32_t index,void* context); // 0x140726010
void Collect_Unknown_Selection_Icons_YX(void* self,std::int32_t index); // 0x14030f4e0
void Collect_Space_Selection_Icons_YX(void* self,std::int32_t index,void* player); // 0x14030fd00
void Render_Forecast_Paths_YX(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14003e240
float Evaluate_Camera_Fov_YX(void* self,std::int32_t frame); // 0x14049bdf0
void Update_Timed_Text_YX(void* self,float delta); // 0x14031d750
void Initialize_Galactic_Perception_YX(void* self); // 0x1404e2060
}
