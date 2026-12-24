#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Evaluate_Default_Copied_Context_WN(void* self,void* request,double* output); // 0x1406dbd20
bool Count_Default_Eligible_Evaluations_WN(void* self,void* request,double* output); // 0x14066aa50
std::uint32_t Evaluate_Default_Request_Ratio_WN(void* self,void* request,double* output); // 0x14072d5e0
void* Delete_Budget_Category_WN(void* self,std::uint32_t flags); // 0x140610c50
void* Delete_AI_Budget_WN(void* self,std::uint32_t flags); // 0x140610b90
void Collect_Tactical_Build_Objects_WN(void* self,void* request); // 0x140727fb0
void* Construct_Find_Planet_WN(void* self); // 0x140697010
void Set_Label_Content_WN(void* self,void* text,std::uint32_t kind,void* first,void* second,std::uint32_t options,std::uint8_t save); // 0x1401e7a60
void* Construct_Lua_Create_Thread_WN(void* self); // 0x1402545a0
void* Construct_Lua_Script_Wrapper_WN(void* self); // 0x140257d00
void* Create_Get_Event_WN(std::uint32_t kind); // 0x14025a050
std::uint32_t Disable_Capture_WN(void* self,void* script,void* arguments); // 0x1405755c0
void Destroy_Collision_WN(void* self); // 0x1405c6000
std::uint32_t Load_Personality_WN(void* self,void* cursor); // 0x140610580
std::uint8_t Evaluate_Grid_Area_WN(void* self,void* request,double* output,std::uint8_t clear); // 0x14072ea70
std::uint32_t Lua_Lookup_Member_WN(void* state); // 0x14024a8a0
std::uint32_t Set_GUI_Button_Icon_WN(void* self,void* script,void* parameters); // 0x1406a6d80
}
namespace leaf {
void Close_Speech_Tool_WN(); // 0x1400f6df0
}
namespace leaf {
std::uint32_t Fit_Ring_Groups_WN(void* objects,void* target,float radius,const float* direction,float fraction,std::uint8_t apply,void* excluded); // 0x14043d380
}
namespace leaf {
void Sort_Float_Pairs_WN(void* begin,void* end,std::int64_t depth,std::uint8_t comparator); // 0x1405aa880
bool Load_Weather_Modifiers_WN(void* self,void* filename); // 0x14046a350
}
namespace leaf {
void Load_Galactic_Hints_WN(void* filename,void* planet); // 0x1404e31d0
}
namespace leaf {
std::uint32_t Load_Goal_Database_WN(void* self,void* filename,std::uint8_t update); // 0x1405e6890
}
namespace leaf {
void Remove_Waypoint_Path_WN(void* self,void* listener); // 0x1405390a0
}
namespace leaf {
bool Load_Lens_Flares_WN(const char* filename); // 0x140482d30
}
namespace leaf {
void Update_Lobby_Player_Result_WN(void* self,void* player); // 0x1403334f0
}
namespace leaf {
bool Open_Internet_Lobby_WN(void* self); // 0x140025b60
}
namespace leaf {
void* Find_All_Objects_Of_Type_WN(void* self,void* script,void* arguments); // 0x140540b20
}
namespace leaf {
std::uint32_t Select_Ability_Targets_WN(void* self,void* object,void* explicitTarget); // 0x14071b1d0
}
namespace leaf {
void* Construct_Hardpoint_WN(void* self,void* cursor); // 0x14053e3b0
}
namespace leaf {
void* Evaluate_Type_List_WN(void* self,void* script,void* wrapper,void* request,void* arguments); // 0x14069afd0
}
namespace leaf {
std::uint32_t Find_Largest_Graph_Region_WN(void* self,const void* query,void* output,void* outputBits); // 0x1405a7880
}
