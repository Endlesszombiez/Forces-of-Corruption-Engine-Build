#pragma once
#include <cstdint>
namespace leaf {
void Enable_Model_Cull_Trees_UR(void* self, std::uint8_t enabled); // 0x140273090
void Disable_Nat_Utility_UR(); // 0x1400ce930
void Collect_Active_Collision_Peers_UR(void* object, void* output); // 0x1405c6650
void Post_Generic_Story_Trigger_UR(void* self, const char* text); // 0x14032edd0
bool Read_Production_Income_UR(void* self, std::uintptr_t unused, double* result); // 0x14065d6e0
void* Get_Steam_Account_Display_Name_UR(const void* fallback); // 0x140072170
}
namespace leaf {
std::uint32_t Apply_Mode_Effect_UR(void* self, void* object, void* target); // 0x1406f17d0
void Add_Unclassified_Pending_Object_UR(void* self, void* object, std::uint8_t force); // 0x1405cf420
void Remove_Active_Events_UR(void* self); // 0x14037cc50
void Open_Steam_Community_UR(); // 0x140071c00
}
namespace leaf {
void Set_Player_Sky_Selection_UR(void* self, void* source, std::uint32_t value, std::uint32_t index, std::uint32_t kind, float amount, std::uint8_t option); // 0x140036060
void Set_Global_Sky_Selection_UR(void* source, std::uint32_t value, std::uint32_t index, std::uint32_t kind, float amount, std::uint8_t option); // 0x140037a00
void Clear_Waypoint_Pairs_UR(void* self); // 0x1405380a0
void Add_Land_Pending_Object_UR(void* self, void* object, std::uint8_t force); // 0x140438b40
std::uint32_t Get_Row_At_Point_UR(void* self, void* output, const float* point); // 0x1401ce8f0
void Erase_Idle_Formations_UR(void* self); // 0x1404f8670
bool Collect_Changed_Files_UR(void* self, void* output); // 0x140474ad0
bool Hit_Test_Window_List_UR(void* self, std::int32_t* id, void* window_name, void* control_name, std::uint8_t first_only); // 0x1401c3360
void Shutdown_Connection_Service_UR(); // 0x140208850
}
namespace leaf {
void Decode_Hex_Records_UR(void* unused, const void* text, void* output); // 0x140054da0
void* Encode_Enabled_Hex_Records_UR(void* self); // 0x140054ed0
void Clear_Owning_References_UR(void* self); // 0x140599070
void* Create_Proposal_Function_Set_UR(void* input, const void* name); // 0x1406b75a0
void* Assign_Name_And_Values_Record_UR(void* self, const void* source); // 0x14025d540
bool Find_Or_Add_Narrow_Localization_UR(void* self, const char* text, void* output); // 0x1401f9fe0
std::uint32_t Find_Or_Add_Wide_Localization_UR(void* self, const void* text, void* output); // 0x1401fa2f0
}
namespace leaf {
void Print_Lua_Callstack_UR(void* state, std::uint8_t warning); // 0x140252be0
bool Play_Named_Music_Event_UR(void* self, const void* name, std::int32_t kind, std::uint8_t preserve, std::uint8_t force); // 0x1402d2070
void Set_Named_Object_Modifier_UR(void* self, void* object); // 0x140717970
void Select_Broadcast_Player_Slot_UR(void* self, std::int32_t slot); // 0x140336a50
void Transfer_Attached_Objects_UR(void* unused, void* source, void* destination); // 0x14070eec0
}
namespace leaf {
float* Compute_Current_Path_Heading_UR(void* self, float* output, std::uint8_t advance); // 0x14061d570
void Create_Object_Shadow_Blob_UR(void* self, std::uint32_t color, float radius); // 0x14038cd10
}
namespace leaf {
std::uintptr_t Add_Tooltip_Line_UR(void* self, const void* text, std::uint8_t alternate); // 0x1403b0e60
std::uint32_t Load_Object_Grid_Chunks_UR(void* self, void* input); // 0x1404fa170
}
namespace leaf {
float Compute_Target_Score_UR(void* unused, std::int32_t index, void* input); // 0x140726f40
}
namespace leaf {
void Destroy_Game_Constants_UR(void* self); // 0x1402c5b30
}
