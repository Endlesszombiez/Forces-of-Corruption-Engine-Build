#pragma once
#include <cstdint>
namespace leaf {
void Prepare_Particle_Group_ZE(void* self, void* camera, std::uint8_t selected); // 0x1401721c0
void Prepare_Particle_Task_ZE(void* self, void* camera, std::uint32_t first, std::uint32_t last); // 0x140174e40
void Resume_Production_ZE(void* self); // 0x1405f8310
void* Delete_AI_Execution_System_ZE(void* self, std::uint32_t flags); // 0x140524da0
std::uintptr_t Set_Command_Widget_Value_ZE(void* self, float value, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140311a60
std::uint32_t Save_Production_ZE(void* self, void* writer); // 0x1405f7f80
std::uint32_t Save_Scoring_Manager_ZE(void* self, void* writer); // 0x140487870
void Remove_Object_From_Terrain_Grid_ZE(void* self, void* object); // 0x140629300
void Create_Command_Icon_Row_ZE(void* self,std::int32_t x,std::int32_t active,std::int32_t count,std::uint8_t finish,std::uint8_t alternate,std::int32_t y,const char* text,const float* color); // 0x1402ec0b0
void Flash_Command_Component_ZE(void* self,void* component,std::uint8_t arrow,float duration,std::uint32_t parameter,const char* text); // 0x1402f50c0
std::uint32_t Purge_AI_Goals_ZE(void* self,void* script,void* arguments); // 0x14069c750
std::int32_t Get_Neutralized_Type_Count_ZE(void* self,void* type,std::int32_t playerID); // 0x1404859a0
void Remove_Priority_Goal_Objects_ZE(void* self,float fraction); // 0x1405fefd0
void Update_Invading_Forces_Preview_ZE(); // 0x1400dc200
void Detach_Fleet_At_Planet_ZE(void* self,void* fleet,void* planet); // 0x1404358c0
std::uint32_t Find_Clear_Path_Position_ZE(void* self,void* path,float padding,float* distance,float* output,float* next,void* spatial,void* search); // 0x14067ad20
std::int32_t Create_Render_Device_ZE(); // 0x1401797f0
std::uint32_t Build_Object_Tooltip_ZE(void* self,void* component); // 0x1402f0af0
void Build_Entry_Tooltip_ZE(void* self,std::int32_t index); // 0x1402ec600
void Build_Matchup_Tooltip_ZE(void* self,void* good,void* bad); // 0x1402ea810
std::uint8_t Build_Formation_Positions_ZE(void* self,const float* position,const float* angles,void* type,std::int32_t player,std::uint8_t zones,void* output,void* bits,std::uint32_t count,std::uint8_t bypass_grid,void* exclusions,std::uint8_t filter12,std::uint8_t filter13); // 0x1403b6170
}
