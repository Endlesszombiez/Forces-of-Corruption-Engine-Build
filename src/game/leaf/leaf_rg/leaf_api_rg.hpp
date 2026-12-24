#pragma once
#include <cstdint>
namespace leaf {
void Position_Story_Camera_RG(void* self); // 0x140461080
std::uintptr_t Bake_Relative_Transform_RG(void* self); // 0x14013fab0
void* Model_Copy_Construct_RG(void* self,void* source,void* context); // 0x140263760
std::uintptr_t Dispatch_Node_Callback_RG(void* self); // 0x14034cf10
void Start_Fade_RG(void* self,float duration); // 0x14044b300
void* Delete_Story_Event_RG(void* self,std::uint32_t flags); // 0x1404510a0
std::uint32_t Find_Local_Steam_Player_RG(void* self); // 0x14006dd90
void Clamp_Camera_X_RG(); // 0x14003c8d0
void* Construct_Locomotor_Common_RG(void* self); // 0x14042b9f0
bool Zone_Is_Reachable_RG(void* self,void* object,std::int32_t category,std::uint8_t prepared); // 0x14073f8c0
void* Clear_Persistent_Units_RG(void* self); // 0x1404f3290
void Destroy_Tables_RG(void* self); // 0x1401a9830
void Destroy_String_Pair_RG(void* self); // 0x140355840
void* Resolve_Indexed_Object_Type_RG(void* self,std::int32_t index,std::uint32_t key); // 0x1402acfb0
void Update_Terrain_Region_RG(void* self,std::int32_t x0,std::int32_t x1,std::int32_t y0,std::int32_t y1,std::uint8_t reset,std::uint8_t first,std::uint8_t second); // 0x140133bf0
void* Copy_Shared_Record_RG(void* self,const void* source); // 0x140349230
std::uintptr_t Set_Signal_Target_RG(void* self,void* target,void* shared); // 0x1402594a0
bool Count_Valid_Targets_RG(void* self,void* context,double* output); // 0x14066e2c0
void* Reset_Reference_Vector_RG(void* self,void* buffer,std::uint64_t count,std::uint64_t capacity); // 0x1404d6540
void Release_All_References_RG(void* self); // 0x1403789e0
void* Ensure_Object_Mask_RG(void* self,void* object,std::uint8_t* created); // 0x140538370
std::uintptr_t Release_Steam_State_RG(void* self); // 0x14006b850
void* Delete_Skeleton_Constants_RG(void* self,std::uint32_t flags); // 0x1401482d0
void Clear_Global_Render_State_RG(std::uint8_t defer); // 0x1400c6440
}
