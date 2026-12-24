#pragma once
#include <cstdint>
namespace leaf {
bool Reset_Steam_Interfaces_RS(void* self); // 0x14006b2e0
bool Attach_And_Detach_Object_RS(void* self,void* source,void* object,std::uint8_t preserve); // 0x140379d30
std::uint8_t Save_Extended_Path_RS(void* self,void* writer); // 0x140684be0
float Evaluate_Distance_Weight_RS(void* self,void* first,void* second); // 0x1405e91a0
void* GalacticModeClass_Delete_RS(void* self,std::uint32_t flags); // 0x1404b1490
void Flush_Deferred_Maps_RS(void* self); // 0x140589d90
float Sum_Category_Weights_RS(void* self,std::uint64_t categories,void* player,std::uint8_t desired,float factor); // 0x140656400
void Restore_Model_Animations_RS(void* self,float time);
void Update_Model_Animations_RS(void* self,float time,std::uint8_t force); // 0x140265280
std::uintptr_t Handle_Target_Signal_RS(void* self,void* signal,std::uint32_t code); // 0x14072c130
std::uintptr_t alD3dTerrainRender_Destroy_RS(void* self); // 0x14018e830
void Update_Selection_Marker_RS(void* self,const float* point); // 0x1403c9ab0
}
