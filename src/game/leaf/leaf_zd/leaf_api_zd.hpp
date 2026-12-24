#pragma once
#include <cstdint>
namespace leaf {
void Reset_Tactical_Stats_ZD(void* self); // 0x140487810
std::uint32_t Query_Object_Layers_ZD(void* self,void* query); // 0x14059a860
std::uint32_t Save_Evaluator_Scripts_ZD(void*,void* output); // 0x1405e8160
std::uint8_t Save_Build_System_ZD(void* self,void* output); // 0x140526470
bool Has_Selectable_At_Point_ZD(const float* point); // 0x140437150
void Service_Scoring_Script_ZD(void* self); // 0x140488660
void* Construct_Lua_Script_ZD(void* self); // 0x140242570
std::uint32_t Evaluate_Script_ZD(void* self,void* context,double* output); // 0x140652040
void Update_Object_Tint_ZD(void* self,void* object); // 0x14053daa0
void Notify_Unit_Battle_ZD(void* self,void* attacker,void* target); // 0x1404d8ae0
void Movement_Receive_Signal_ZD(void* self,void* sender,std::uint32_t signal,void* data); // 0x1406af640
void Space_Movement_Receive_Signal_ZD(void* self,void* sender,std::int32_t signal); // 0x14073ab80
std::uintptr_t Dispatch_Ability_Control_ZD(void* control); // 0x140346ea0
void Campaign_Chart_Event_ZD(void* event); // 0x140096d90
void Position_Object_Ability_Icon_ZD(void* self,void* object,std::uint64_t key,std::int32_t index,std::int32_t count); // 0x1403120c0
void Populate_Type_Description_ZD(void* self,void* type); // 0x1402f1f20
void* Populate_Detail_Panel_ZD(void* self,std::int32_t amount,const char* icon,void* title,void* body,std::int32_t credits,void* footer,void* icons,float icon_scale,float small_scale,std::uint8_t alternate,const float* body_color); // 0x1402eb890
void Reset_Selection_Display_ZD(void* self); // 0x1403d3200
void Show_Battle_Load_Dialog_ZD(); // 0x14008cb50
}
