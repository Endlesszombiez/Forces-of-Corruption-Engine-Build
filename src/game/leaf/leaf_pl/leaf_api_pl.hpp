#pragma once
#include <cstdint>
namespace leaf {
void GUIGadgetListboxClass_Reset_Colors_PL(void* self); // 0x1401ce200
bool Population_Has_Capacity_PL(void* self,void* type,std::int32_t player,std::uint8_t includeProduction); // 0x1402ac320
std::int32_t Create_Selection_Controls_PL(void* self,void* objects,std::int32_t first,std::uint8_t enabled,void* extra); // 0x1403d7470
std::int32_t Contained_Object_Cost_PL(void* self,void* target); // 0x1404313e0
bool Pay_Contained_Object_Cost_PL(void* self,void* target); // 0x140434720
float Modified_Build_Cost_PL(void* self,void* type); // 0x140496f00
void Camera_Orbit_Delta_PL(void* self,float* delta); // 0x1404ac830
float* Find_Ring_Position_PL(void* self,float* output,void* object,const float* center,std::uint8_t turn,float radius,std::uint32_t blockedMask,std::uint64_t ignored,void* exclusions); // 0x14059caa0
float Team_Adjust_Speed_PL(void* self,float speed,float lower,float upper); // 0x1405ca4c0
}
