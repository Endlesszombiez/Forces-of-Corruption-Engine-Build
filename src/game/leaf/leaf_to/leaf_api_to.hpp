#pragma once
#include <cstdint>
namespace leaf {
void* Return_Held_Lua_Value_TO(void* self); // 0x1405124c0
void* Clear_Texture_Rectangles_TO(void* self); // 0x1401f9060
void Set_Story_Victory_Faction_TO(void* self, std::int32_t index, const void* values); // 0x140466e60
void Begin_Object_Selection_TO(void* object); // 0x1400374b0
void* Test_Task_Force_Count_TO(void* self); // 0x14069aa80
}
namespace leaf {
void* Delete_GameObject_Reference_List_TO(void* self, std::uint32_t flags); // 0x14029b4c0
void Add_Named_Action_TO(void* self, std::int32_t kind, const void* first, const void* second); // 0x1404468e0
void* Construct_Dynamic_Terrain_Track_TO(void* self); // 0x140158580
}
namespace leaf {
bool Remove_Named_Archive_TO(void* self, const void* name); // 0x140216de0
bool Remove_All_Archives_TO(void* self); // 0x1402175b0
void Collect_Planets_With_Travel_Pairs_TO(void* self, void* input, void* output); // 0x140662710
bool Select_Nearest_Moving_Target_TO(void* self, void* source, void* result); // 0x1405d1710
bool Set_Path_And_Endpoint_Position_TO(void* self, void* ids, void* object); // 0x14056a010
}
namespace leaf {
void Find_Available_Master_Text_Language_TO(); // 0x140067590
void Make_Tactical_Primary_Text_Key_TO(void* self, void* result, std::uintptr_t first, std::uintptr_t second); // 0x140327e00
}
namespace leaf {
void Dispatch_Signal_To_Listeners_TO(void* self, std::uint32_t signal, std::uintptr_t data); // 0x140240940
}
namespace leaf {
void Retarget_And_Rebind_Signals_TO(void* self, void* target, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14066d6c0
}
namespace leaf {
bool Unpack_Command_Event_TO(void* self, void* input); // 0x1404b4470
void Populate_Wrapped_Dialog_Text_TO(const char* name, const void* text, void* context); // 0x1400ea430
}
namespace leaf {
void Compress_Texture_Name_List_TO(const char* options, const char* directory); // 0x1401bd8e0
void* Merge_Key_Record_Maps_TO(void* self, void* input); // 0x140536330
}
namespace leaf {
void Create_Lightning_Prototype_TO(void* self); // 0x140481a00
}
namespace leaf {
void Set_Texture_Selection_TO(void* self, const void* name, const float* color, std::uint32_t mode, std::uint8_t enabled); // 0x1401eb000
float Draw_Object_Timer_Text_TO(std::uintptr_t unused, float pass_xmm1, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14003cad0
void Add_Production_Statistics_TO(void* self, void* input, std::uint8_t selected); // 0x14058a720
bool Compute_Ground_Height_And_Slopes_TO(const float* position, float* height, float* slope_a, float* slope_b, float angle, const void* type); // 0x14042bb40
void* Assign_Settings_TO(void* self, const void* input); // 0x140472560
bool Add_Weighted_Lua_Value_TO(void* self, std::uint32_t key, double payload); // 0x1405f3aa0
void Write_Demo_Recording_TO(void* self, std::uint32_t seed, const void* filename); // 0x1402c20d0
}
