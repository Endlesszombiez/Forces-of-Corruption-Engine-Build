#pragma once
#include <cstdint>
namespace leaf {
void* Create_Lua_External_WM(std::uint32_t type); // 0x140259340
void* Construct_Get_Event_WM(void* self); // 0x140259e90
void Update_Selected_Object_WM(void* self,void* input,std::uint8_t begin); // 0x1402f6ad0
void Set_Label_Named_Colors_WM(void* self,const void* key); // 0x1401e9610
void Detach_Goal_Registrations_WM(void* self); // 0x140693190
std::uint32_t Initialize_Effect_Resources_WM(); // 0x14017a3e0
bool Evaluate_Global_Selector_WM(void* self,void* input,double* output); // 0x140669f00
bool Evaluate_Active_Ability_Ratio_WM(void* self,void* input,double* output); // 0x14072de10
bool Begin_Minimap_Update_WM(void* self,std::uint8_t clear); // 0x14026a6b0
bool Find_Recent_Lua_Map_WM(void* self,void* key,void** output,std::uint32_t selector,std::int32_t age); // 0x14065a780
float Object_Target_Radius_WM(void* object,void* target); // 0x1404f6e40
}
namespace leaf {
bool Load_Speech_Events_WM(void* self,const void* filename); // 0x140321450
bool Load_Weather_Audio_WM(void* self,const void* filename); // 0x140324e70
bool Load_Shadow_Blobs_WM(void* self,const void* filename); // 0x1404280b0
bool Load_Graphic_Detail_WM(void* self,const void* filename,std::uint8_t only_newer); // 0x14048aa00
}
namespace leaf {
std::uint32_t Set_Global_Lua_Value_WM(void* self,void* script,void* arguments); // 0x140256f80
std::uint32_t Load_Binding_Evaluator_WM(void* self,void* input); // 0x140661000
void Collect_Box_Entries_WM(void* self,const void* planes,std::uint32_t mask,void* result,std::uint8_t inside); // 0x1402100a0
}
namespace leaf {
void Set_Snapped_Grid_Matrix_WM(void* self,const float* const* matrix); // 0x140165cd0
float Score_Plan_Budget_WM(void* self,std::int32_t index,void* plan); // 0x140728330
}
namespace leaf {
bool Update_Collision_Speeds_WM(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406826f0
std::uint32_t Load_Hero_Clash_Types_WM(const char* filename); // 0x1404814d0
}
namespace leaf {
bool Calculate_Target_Aim_WM(void* object,void* settings,const float* matrix,void* target,float* rotation,const float* initial,float* destination,float* correction,std::uint8_t unchanged); // 0x14054a270
}
namespace leaf {
std::uint32_t Load_Build_State_WM(void* self,void* input); // 0x1406492f0
}
namespace leaf {
void Set_Button_Overlay_WM(void* self,std::uint8_t enable); // 0x140352880
}
namespace leaf {
void Transfer_Planet_Ownership_WM(void* self,void* source,void* object); // 0x140434940
}
namespace leaf {
bool Evaluate_Economy_Production_WM(void* self,void* input,double* output); // 0x140669420
}
namespace leaf {
float* Forecast_Target_Position_WM(void* self,float* output,void* source); // 0x140583930
}
