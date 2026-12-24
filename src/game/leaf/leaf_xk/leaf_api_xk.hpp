#pragma once
#include <cstdint>
namespace leaf {
void Set_Spatial_Cell_Size_XK(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9,float size); // 0x14020e530
void Reset_Spatial_Cell_Size_XK(void* self); // 0x14020e5e0
void Set_Shadow_Position_XK(void* self,const float* position); // 0x14014fad0
void Attach_Shadow_Source_XK(void* self,void* source); // 0x14014f060
void Show_UPnP_Details_XK(); // 0x140124830
bool Orient_Formation_XK(void* self,std::uint8_t move,const float* direction); // 0x1405ac120
}
namespace leaf {
std::uint64_t Copy_Snapshot_XK(void* self); // 0x14045e4b0
void Resolve_Saved_Links_XK(void* self,void* source); // 0x1404cafd0
void Prepare_Transition_XK(void* self); // 0x14044cc20
void Render_Transition_XK(void* self,void* context); // 0x14044bb10
}
namespace leaf {
void* Create_Named_Ability_XK(const void* name,void* context); // 0x14068b300
}
namespace leaf {
void Update_Object_Transform_XK(void* self,std::uint8_t force); // 0x1403ac530
}
namespace leaf {
void Show_Campaign_Chart_XK(); // 0x140096420
void Handle_Auto_Resolve_Dialog_XK(void* event); // 0x1400a8b80
}
namespace leaf {
void Collect_Forecast_Path_XK(void* self,void* output,std::uint8_t* terminal); // 0x14041b940
void Rebuild_Formation_Path_XK(void* self); // 0x14041eab0
}
namespace leaf {
bool Can_Combine_Fleet_Components_XK(void* self,void* component); // 0x14030a900
}
namespace leaf {
void Switch_Player_Side_XK(void* self); // 0x140297e80
}
namespace leaf {
std::uint32_t Load_Action_Map_XK(void* self,void* input,std::uint8_t merge); // 0x1404d8750
}
namespace leaf {
std::uint32_t Load_GUI_Definition_XK(void* self,const char* source,const char* defines,const char* textures,std::uintptr_t pass_stack5,std::uint64_t context); // 0x1401c7bb0
}
namespace leaf {
void Service_Broadcaster_XK(void* self,std::uint32_t time); // 0x140339bc0
}
namespace leaf {
void Update_Group_Target_Movement_XK(void* self); // 0x140424890
}
