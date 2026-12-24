#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Pair32_SY(void* self,void* position,const void* value); // 0x1401529a0
void* Insert_Double_SY(void* self,void* position,const void* value); // 0x14040b770
void* Insert_Pair32_Allocated_SY(void* self,void* position,const void* value); // 0x140514000
void* Insert_Qword_Memmove_SY(void* self,void* position,const void* value); // 0x140366c60
void* Insert_Record28_SY(void* self,void* position,const void* value); // 0x14016bc40
void* Reset_Record24_Capacity_SY(void* self,std::uint64_t count); // 0x14060de60
void Resize_RefValue_SY(void* self,std::uint64_t count); // 0x140693f90
void* Find_Or_Insert_Key64_SY(void* self,const std::uint64_t* key); // 0x14017add0
bool Insert_Valid_Player_Id_SY(void* self,std::int32_t id); // 0x140694a30
void* Destroy_Component_References_SY(void* self,std::uint32_t flags); // 0x1402dcc30
void Notify_Behavior22_SY(void* self); // 0x1403a59c0
void* Copy_Animation_Request_SY(void* self,void* destination); // 0x140395b30
std::uint32_t Receive_Datagram_SY(void* self,char* buffer,std::int32_t length,std::int64_t* received,void* endpoint); // 0x1402272f0
void Clear_Mutex_List_SY(void* self); // 0x140219f10
float Refund_Remaining_Credits_SY(void* self,void* source,void* player); // 0x1404023d0
bool Draw_Vertex_Range_SY(void* self,std::int32_t kind,void* range,std::uint8_t consume); // 0x140185c00
bool Append_Weighted_Reference_SY(void* self,void** reference,float weight); // 0x1406a38c0
bool Initialize_Render_Application_SY(void* window,void* focus,void* configuration,std::uint8_t reference,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor); // 0x14013ed50
void* Grow_Quantized_Animation_SY(void* self,std::uint64_t count,const std::uint8_t* tag); // 0x1401a1620
void Assign_Tooltip_Vector_SY(void* self,const void* first,const void* last); // 0x14040aa20
bool Append_Timed_Action_SY(void* self,const std::uint8_t* kind,const void* key,const char* name,float delay); // 0x14035b380
void* Construct_Action_Settings_SY(void* self); // 0x140526890
void Set_Drag_Position_SY(void* self,const float* position); // 0x140353350
void Poll_Dialog_Votes_SY(void* self); // 0x1404908c0
void* Destroy_Hierarchical_Model_SY(void* self); // 0x14012b760
void Post_Fleet_Management_Events_SY(void* self,void* widget); // 0x1403cf660
std::uint32_t Refresh_Fleet_Widgets_SY(void* self); // 0x1403e3a20
}
