#pragma once
#include <cstdint>
namespace leaf {
bool Average_Valid_Targets_RN(void* self,void* context,double* output); // 0x14066e220
void Release_Two_Object_Ids_RN(void* self); // 0x1403bac00
float Get_Speed_Fraction_RN(void* self); // 0x140396df0
std::uintptr_t Stop_Texture_Manager_RN(void* self); // 0x140263300
std::uintptr_t Append_Filtered_Modes_RN(void* self,void* record,void* output); // 0x1401a9620
std::uintptr_t Refresh_Occlusion_Attachments_RN(void* self,std::uint8_t add,const float* color); // 0x1403939f0
bool Remove_Task_And_Charge_Budget_RN(void* self,void* object,void* task); // 0x1406c1e80
bool Maximum_Target_Group_Count_RN(void* self,void* context,double* output); // 0x1406699c0
void* Destroy_Steam_Async_Socket_RN(void* self); // 0x14006b3e0
void* Delete_Steam_Async_Socket_RN(void* self,std::uint32_t flags); // 0x14006c340
void Destroy_Texture_Resources_RN(void* self); // 0x140268740
void* Delete_Text_Record_Array_RN(void* self,std::uint32_t flags); // 0x14047ae70
std::uint8_t Save_Path_Record_RN(void* self,void* writer); // 0x1405c7d90
bool Initialize_Steam_Interfaces_RN(void* self); // 0x14006afa0
void Notify_Capture_Behavior_RN(void* self,void* object,std::int32_t player); // 0x140444310
bool Can_Use_Path_Facing_RN(void* self); // 0x140410170
std::uintptr_t Detach_Object_And_Children_RN(void* self,void* object,std::uint8_t preserveMovement); // 0x14037ade0
void* Construct_Setup_Phase_Manager_RN(void* self,void* owner); // 0x1403bd080
void* Find_First_Collidable_RN(void* self,std::int32_t player,const float* start,const float* finish,void* result,void** hit,void* excluded,std::uint32_t mask); // 0x1402abcf0
bool Is_Visible_To_Player_RN(void* self,std::int32_t player); // 0x14050bf10
std::uintptr_t Stop_Movie_Rendering_RN(); // 0x14044f130
void Destroy_Type_Record_RN(void* self); // 0x14033c160
}
