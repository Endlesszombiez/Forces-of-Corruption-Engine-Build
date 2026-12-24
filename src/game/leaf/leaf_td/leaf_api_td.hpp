#pragma once
#include <cstdint>
namespace leaf {
void* Vector96_At_TD(void* self, std::uint64_t index); // 0x140025960
void Grow_Zero_Vector16_TD(void* self, std::uint64_t count); // 0x140057ec0
void Grow_Zero_Record24_Vector_TD(void* self, std::uint64_t count); // 0x1403eed70
void* Grow_Fill_Dword_Vector_TD(void* self,std::uint64_t count,const void* value); // 0x1403eea40
void* Insert_Word_Reallocate_TD(void* self,void* position,const std::uint16_t* value); // 0x140152690
void* Insert_String_Move_Reallocate_TD(void* self,void* position,void* source); // 0x140025550
void* Insert_String_Copy_Reallocate_TD(void* self,void* position,const void* source); // 0x14010c910
void* Insert_Triple_Move_Reallocate_TD(void* self,void* position,void* source); // 0x1404385d0
void* Insert_Indexed_Reference_Reallocate_TD(void* self,void* position,const void* source); // 0x14012e9e0
void* Find_Or_Insert_U32_Pair_TD(void* self,const std::uint32_t* key); // 0x14010f3c0
void Set_U32_Matrix_Map_TD(const std::uint32_t* key,const void* value); // 0x14025d660
void Apply_Camera_Range_TD(void* self); // 0x14013d820
void Build_Terrain_Shadow_Geometry_TD(void* self); // 0x140130230
void Accumulate_Spherical_Basis_TD(float* output,void (*callback)(const float*,float*)); // 0x140236d40
void* Grow_Insert_WString_TD(void* self,std::uint64_t added,std::uintptr_t /*unused*/,std::uint64_t position,const void* text,std::uint64_t length); // 0x1400bf830
void* Terrain_Point_At_Origin_TD(void* self,void* output,float x,float y,void* normal); // 0x140156b40
void* Object_Bone_Position_TD(void* /*unused*/,void* output,void* object); // 0x14042e280
void* Destroy_Shadow_List_TD(void* self); // 0x1401385f0
void* Destroy_GameObject_Reference_List_TD(void* self); // 0x14029a9d0
bool Scan_XML_Token_End_TD(void* self,std::uint8_t* delimiter); // 0x14023a0d0
bool Remove_Persistent_Tracking_TD(void* self,void* object); // 0x1404bb690
std::uintptr_t Restore_Render_State_TD(void* self); // 0x1401ae560
void* Find_Broadcaster_Player_TD(void* self,std::int32_t id); // 0x140334220
void Reset_Resource_Records_TD(void* self); // 0x14022a030
void Propagate_Object_Color_TD(void* self,std::uint8_t disabled); // 0x1401f5340
bool Any_Eligible_Target_TD(void* self,void* object,void* target); // 0x140326920
void* Select_Object_Color_TD(void* self,void* player); // 0x140396190
void* Adjust_Camera_Terrain_Height_TD(void* self,void* output,const float* position); // 0x1405c9090
} // namespace leaf
