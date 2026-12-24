#pragma once
#include <cstdint>
namespace leaf {
void* Random_Cylinder_Point_KP(void* self,float* out); // 0x1401a60a0
void Destroy_Child_Container_KP(void* self); // 0x1401a8770
std::uint32_t Set_Camera_Look_At_KP(void* self,const void* eye,const void* target,const void* up); // 0x1401ab5e0
void* Construct_Camera_KP(void* self); // 0x1401ab760
void Apply_Oblique_Clip_Plane_KP(void* self); // 0x1401acb60
bool Ray_Patch_Hit_KP(void* self,std::int32_t x,std::int32_t y,void* ray,void* hit); // 0x1401b92a0
void* Construct_Light_Context_KP(void* self); // 0x1401ba6f0
bool Insert_Wide_Character_KP(void* self,std::int32_t index,std::uint16_t character); // 0x1401d2720
void* Lookup_String_Or_Bad_Value_KP(void* self,void* out,std::int32_t key); // 0x1401dc0e0
void* Construct_Text_State_KP(void* self,void* context); // 0x1401e03f0
void* Copy_Text_Record_KP(void* dest,const void* source); // 0x1401fda50
void Destroy_Text_Record_KP(void* self); // 0x1401fdb70
bool Is_Registered_Key_KP(std::uint64_t key); // 0x1401feb70
void Set_Unique_Slot_Pair_KP(void* self,std::int32_t index,const void* pair); // 0x140212420
void Set_Unique_Slot_Values_KP(void* self,std::int32_t index,std::int32_t key,std::int32_t value); // 0x140212520
void Erase_Hash_Key_KP(void* self,std::uint64_t key); // 0x140221440
void* Destroy_Wide_Record_Array_KP(void* self,std::uint32_t flags); // 0x140226690
void Release_All_Samples_KP(void* self); // 0x14022a3d0
void Remove_Registry_Object_KP(void* self); // 0x14022e820
void* Destroy_Spline_KP(void* self); // 0x14022fac0
// Appended entry points for existing recovered helpers.
float* Degrees_Pair_To_Direction_Entry(float* out,float first,float second); // 0x1401bb050
void Grid_Scaled_Sample_Int16_Entry(void* self,std::int32_t x,std::int32_t y,float* out); // 0x140135a70
bool Ray_Triangle_Hit_Test_Entry(void* ray,void* triangle,void* hit); // 0x14020c410
void Destroy_Thirteen_WString_Members_JA_Entry(void* self); // 0x140226370
}
