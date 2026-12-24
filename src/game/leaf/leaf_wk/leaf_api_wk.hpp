#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Evaluate_Default_Normalized_Sum_WK(void* self,void* input,double* output); // 0x1406d9560
bool Evaluate_Default_Contained_Objects_WK(void* self,void* input,double* output); // 0x1406e3680
std::uint8_t Evaluate_Disabled_State_Ratio_WK(void* self,void* input,double* output); // 0x140735020
std::uintptr_t Wrap_Text_Component_WK(void* self,const void* text,float maximum,std::int32_t width,void* output); // 0x140355100
float* Get_Object_Screen_Rect_WK(void* self,float* output); // 0x140724ce0
void Play_Exclusive_Speech_WK(const char* name); // 0x140105d30
void Story_Play_Speech_WK(void* self,const char* name); // 0x1404623e0
std::uint32_t Lua_Compare_Values_WK(void* state); // 0x14024c200
}
namespace leaf {
void Collect_Intersecting_Bounds_WK(void* self,const float* ray,void* output); // 0x1402102d0
std::uint32_t Apply_Effect_By_Owner_WK(void* self,void* object,void* player); // 0x14070b100
void* Delete_Collision_WK(void* self,std::uint32_t flags); // 0x1405c6110
void* Delete_Task_Force_WK(void* self,std::uint32_t flags); // 0x1405f9710
void* Construct_Budget_Wrapper_WK(void* self,void* budget); // 0x1406bc8b0
void Reload_Active_Effects_WK(); // 0x14018a730
}
namespace leaf {
bool Load_Audio_Database_WK(void* self,const void* filename); // 0x1404457e0
bool Load_Tactical_Cameras_WK(const char* filename); // 0x14047ffe0
std::uint32_t Load_Proposal_Properties_WK(void* self,const void* filename,const void* name,std::uint8_t merge); // 0x1405e5f70
float Get_Parameter_Adjusted_Scale_WK(void* self); // 0x140566ca0
void Update_Minimap_Bounds_WK(void* self); // 0x14035f140
}
namespace leaf {
void* Check_AI_Story_Flag_WK(void* self,void* script,void* arguments); // 0x1406a2f90
void* Project_By_Unit_Range_WK(void* self,void* script,void* arguments); // 0x14069f6f0
}
namespace leaf {
void Remove_Queued_Production_WK(void* self,void* object); // 0x140614880
void Print_Parameter_Bindings_WK(void* self,void* input); // 0x1406d8710
}
namespace leaf {
bool Can_Queue_Production_WK(void* self,void* type,void* object); // 0x140280190
}
namespace leaf {
void Render_Minimap_WK(void* self); // 0x14026a7d0
}
namespace leaf {
void Close_Speech_State_WK(); // 0x1400e5ea0
}
namespace leaf {
void Update_Object_Text_WK(void* self); // 0x1403a4510
}
namespace leaf {
void* Construct_Command_Settings_WK(void* self,void* cursor); // 0x140348a50
}
namespace leaf {
bool Load_Renderable_Mesh_WK(void* self,void* input); // 0x14014c970
}
namespace leaf {
std::uintptr_t Refresh_Object_Button_WK(void* self,void* object,void* pair); // 0x140311ab0
}
