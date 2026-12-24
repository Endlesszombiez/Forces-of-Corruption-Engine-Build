#pragma once
#include <cstdint>
namespace leaf {
void* Get_Owner_Script_Proxy_XB(void* self,void* key); // 0x140258950
void* Get_Script_Proxy_Enabled_XB(void* script,void* key); // 0x140247040
void Refresh_Game_Constants_XB(void* self); // 0x1402c7870
void Drop_GUI_Unit_XB(void* destination,void* source,void* control); // 0x1403465f0
void Drop_GUI_Unit_By_Type_XB(void* destination,void* source,void* control); // 0x140346690
void Refresh_Object_Threats_XB(void* self,void* object); // 0x140659760
void* Delete_Space_Perception_System_XB(void* self,std::uint32_t flags); // 0x1406b9a80
float* Clamp_Forecast_Target_XB(void* self,float* output,void* source); // 0x1405833e0
void Draw_Enabled_Render_Objects_XB(void* self,void* view,std::int32_t buffer,std::uint32_t pass_r9); // 0x1401725c0
}
namespace leaf {
void Attach_Deployed_Behaviors_XB(void* self); // 0x14039fec0
std::uint32_t Reload_Mouse_Database_XB(void* self); // 0x14048b4c0
std::uint32_t Load_AI_Template_Directory_XB(void* self,std::uint8_t reload); // 0x1404e94e0
}
namespace leaf {
void Register_Script_Builtins_XB(void* self); // 0x1402567b0
float Find_Clear_Arc_Angle_XB(void* self,void* object,void* target,const float* destination,float distance,float angularStep,std::uint64_t ignored,void* exclusions); // 0x1405d11e0
float Find_Clear_Arc_Midpoint_XB(void* self,void* object,void* target,const float* destination,float distance,float span,float required,std::uint64_t ignored,void* exclusions); // 0x1405d07e0
}
namespace leaf {
bool Update_Route_Preview_XB(void* self,const float* point); // 0x14003da30
}
namespace leaf {
void Update_Hero_Target_Movement_XB(void* self); // 0x1405cc220
}
namespace leaf {
bool Load_Targeting_Priority_Database_XB(void* self,const void* filename,std::uint8_t reload); // 0x140483f10
}
namespace leaf {
std::uintptr_t Destroy_Command_Bar_Owner_XB(void* self); // 0x1402dac80
}
