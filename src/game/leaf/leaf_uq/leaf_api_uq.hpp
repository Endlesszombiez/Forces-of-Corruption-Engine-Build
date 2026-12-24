#pragma once
#include <cstdint>
namespace leaf {
void Reset_Game_Constants_Forward_UQ(void* self); // 0x1402cb520
std::uintptr_t Shutdown_And_Delete_Packet_UQ(void* unused,void* object); // 0x140208a90
void Update_Listener_List_UQ(void* self,std::int32_t tick); // 0x14056ce20
void Resolve_Name_Index_UQ(void* self); // 0x140724b10
void Post_GUI_Item_Clicked_UQ(void* self,const char* name); // 0x14032e9b0
void Refresh_Currency_UQ(void* self); // 0x14003c990
void Set_Named_Action_UQ(void* self,const char* name,std::uint32_t kind,const void* text); // 0x14044aa30
void Stop_Child_Movement_UQ(void* self); // 0x140635fc0
void Clear_Node_Tree_And_Entries_UQ(void* self); // 0x1406b1a10
}
namespace leaf {
std::uint32_t Replace_Format_Marker_UQ(void* self,const void* replacement,std::uint32_t index); // 0x140201290
void* Find_Localized_Name_UQ(void* self,const void* name,std::uint8_t add_missing); // 0x1401fa680
bool Erase_Named_Object_UQ(void* self,const void* name); // 0x1405e8060
void Queue_Sole_Reference_UQ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14024a4b0
void Post_Reinforcing_Unit_UQ(void* self,void* player,void* object); // 0x14032a910
void Post_Object_Key_And_Text_UQ(void* self,void* object); // 0x14032f3e0
void Add_Matching_Type_Weight_UQ(void* self,void* player,void* type,float weight,void* owner); // 0x14069cea0
}
namespace leaf {
std::uintptr_t Update_Postprocess_And_Clear_UQ(float delta); // 0x14025fb30
void Begin_Timed_Effect_UQ(void* object,float duration); // 0x140592d00
std::uint32_t Initialize_Type_Evaluators_UQ(); // 0x1404db3c0
void Post_Constructed_Type_UQ(void* self,void* object,void* type); // 0x140326cd0
void Add_Health_Tooltip_Row_UQ(void* unused,void* tooltip,void* object); // 0x14039d6c0
void Add_Mode_Timed_Modifier_UQ(void* self); // 0x1403a8550
void Attach_Object_Render_Model_UQ(void* self); // 0x14038c730
void Ensure_Movement_Coordinator_UQ(void* self); // 0x14039bcb0
}
namespace leaf {
bool Load_Personality_Field_UQ(void* self,void* field,const void* value,void* cursor); // 0x14060f840
void Append_Unique_Matching_Files_UQ(void* unused,const char* pattern,void* output); // 0x14047c8b0
void Dispatch_And_Clear_Signal_Group_UQ(void* unused,void* object,std::int32_t index); // 0x140403490
bool Grid_Cell_Is_Allowed_UQ(void* self,void* object,const float* position,std::uint32_t mask); // 0x14050e280
void Describe_Lua_Path_UQ(void* self,const void* name,void* path,void* output); // 0x140252470
void Set_Scenario_Transition_UQ(void* self,std::int32_t id,std::uint32_t type,std::uint32_t mode,float delay,float duration,std::uint8_t first,std::uint8_t second); // 0x140037ae0
}
namespace leaf {
void* Construct_IME_Editbox_UQ(void* self); // 0x1401f3100
void Cancel_Build_Task_UQ(void* self); // 0x14064ad00
void Remove_Path_Object_UQ(void* self,void* object); // 0x140421910
void Remove_LAN_Player_UQ(void* self,void* player); // 0x140339190
bool Get_Free_Store_Next_Hop_UQ(void* self); // 0x14071f710
}
namespace leaf { void* Construct_Game_Constants_UQ(void* self); // 0x1402c4370
}
namespace leaf { void Destroy_Player_UQ(void* self); // 0x14027ed40
}
