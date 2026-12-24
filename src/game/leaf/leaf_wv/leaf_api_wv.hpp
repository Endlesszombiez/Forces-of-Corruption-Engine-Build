#pragma once
#include <cstdint>
namespace leaf {
void Update_Global_Selected_Object_WV(void* input); // 0x140346950
std::uint32_t Evaluate_Global_Key_WV(void* self,void* request,double* output); // 0x1406dbd40
std::uint8_t Evaluate_Enabled_Ratio_WV(void* self,void* input,double* output); // 0x1407357c0
void* Destroy_Diagnostics_WV(void* self,std::uint32_t flags); // 0x1405f65a0
std::uint32_t Remove_Player_Effect_WV(void* self,void* input,void* target); // 0x14070fb20
bool Evaluate_Source_Area_WV(void* self,void* request,double* output,std::uint8_t relation); // 0x1406d5690
void Update_Shadow_Graphics_WV(void* self); // 0x14028a4d0
void* Construct_Find_Target_WV(void* self); // 0x140697370
void* Destroy_Learning_System_WV(void* self,std::uint32_t flags); // 0x1405864c0
void Load_Player_Hints_WV(void* input); // 0x1404e3670
float Integrate_Spline_Speed_WV(void* self,float start,float end,std::int32_t limit); // 0x140230e60
std::int32_t Split_Spatial_Tree_WV(void* self,void* bounds,std::int32_t depth); // 0x14020fc50
}
namespace leaf {
void Sort_Object_Set_WV(void* unused,void* input); // 0x1402b5130
bool Update_Moving_Collision_WV(void* self); // 0x140682510
void Set_Label_Value_WV(void* self,std::uint32_t value,void* text,const void* first,const void* second); // 0x1401e9150
bool Count_Area_Matches_WV(void* self,void* request,double* output,std::uint8_t flag); // 0x14072ebc0
}
namespace leaf {
std::uint32_t Initialize_Perception_Functions_WV(); // 0x1404dd050
void Update_Player_Objects_WV(void* self); // 0x1403acbf0
void Print_Moving_Collision_WV(void* self); // 0x140683940
}
namespace leaf {
void* Create_Goal_Application_Conversion_WV(); // 0x1405e4f20
}
namespace leaf {
bool Crosses_Object_Radius_WV(void* self,void* source,void* target,const float* start,const float* end,void* player,std::uint8_t relation,float margin); // 0x1403b5ad0
}
namespace leaf {
bool Load_Lightning_Types_WV(void* self,const void* filename,std::uint8_t reload); // 0x140482490
bool Load_Difficulty_Adjustments_WV(void* self,const void* filename,std::uint8_t reload); // 0x140484e30
}
namespace leaf {
void* Create_Weather_Conversion_WV(const void* prefix,const void* name); // 0x14046c8f0
}
namespace leaf {
std::uint64_t Activate_Galactic_Ability_WV(void* self,void* script,void* arguments); // 0x140570670
}
namespace leaf {
bool Load_Hardpoint_Database_WV(void* self,const void* filename,std::uint8_t reload); // 0x1404738b0
}
namespace leaf {
void Initialize_Replay_Dialog_WV(); // 0x1400c0e60
}
namespace leaf {
std::uint32_t Collect_Perception_Reachable_WV(void* self,void* initial,std::uint32_t index,std::uint8_t require_behavior,void* output,void* bits,std::uint8_t append); // 0x1403f0ce0
}
namespace leaf {
void Update_Formation_Movement_WV(void* self); // 0x1405cd8e0
}
namespace leaf {
void Update_Movement_Target_WV(void* self,void* target); // 0x1405ce4f0
}
namespace leaf {
std::uintptr_t Update_Object_Overlay_WV(void* self,float* viewport,void* object,void* widgets,bool* front); // 0x1402e7fd0
}
