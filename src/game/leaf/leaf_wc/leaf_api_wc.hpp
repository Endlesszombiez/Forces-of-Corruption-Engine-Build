#pragma once
#include <cstdint>
namespace leaf {
void Clear_Shadow_Registry_WC(void* self); // 0x140428570
void Notify_Active_Abilities_WC(void* self); // 0x14039fb40
float Get_Production_Cost_WC(void* self); // 0x140649130
bool Render_Effect_Is_Ready_WC(void* self); // 0x1401ae5f0
void Click_GUI_Item_43_WC(); // 0x1402dcd60
bool Begin_Object_Selection_WC(void* self,void* object,const float* position); // 0x1403bd630
void Apply_Neighbor_Target_Effects_WC(void* self,void* target); // 0x1402b38c0
std::uintptr_t GUI_Component_Stop_Flash_WC(void*,void* script,void* args); // 0x1406a81e0
std::uintptr_t GUI_Component_Blink_WC(void*,void* script,void* args); // 0x1406a72b0
std::uintptr_t Suspend_Locomotor_WC(void* self,void* script,void* args); // 0x1405815e0
}
namespace leaf {
std::uint32_t Load_Float_Curve_WC(void* self,void* reader); // 0x14016f8c0
void Set_GUI_Font_Index_WC(void* self,std::int32_t index); // 0x140350ed0
std::uint32_t Select_Ability_Command_WC(void* self,void* objects,void** selected,void* argument,const char** text); // 0x1403d2020
}
namespace leaf {
bool Evaluate_Maximum_WC(void* self,void* request,std::uint32_t parameter,double* output); // 0x1406e36a0
bool Evaluate_Matching_Income_WC(void* self,void* request,double* output); // 0x140669ca0
bool Evaluate_Planner_WC(void* self,void* target,void* output); // 0x140474dd0
bool Evaluate_Normalized_WC(void* self,void* request,std::uint32_t parameter,double divisor,double* output); // 0x1406dba00
double Evaluate_Income_WC(void* self,void* item,std::uint64_t mask,std::uint8_t all); // 0x1405f2430
}
namespace leaf {
void* Create_Force_Alignment_Conversion_WC(); // 0x1405ddaa0
std::int32_t Get_Dominant_Relation_WC(void* self); // 0x140395920
bool Can_Issue_Build_Request_WC(void*,void* object); // 0x14042e400
void* Withdraw_Units_WC(void* self,void* script); // 0x1406e77e0
std::uint32_t Report_Lua_Errors_WC(void* state); // 0x140246940
}
namespace leaf {
void Set_Ability_State_WC(void* self,std::int32_t index,std::uint8_t enabled,std::uint64_t value); // 0x1403a78b0
void Track_Space_Ship_WC(void* self,void* object); // 0x1406b9b60
}
namespace leaf {
bool Can_Produce_Type_WC(void* self,void* type,void* object,std::uint8_t check_budget,std::uintptr_t unused,int* failure,std::uint64_t* detail); // 0x1402804d0
}
namespace leaf {
bool Formation_Position_Is_Clear_WC(void* self,const float* point,void* holder,void* excluded,void* output); // 0x14043a070
}
