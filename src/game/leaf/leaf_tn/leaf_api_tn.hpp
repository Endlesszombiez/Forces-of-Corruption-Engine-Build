#pragma once
#include <cstdint>
namespace leaf {
void Dispatch_Fleet_Widget_TN(void* self,void* widget); // 0x140347a20
void* Clone_GUI_Frame_TN(void* self); // 0x1401f8f80
void* Clone_GUI_Radiobutton_TN(void* self); // 0x1401f17b0
bool Evaluate_Available_Player_Resource_TN(void* self,void* source,double* output); // 0x140667b40
void* Return_Both_Flags_TN(void* self); // 0x1406968d0
void Setup_Text_Rectangle_TN(void* self,void* context); // 0x1403543c0
}
namespace leaf {
void Assign_Registered_Records_TN(void* self,const void* first,const void* last); // 0x1403661f0
void* Get_Tactical_Manager_Name_TN(void* self,void* output); // 0x1405f53c0
void Render_Offset_View_Meshes_TN(void* self,void* arguments,std::uintptr_t context); // 0x140192d40
std::uint32_t Update_Attachment_Draw_TN(void* self,void* object,std::int32_t frame); // 0x1406247e0
}

namespace leaf {
void Refresh_Faction_Controls_TN(); // 0x140095ca0
void Set_Player_Status_Image_TN(std::int32_t dialog,std::uint32_t slot,std::uint32_t status); // 0x1401042e0
void Calculate_Cubic_Spline_TN(void* self,float** values,void* output); // 0x140230950
}

namespace leaf {
void Select_Environment_Kind_TN(void* self,std::uint32_t kind); // 0x1402770e0
void Process_Pending_Dependencies_TN(void* self); // 0x140174640
}

namespace leaf {
void Update_Countdown_Text_TN(); // 0x14008c310
void* Get_Base_Filename_TN(const void* input); // 0x14021bea0
std::uint32_t Load_Story_Fields_TN(void* self,void* reader); // 0x14045ac40
}

namespace leaf {
bool Get_Diagnostic_Text_TN(void* self,void* output); // 0x1405f6230
void Set_Planet_Visibility_TN(void* self); // 0x140461a60
}

namespace leaf {
void Find_Lua_Script_File_TN(const void* input,void* output); // 0x140244d80
}

namespace leaf {
std::uint32_t Load_History_Map_TN(void* self,void* reader); // 0x1404b8540
bool Record_Perception_History_TN(void* self,void* object,std::uint32_t playerId); // 0x1406faa60
}

namespace leaf {
void Send_Dummy_Connect_Packets_TN(); // 0x14002d9d0
}

namespace leaf {
bool Rebind_Packet_Handler_TN(void* self,std::uint16_t port); // 0x1402059f0
}

namespace leaf {
void Restore_Signal_Listeners_TN(void* self); // 0x1402215b0
void* Find_Common_Mods_TN(void* self); // 0x14006e8d0
}

namespace leaf {
void Collect_Type_Counts_TN(void* object,void* output); // 0x14010b7c0
}

namespace leaf {
void Issue_Selected_Object_Order_TN(void* unused,std::uint8_t prepend); // 0x1402fb150
}
