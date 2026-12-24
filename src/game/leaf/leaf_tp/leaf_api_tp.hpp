#pragma once
#include <cstdint>
namespace leaf {
void* Create_Packet_Handler_TP(void* unused, std::uint16_t port); // 0x140208a00
void* Clone_Pushbutton_TP(void* self); // 0x1401ef2c0
void* Clone_Progressbar_TP(void* self); // 0x1401f2870
bool Submit_Target_Path_TP(void* self, const std::uint32_t* direction); // 0x1405ad3f0
void* Clone_D3d_Effect_Instance_TP(void* self); // 0x14018cbf0
void Collect_Behavior_Names_TP(void* self, void* names); // 0x1404c33d0
bool Maximum_Production_Timing_TP(void* self,void* object,double* result); // 0x140669b00
void Set_Planet_Event_Parameter_TP(void* self,std::int32_t parameter,void* values); // 0x1405dc5f0
std::int32_t Count_Visible_Lights_TP(std::int32_t* first,std::int32_t* second); // 0x14026f0f0
void* Clone_Listbox_TP(void* self); // 0x1401ce010
std::uint32_t Locked_Member_Checksum_TP(void* self,std::int32_t id,std::int32_t member); // 0x140219d30
void Dispatch_Modified_Gui_Event_TP(void* self,void* source); // 0x1401e6590
std::uint32_t Load_Construction_Lists_TP(void* self,void* input); // 0x140497900
std::uint8_t Register_Firewall_Application_TP(void* self); // 0x140224500
void Refresh_Network_Profile_TP(void* self); // 0x140338e80
std::uint32_t Calculate_Frame_CRC_TP(void* self,std::uint32_t* noScoring); // 0x14027c3d0
void Notify_Object_Arrival_TP(void* self,void* object); // 0x1402b3670
bool Select_Matching_Category_TP(void* self,void* type,std::uint8_t notify); // 0x14003a8a0
void Populate_Language_Options_TP(); // 0x1400f7960
void Populate_Resolution_Options_TP(); // 0x140128ee0
void Post_Guarding_Story_Event_TP(void* self,void* units,void* target); // 0x14032ee40
std::uint8_t Read_Lobby_Options_TP(void* unused,std::uint64_t lobby,void* result); // 0x1400757a0
}
namespace leaf {
void* Convert_Wide_To_Bytes_TP(void* self,void* result,const std::uint16_t* first,const std::uint16_t* last); // 0x140582d70
}
namespace leaf {
std::uint32_t Load_Atlas_Index_TP(void* self,const void* filename); // 0x140238e80
}
namespace leaf {
std::uintptr_t Populate_Graphics_Detail_TP(void* self); // 0x14007fef0
}
namespace leaf {
void Draw_Fullscreen_Background_TP(); // 0x140183580
}
namespace leaf {
void Update_Animated_Skeleton_TP(void* self,std::uintptr_t unused,const void* root,void* animation,float time); // 0x1401467b0
}
namespace leaf {
void Update_Speech_Queue_TP(void* self); // 0x140321dc0
}
namespace leaf {
std::uint32_t Load_Object_Persistence_TP(void* self,void* input); // 0x1402b1d10
}
