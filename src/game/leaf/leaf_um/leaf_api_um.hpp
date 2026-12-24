#pragma once
#include <cstdint>
namespace leaf {
void Register_Original_Target_Owner_Callback_UM(); // 0x14001b200
void Register_Fleet_Destroyed_Callback_UM(); // 0x14001cbe0
bool Find_Nearest_Allied_Distance_UM(void* self, void* script, double* distance); // 0x14072d5a0
std::uint32_t Evaluate_Composite_Flag_UM(void* self, void* context, double* output); // 0x1406e08e0
void Add_Pending_Object_UM(void* self, void* object, std::uint8_t force); // 0x1404f6b60
}
namespace leaf {
std::uint32_t Load_Object_Chunks_UM(void* self, void* input); // 0x14041d020
bool Play_Selected_Sfx_Event_UM(); // 0x14005bcd0
void Open_Steam_Store_UM(); // 0x140071e10
void Replace_Story_List_Parameters_UM(void* self, const void* match, const void* replacement); // 0x14045e030
void Describe_Lua_Table_UM(void* unused, void* state, void* output); // 0x140251ed0
}
namespace leaf {
void Parse_Surface_Fx_Entry_UM(void* self, const void* key, void* value, void* entry); // 0x1405ec2e0
}
namespace leaf {
void Dispatch_Scheduled_Events_UM(void* self, std::uint32_t time); // 0x14037da80
bool Append_Reference_Pair_UM(void* self, void* first, std::int32_t index, void* second); // 0x14025ab50
bool Parse_Named_Tokens_UM(void* self, void* input); // 0x140610100
}
namespace leaf {
bool Hit_Test_Window_UM(void* self, const float* point, std::int32_t* id, void* window_name, void* control_name); // 0x1401e1f80
std::uint32_t Load_Planet_Reachability_UM(void* self, void* input); // 0x140665780
}
namespace leaf {
void Draw_Queued_Batches_UM(void* unused, void** view); // 0x140191720
}
namespace leaf {
void Resize_Nested_Strings_UM(void* self, std::uint32_t count, std::uint8_t set_count, std::uint8_t preserve); // 0x14032b0f0
}
namespace leaf {
void Merge_Compatible_Formations_UM(void* self); // 0x1405d1dd0
void* Create_Faction_Converter_UM(); // 0x1403301a0
}
namespace leaf {
std::uint32_t Read_GUI_Token_File_UM(void* self, const char* filename, void* output, const void* names); // 0x1401dfc50
void Reset_Environment_Array_UM(void* self); // 0x140272e20
std::uint32_t Load_Script_State_UM(void* self, void* context, void* input); // 0x14073cbe0
}
namespace leaf {
void Draw_Cell_Diagnostics_UM(void* self, const float* position, std::int32_t y); // 0x1403b4880
bool Select_Root_Component_UM(void* self); // 0x1403e40b0
}
namespace leaf {
void Set_Planet_Summary_Visible_UM(std::int32_t planet, std::uint8_t visible); // 0x1400d9820
void Collect_Lua_Value_Names_UM(void* unused, void** first, void** last, void* output); // 0x14073e610
}

namespace leaf {
void Set_Story_Count_Parameters_UM(void* self, std::int32_t index, void* input); // 0x140464e70
void Find_Intersecting_Spatial_Ids_UM(void* self, const void* shape, void* output); // 0x1406b4cb0
}

namespace leaf {
void Post_Entered_System_UM(void* self, void* planet, void* fleet); // 0x140327560
}

namespace leaf {
void Update_Music_Playback_UM(void* self, std::uint32_t time); // 0x1402d2ab0
}

namespace leaf {
float* Find_Reachable_Target_Point_UM(void* self, float* output, void* target, std::uint8_t* found); // 0x140383f70
}

namespace leaf {
std::uint32_t Load_Goal_State_UM(void* self, void* input); // 0x1406c1450
}
