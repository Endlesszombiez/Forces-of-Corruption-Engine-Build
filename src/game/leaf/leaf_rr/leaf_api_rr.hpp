#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Enumerate_Adapter_Devices_RR(void* self,void* adapter,void* formats); // 0x1401a89a0
void Reset_Type_Manager_RR(void* self); // 0x140332920
void Reset_Radar_Resources_RR(void* self,std::uint8_t preserve); // 0x140359830
std::uint32_t Enumerate_Adapters_RR(void* self); // 0x1401a98e0
std::uintptr_t Render_Terrain_Targets_RR(void* self); // 0x1403ba400
void Clear_Movement_Target_RR(void* self); // 0x1405c9ca0
void Initialize_Path_Object_List_RR(void* self); // 0x140509120
void Update_Production_Time_RR(void* unused,void* object,void* values); // 0x14054d8f0
std::uintptr_t Position_Credits_Component_RR(void* self,const float* position,void** component); // 0x1402fccb0
void* Query_Projectile_Hit_RR(void* unused,void* result,void* object,const float* end); // 0x1404c97a0
float Score_Grid_Threats_RR(void* self,std::int32_t x,std::int32_t y,std::uint64_t mask,void* player,std::uint8_t relation,float adjustment,void* excluded,void* faction); // 0x1406545d0
}
