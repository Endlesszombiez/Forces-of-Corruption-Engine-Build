#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Flush_Selected_Render_Buffer_US(void* self,void* render); // 0x14013b630
std::uint32_t Describe_Named_Object_US(void* self,void* out); // 0x140248cd0
std::uint32_t Describe_Object_Reference_US(void* self,void* out); // 0x140258ce0
float* Compute_Path_Heading_Result_US(void* self,float* out,void* path,std::uint32_t index,const float* point,std::uintptr_t unused,std::uint8_t obstacle,std::uint8_t force); // 0x140639ab0
void Attach_Light_And_Shadow_US(void* self,void* owner); // 0x14014ab40
std::uint32_t Begin_Component_Drag_US(void* self); // 0x140346570
void Clear_And_Wrap_Gadget_Text_US(void* unused,void* gadget,void* input,void* output); // 0x1401c4030
void* Describe_Goal_Functions_US(void* self,void* out); // 0x1404dd970
void Open_Steam_News_US(); // 0x140071cc0
void Set_Formation_Movement_Mode_US(void* self,std::int32_t mode); // 0x14062f550
std::int32_t Add_Megafile_Name_US(void* self,const char* name,std::uint32_t mode,std::uint32_t flags); // 0x140216d20
std::uint64_t Get_Dialog_Text_Entry_US(void* self,std::int32_t id,const std::string* key,std::int32_t index,void* out,void* pair_a,void* pair_b); // 0x1401c41c0
std::uint64_t Get_Dialog_Current_Text_US(void* self,std::int32_t id,const std::string* key,void* out,float* first,float* second); // 0x1401c1020
std::uint32_t Contains_Uppercase_Name_US(void* self,const char* name); // 0x1402610e0
void* Construct_Log_Window_US(void* self); // 0x1405309a0
std::uint8_t Apply_Initial_Effects_US(void* self,void* target); // 0x14037b9e0
std::uint8_t Dispatch_Effect_Event_US(void* self,void* source,std::uint32_t a,std::uint32_t b); // 0x14037cff0
bool Apply_Target_Effects_US(void* self,void* target); // 0x14037cab0
}
namespace leaf {
bool Initialize_Network_Packets_US(std::uint16_t port,std::uint8_t private_addresses); // 0x140208600
void Queue_Player_Playback_US(void* self,std::uint8_t force); // 0x14028ed40
bool Resolve_Path_Ticket_Position_US(void* context,void* object,float* out); // 0x14067c0b0
void* Assign_Triple_Text_Vector_US(void* self,const void* source); // 0x140478270
void Resize_Animation_Tracks_US(void* self,std::int32_t requested); // 0x140148c10
void Send_Loaded_Script_Filenames_US(void* unused,void* target,void* script); // 0x14024fe00
void Clear_Effect_Resources_US(void* self); // 0x140598f50
void Update_Object_Movement_Mask_US(void* self,void* object,std::uint8_t force); // 0x14053acf0
std::uint32_t Load_Formation_US(void* self,void* input); // 0x1404f7530
std::uint8_t Load_Scoped_Plan_US(void* self,void* input); // 0x140692d80
}
namespace leaf {
std::uint32_t Clamp_Player_Indices_US(std::int32_t kind,void* first,void* second); // 0x1401021b0
void Queue_NAT_Request_US(void* self,std::uint32_t first,std::uint32_t second,void* text); // 0x140225bf0
bool Attachment_Covers_Object_US(void* self,void* object); // 0x140386220
void Add_Box_Entry_US(void* self,void* entry); // 0x14020f960
void Remove_GUI_Registrations_US(void* self); // 0x140693750
void Handle_Group_Identity_Event_US(void* self,void* sender,std::uint32_t kind,void* data); // 0x1403bf330
}
namespace leaf {
void* Construct_Rts_Scene_US(void* self); // 0x140272100
std::uint32_t Load_Scene_Environments_US(void* self,void* input); // 0x140273b10
}
