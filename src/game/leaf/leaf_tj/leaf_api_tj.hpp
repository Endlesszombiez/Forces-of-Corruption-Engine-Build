#pragma once
#include <cstdint>
namespace leaf {
void* Clone_Trackbar_Gadget_TJ(void* object); // 0x1401d5f20
void* Reset_Trackbar_Textures_TJ(void* object); // 0x1401d7880
void Append_Name_TJ(void* object,const char* text); // 0x140141cb0
std::uint32_t Contains_Any_Token_TJ(void* text,void* patterns); // 0x1400792d0
void* Query_No_Active_Object_TJ(); // 0x140540550
std::uint32_t Load_Tactical_Targets_TJ(void* object,void* stream); // 0x1406ba730
}
namespace leaf {
void Resolve_Position_Queues_TJ(void* object); // 0x14073efd0
void* Format_Goal_Category_TJ(void* object,void* output); // 0x140613000
}
namespace leaf {
std::uintptr_t Check_Plan_Relationship_TJ(void* object,void* other); // 0x1406955a0
}
namespace leaf {
void Collect_Movement_Trace_TJ(void* object,void* target); // 0x14053ae20
}
namespace leaf {
void Resize_Key_Name_Array_TJ(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x14002cc80
void Resize_Name_Reference_Array_TJ(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x140479af0
void Resize_Registry_Pair_Array_TJ(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x14033ed90
}
namespace leaf {
std::uintptr_t Draw_Mesh_Level_TJ(void* object,std::uint8_t snapshot); // 0x140187b30
void Cluster_Nearby_Units_TJ(void* unused,void* input,float threshold,void* output); // 0x14029d5f0
}
namespace leaf {
std::uint32_t Load_Build_Task_List_TJ(void* stream,void** output); // 0x1406475b0
std::uint32_t Register_Goal_Type_TJ(void* object,void* type); // 0x1406c1fb0
}
namespace leaf {
void Populate_Slot_State_TJ(void* object,void* source,std::uint32_t id); // 0x14052c570
}
namespace leaf {
bool Record_And_Apply_Effect_TJ(void* object,void* source,void* target); // 0x140703140
std::uint32_t Load_Pointer_Map_TJ(void* object,void* stream); // 0x14041d830
}
namespace leaf {
void Layout_Framed_Panel_TJ(void* object); // 0x1401e4360
void Rebuild_Minimap_Markers_TJ(void* object,std::int32_t key,const char* name,const void* first,const void* second); // 0x140103a40
void Attach_Bone_Effects_TJ(void* object,void* source,void* state); // 0x14071b970
void Notify_Affected_Groups_TJ(void* object,void* input,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1404267e0
void* Destroy_Packet_Handler_TJ(void* object); // 0x1402054c0
void Write_Debug_Log_TJ(const char* message); // 0x140214de0
std::uint32_t Locate_Base_Game_TJ(const char* supplied_path); // 0x14021dce0
}
