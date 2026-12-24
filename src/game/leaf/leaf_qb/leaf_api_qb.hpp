#pragma once
#include <cstdint>
namespace leaf {
bool Select_Profile_Key_QB(const char* enabled,std::uint32_t key,std::int32_t state); // 0x1400526e0
void Refresh_Continue_Button_QB(); // 0x14008c190
void Clear_Preview_Callbacks_QB(); // 0x1400b62e0
void* Construct_Blob_QB(void* self); // 0x14013a2d0
void* Construct_Renderable_Mesh_QB(void* self); // 0x14014bb50
std::uintptr_t Set_Story_Flag_QB(const char* name,std::int32_t value); // 0x14032b960
std::int32_t Scaled_Tactical_Cost_QB(void* self,void* context); // 0x1403744e0
void Clear_Hero_Clash_Registry_QB(); // 0x1404817f0
void Grow_Qword_Hash_QB(void* self); // 0x140498ba0
bool Insert_Style_QB(void* self,const void* source,std::int32_t index); // 0x1404a79f0
void Grow_Object_Id_Hash_QB(void* self); // 0x1404d6810
void Grow_Composite_Hash_QB(void* self); // 0x1404e0690
void Grow_Name_Hash_QB(void* self); // 0x1404e4fc0
void Assign_Selection_QB(void* self,void* source); // 0x1404fc640
void* Copy_Parameter_Bindings_QB(void* self,void* source); // 0x14064c840
}
