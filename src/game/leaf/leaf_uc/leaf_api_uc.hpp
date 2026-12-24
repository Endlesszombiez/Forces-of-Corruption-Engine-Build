#pragma once
#include <cstdint>
namespace leaf {
void Compute_Formation_Steering_UC(void* self,float* output); // 0x14062d620
std::uint32_t Load_Construction_State_UC(void* self,void* input); // 0x14055a350
void Advance_Movement_Path_UC(void* self); // 0x14050aad0
void Resize_Connection_Descriptions_UC(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t preserve); // 0x140226b50
float Compute_Production_Price_UC(void* unused,void* type,void* object); // 0x140400370
void Update_Weighted_Tasks_UC(void* self,std::int32_t tick); // 0x1406ab6f0
std::uint32_t Load_Membership_List_UC(void* input,void** output); // 0x1404f9590
bool Within_Attachment_Angles_UC(void* self,const float* point); // 0x140383ba0
void* Compute_Path_Angles_UC(void* self,void* output,void* path); // 0x140640cc0
std::uint32_t Remove_Or_Fade_Audio_UC(void* self,void* object,float duration); // 0x1402d5a30
bool Read_Mesh_Buffers_UC(void* self); // 0x140188e50
std::uintptr_t Create_Indexed_Collision_UC(void* self,void* object); // 0x140509090
void Resize_Reference_Lists_UC(void* self,std::uint64_t count); // 0x14025aed0
std::uint32_t Collect_Selected_Objects_UC(void* self,void* output,std::uint8_t selected,std::uint8_t requireEnabled); // 0x140478f90
void* Append_Qword_UC(void* self,const void* value); // 0x14051f720
void* Append_Triple_UC(void* self,const void* value); // 0x140537e20
void Set_Animated_Lighting_UC(void* self,std::uint8_t enabled,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14044b0e0
void* Append_Record104_UC(void* self,const void* value); // 0x140420a00
void* Delete_Simple_Scene_UC(void* self,std::uint32_t flags); // 0x140266c20
std::uintptr_t Append_Name_Value_UC(void* self,const void* value); // 0x14051f830
void* Copy_Wide_Color_UC(void* self,const void* source); // 0x14009f1e0
void* Delete_Rts_Scene_UC(void* self,std::uint32_t flags); // 0x140272d40
std::uintptr_t Append_Indexed_Reference_UC(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1403b5a60
void* Copy_Catalog_UC(void* self,void* source); // 0x140238af0
void* Assign_Dword_Vector_UC(void* self,const void* source); // 0x1404783b0
std::uint32_t Copy_Current_Wide_Record_UC(void* self,void* text,void* first,void* second); // 0x1401e8460
void Resize_Zero_Bytes_UC(void* self,std::uint64_t count); // 0x14007ced0
void Flush_Quads_And_Set_Count_UC(void* self,void* unused,std::uint32_t count); // 0x14013b650
void Resize_Zero_Qwords_UC(void* self,std::uint64_t count); // 0x14053b0a0
bool Append_Wide_String_UC(void* self,const void* text); // 0x1402268e0
void Apply_Type_Fractions_UC(void* self); // 0x1404b71c0
void* Assign_Dual_String_Record_UC(void* self,const void* source); // 0x1402dc4c0
void Append_Weighted_Reference_UC(void* self,void* object,double weight); // 0x14068d8b0
std::uint32_t Load_Grid_Vector_UC(void* unused,void* input,void* output); // 0x140657b00
void Send_Wide_Packet_UC(void* self,const void* text); // 0x140339550
void Ensure_Tactical_AI_UC(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1404b0250
void Append_Reference_And_Id_UC(void* self,void* object,std::uint32_t id,std::int32_t index); // 0x140278ee0
void Send_Key_Packet_UC(void* self,void* object); // 0x1403349e0
void* Assign_Dynamic_Strings_UC(void* self,void* source); // 0x140289940
char* Thread_Path_Stem_UC(const char* path); // 0x1402011a0
void Resize_Zero_Records24_UC(void* self,std::uint64_t count); // 0x14053d530
bool Start_Packet_Handler_UC(void* self,const char* name,void* first,void* second,void* handler,std::uint16_t port); // 0x1402097f0
void* Convert_Ansi_Wide_UC(void* self,const void* source); // 0x1402009a0
void* Create_Property_Pair_UC(void* input,const void* name); // 0x140724840
void* Clone_Custom_Image_UC(void* self); // 0x1401ea7f0
void Set_Registered_Text_UC(void* self,const void* text,void* source,std::uint8_t first,std::uint8_t second,std::uint32_t flags); // 0x14026dd90
void Register_Console_Command_UC(void* self,void* command); // 0x14007d950
void* Assign_Triple_Vector_Record_UC(void* self,const void* source); // 0x140554200
void* Copy_Triple_Vector_Range_UC(const void* first,const void* last,void* output); // 0x140553b60
bool Find_Typed_Name_UC(void* self,std::uint32_t key,void* output); // 0x1405f41e0
bool Extract_Path_Component_UC(const void* prefix,const void* path,void* output); // 0x14021bd60
void Set_Named_Control_Text_UC(void* self,std::int32_t id,const void* name,const void* text); // 0x1401c2760
void Select_Component_UC(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1403def00
bool Add_Connection_UC(void* self,const void* address,void* handler,const char* peer); // 0x140207ee0
void* Assign_Override_Record_UC(void* self,const void* source); // 0x1404b3f10
bool Attach_Object_Parallel_Vectors_UC(void* self,void** record); // 0x1406bfb40
void Replace_Story_Parameters_UC(void* self,const void* match,const void* replacement); // 0x14045db20
void Populate_Component_Buttons_UC(void* self,std::uint8_t enabled); // 0x1403e6550
}
