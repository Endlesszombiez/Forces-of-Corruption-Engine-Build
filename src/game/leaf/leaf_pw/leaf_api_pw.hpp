#pragma once
#include <cstdint>
namespace leaf {
float LandTeamContainerLocomotorBehaviorClass_Get_Movement_Factor_PW(void* self); // 0x1405ab540
std::uint32_t Load_Object_Behaviors_PW(void* object,void* input,std::uint8_t nested); // 0x14039cca0
std::uint32_t Set_Camera_Track_Destination_PW(void* self,float* target,float speed,void* object); // 0x1404aaae0
std::uintptr_t Render_Global_Planet_Icon_PW(); // 0x140092330
std::uintptr_t Render_Planet_Icon_PW(); // 0x1400d6120
void* Get_Occlusion_Render_Pass_PW(const float* color,std::int32_t mode); // 0x14048a3e0
std::uintptr_t DrainLifeAbilityClass_Remove_Target_PW(void* self,void* owner,void* target); // 0x14071af40
bool EatAttackAbilityClass_Start_Attack_PW(void* self,void* owner,void* target); // 0x1406f7c70
bool Get_Garrison_Exit_Position_PW(void* self,void* target,float* result,float* origin); // 0x140444830
bool Raise_Predicted_Path_Height_PW(void* self,std::int32_t frame,float* point,const void* angle,float step); // 0x1406404e0
void Build_Targeting_Reticles_PW(void* self,void* object); // 0x14003ed90
void*** Partition_Instantiated_Goals_PW(void*** out,void** first,void** last,bool(*compare)(void**,void**)); // 0x140720650
}
