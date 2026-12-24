#pragma once
#include <cstdint>
namespace leaf {
bool Select_Collision_Pair_PX(void* self); // 0x140681d30
bool Objects_Can_Separate_PX(void* first,void* second); // 0x140686500
bool PersonalFlameThrowerAbilityClass_Activate_PX(void* self,void* source,void* target); // 0x140705bb0
std::uintptr_t ForceLightningAbilityClass_Remove_Target_PX(void* self,void* source,void* target); // 0x1406fd3d0
std::uintptr_t HackAbilityClass_Remove_Target_PX(void* self,void* source,void* target); // 0x140701860
std::uint32_t TreadScrollBehaviorClass_Update_PX(void* self,void* object,std::uint32_t frame); // 0x140629760
bool Load_Bomber_Manager_PX(void* self,void* input); // 0x1404947a0
void Pack_Queued_Events_PX(void* self); // 0x1403b03e0
std::uintptr_t Initialize_Bomber_Manager_PX(void* self,void* mode); // 0x140493d50
std::uint32_t Return_Camera_To_Current_PX(void* self,float seconds); // 0x1404ac1d0
bool Build_Collision_Path_Bounds_PX(void* self,float* bounds,std::uint32_t* kind); // 0x140677650
}
