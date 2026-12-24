#pragma once
#include <cstdint>

namespace leaf {
void* Construct_Lightning_Bolt_ADE(void* self,const float* start,const float* end,float parameter, const float* displacement,float twist,float radial_scale,float parameter244); // 0x1407e01f0
void* Clone_Lightning_Bolt_ADE(void* self); // 0x1407e0510
void Resize_Plane_Vertices_ADE(void* self,std::uint64_t count); // 0x1407e0120
void Submit_Default_Lightning_Buffers_ADE(void* self,std::uintptr_t unused,std::int32_t buffer, std::uintptr_t,std::int32_t indices); // 0x1407e0dc0
void Destroy_Static_Object_Records_ADE(); // 0x1407ee410
void Destroy_Static_Inspection_Records_ADE(); // 0x1407ea9d0
void Destroy_Static_Reference_Vector_ADE(); // 0x1407ebe00
void Destroy_Static_Reference_List_ADE(); // 0x1407ebaf0
void Destroy_Static_String_Vector_ADE(); // 0x1407e91d0
void Destroy_Static_UI_Strings_ADE(); // 0x1407f3b00
void Destroy_Static_Three_Vectors_ADE(); // 0x1407f8e40
void Destroy_Static_String_Table_ADE(); // 0x1407ee6f0
void Destroy_Thread_Local_String_ADE(); // 0x1407ecf00
void Destroy_Static_Wide_String_ADE(); // 0x1407e9690
void Destroy_Static_Name_ADE(); // 0x1407f1f20
void Destroy_Static_UI_Name_ADE(); // 0x1407f3300
void Destroy_Static_Tree_ADE(); // 0x1407e7fc0
void Destroy_Static_String_Tree_ADE(); // 0x1407eac10
void Destroy_Static_List_And_Vector_ADE(); // 0x1407ed420
void Destroy_Static_String_List_And_Vector_ADE(); // 0x1407ede10
void Release_Static_Pair_ADE(); // 0x1407eb660
void Destroy_Static_List_Nodes_ADE(); // 0x1407f17e0
void Destroy_Static_Service_ADE(); // 0x1407fc130
void Destroy_Static_Animation_Pair_ADE(); // 0x1407f0d30
void Delete_Static_Optional_Object_ADE(); // 0x1407f4420
void Destroy_Static_Owned_Table_ADE(); // 0x1407f8b00
std::uintptr_t Release_Static_Member_ADE(std::uintptr_t,std::uintptr_t pass_rdx, std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1407f18d0
void Destroy_Static_Critical_Section_ADE(); // 0x1407ed410
void Destroy_Static_Galactic_Pathfinder_ADE(); // 0x1407e6920
void Destroy_Static_AI_Data_Manager_ADE(); // 0x1407e6ba0
void Destroy_Static_Thread_ADE(); // 0x1407edbc0
void Destroy_Static_Refcount_ADE(); // 0x1407f46d0
void Destroy_Static_Marshaller_A_ADE(); // 0x1407f9360
void Destroy_Static_Marshaller_B_ADE(); // 0x1407f93b0
void Destroy_Static_Pass_Records_ADE(); // 0x1407f2fe0
void Destroy_Static_Camera_System_ADE(); // 0x1407ef240
void Destroy_Static_Owned_Record_Map_ADE(); // 0x1407f1f90
void Destroy_Static_Two_Map_Owner_ADE(); // 0x1407f20d0
void Destroy_Static_Text_Resources_ADE(); // 0x1407efb70
void Destroy_Static_Effect_Resources_ADE(); // 0x1407ef8e0
void Destroy_Static_Log_Window_ADE(); // 0x1407f4f90
void Destroy_Static_Audio_System_ADE(); // 0x1407ed730
}
