#pragma once
#include <cstdint>
namespace leaf {
void Update_Fleet_Summary_YZ(void* self,std::int32_t frame); // 0x1401154a0
std::uintptr_t Set_Corruption_Model_YZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402fa810
float Get_Type_Minimum_Extent_YZ(void* self); // 0x140372ec0
float Get_Type_Footprint_YZ(void* self); // 0x140373b50
bool Reload_Changed_Radar_YZ(void* self); // 0x140356960
void Add_Ability_Target_YZ(void* self,void* object); // 0x1402e7ed0
void* Create_Target_Group_YZ(void* self,void* target,void* groups); // 0x14066fb30
std::uint8_t Save_Small_Script_State_YZ(void* self,void* script,void* writer); // 0x1406a1b90
std::uint8_t Save_Large_Script_State_YZ(void* self,void* script,void* writer); // 0x140723e70
void Collect_Particle_Indices_YZ(void* self,float* const* matrix,std::int32_t* output); // 0x14015e690
void Refresh_Planet_Conflict_Labels_YZ(); // 0x1404e4670
std::uint32_t Add_Positioned_Text_YZ(void* self,const void* text,const float* position); // 0x1402de390
void Load_Ten_Render_Models_YZ(void* self,const char* filename); // 0x1402fab80
void Add_Screen_Text_YZ(void* self,const void* text,const char* key,float duration,std::int32_t clock,std::uint8_t hidden,const float* color); // 0x1402dfd10
void Open_Income_Summary_YZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14010f5a0
void* Create_Fill_Rate_Test_YZ(std::int32_t quads); // 0x1401841d0
void Resume_Script_Threads_YZ(void* self); // 0x140247a90
void Draw_Terrain_Decorations_YZ(void* self,void* descriptor); // 0x1401946f0

void* Construct_Terrain_YZ(void* self); // 0x140130b60

void Update_Object_Ability_Labels_YZ(void* self,void* object); // 0x140307de0

void Update_Particle_Group_YZ(void* self,float delta); // 0x140171120

std::uintptr_t Select_Camera_Object_YZ(void* self); // 0x1402cd0d0

std::uint32_t Update_Walk_Locomotor_YZ(void* self,void* object,std::int32_t frame); // 0x14061e930
}
