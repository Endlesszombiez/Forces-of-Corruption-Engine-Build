#pragma once
#include <cstdint>
namespace leaf {
void Register_Ground_Conflict_Callback_UG(); // 0x14001a190
void Register_Unit_Diversion_Callback_UG(); // 0x14001b2e0
void Register_Unit_Damaged_Callback_UG(); // 0x14001ce60
void Reset_Object_Selection_Mask_UG(void* unused, void* object); // 0x140714620
void Construct_Partitioned_Cull_Trees_UG(void* self); // 0x1401b3d60
void Replace_Story_Name_List_UG(void* self, const void* match, const void* replacement); // 0x14045e230
void Set_Uppercase_Story_Names_UG(void* self, std::int32_t index, const void* source); // 0x140466ce0
}
namespace leaf {
void Set_Object_Name_Event_UG(void* self, std::int32_t index, const void* source); // 0x1404641e0
void Set_Paired_Object_Names_UG(void* self, std::int32_t index, const void* source); // 0x1404643f0
void Set_Planet_Name_Event_UG(void* self, std::int32_t index, const void* source); // 0x140464bf0
void Set_Tactical_Map_Reward_UG(void* self); // 0x140461d90
}
namespace leaf {
void* Assign_Settings_Record_UG(void* self, const void* source); // 0x1402db9a0
bool Check_Script_Type_Name_UG(void* self, void* script, double* result); // 0x14064fd60
}
namespace leaf {
void Populate_Terrain_Model_Buckets_UG(void* self, const void* view, void* output); // 0x1401919b0
void* Construct_Terrain_Decoration_Task_UG(void* self, std::int32_t mode, void* view, void* terrain, void* argument); // 0x140194080
bool Apply_Camera_Mouse_Delta_UG(void* self, float horizontal, float vertical, std::uint8_t zoom); // 0x1402cef10
}
namespace leaf {
void Cache_Positioned_Text_UG(void* self, const void* text, std::int32_t x, std::int32_t y, float* color); // 0x1400514d0
bool Delete_Save_File_UG(void* unused, const void* wide_name); // 0x1400548d0
void* Construct_Teletype_Text_UG(void* self, const void* text, float x, float y, float* color, void* source, std::uint8_t image, std::uint8_t flag, float rate, std::uint8_t white, float delay); // 0x140278010
}
namespace leaf {
bool Build_GUI_Token_UG(void* unused, void* result, const void* source, std::uint32_t limit, const std::uint32_t* position); // 0x1401df3e0
void Parse_Text_Gadget_UG(void* parser, void* parent, void* iterator); // 0x1401decf0
}
namespace leaf {
std::uint32_t Load_Nested_State_UG(void* self, void* source); // 0x1406570e0
}
namespace leaf {
bool Clear_Player_Effect_Filters_UG(void* self, void* object); // 0x1406f13b0
void Broadcast_Local_Profile_UG(void* self); // 0x1403398a0
void Create_Child_Listbox_UG(void* self, void* parent); // 0x1401e8f60
}
namespace leaf {
void Update_Player_Visibility_UG(void* self, void* player_object); // 0x1403fd080
}
namespace leaf {
bool Find_Grid_Path_UG(void* self, void* output); // 0x1405a2200
}

namespace leaf {
bool Place_Units_Around_Candidates_UG(void* self, const float* position, std::uintptr_t pass_r8, void* units, void* points); // 0x1406eaf60
}

namespace leaf {
void Update_Audio_Event_Previews_UG(); // 0x14005bf90
}
