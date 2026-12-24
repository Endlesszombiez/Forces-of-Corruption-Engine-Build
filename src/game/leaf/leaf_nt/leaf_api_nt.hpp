#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Reset_Mode_Object_Flags_NT(); // 0x140036da0
std::uintptr_t Clear_Resource_Hash_NT(void* self); // 0x140048cc0
std::uintptr_t Remove_Reference_NT(void* self,void* reference); // 0x140136ba0
std::uint32_t Select_Item_NT(void* self,std::int32_t id); // 0x140172bd0
void* TextureRectClass_Copy_NT(void* self,const void* source); // 0x1401caf90
void* ModelAnimsListClass_Delete_NT(void* self,std::uint32_t flags); // 0x140263cd0
float Evaluate_Float_Modifiers_NT(void* self); // 0x140281960
std::uint32_t Evaluate_Bool_Modifiers_NT(void* self); // 0x140282290
void* Find_Closest_Filtered_Object_NT(void* self,const float* point,void* type,std::int32_t required,std::int32_t absent,std::int32_t category,std::int32_t excludedId,void* predicate,void* excluded); // 0x1402a8c40
bool In_Land_Object_Radius_NT(void* self,const float* point,void* player,std::uint8_t matches); // 0x1403b8790
void* Delete_Resource_Record_NT(void* self,std::uint32_t flags); // 0x140483c40
std::uintptr_t Validate_Special_Ability_NT(void* self); // 0x14048f2c0
std::uint32_t Delete_Pointer_Array_Elements_NT(void* self); // 0x14048f8c0
std::int32_t Get_Player_Visibility_NT(void* self,void* player); // 0x14050c550
float Get_Record_Progress_NT(void* self,std::int32_t index); // 0x1405294d0
std::uintptr_t Destroy_Text_Crawl_Descriptor_NT(void* self); // 0x1405db720
void* GameObjectTypeWrapper_Destroy_NT(void* self); // 0x140605040
void* Copy_Lua_Record_Range_NT(void* context,void* begin,void* end,void* output); // 0x1406c61d0
}
