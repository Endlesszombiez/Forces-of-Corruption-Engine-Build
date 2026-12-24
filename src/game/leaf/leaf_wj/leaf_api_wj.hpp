#pragma once
#include <cstdint>
namespace leaf {
bool Evaluate_Default_Group_WJ(void* self,void* input,double* output); // 0x1406d9f60
std::uint8_t Evaluate_Default_Normalized_Sum_WJ(void* self,void* input,double* output); // 0x1406dbce0
void Preload_Shader_Patterns_Forward_WJ(); // 0x14013e180
bool Queue_Owner_Timed_Effect_WJ(void* self,void* object,void* target); // 0x14070f4a0
bool Play_Next_Hero_Clash_WJ(); // 0x1403225a0
void Sort_Goal_Collections_WJ(void* self); // 0x1407229d0
void* Construct_Weighted_Type_List_WJ(void* self); // 0x14068d580
void Choose_Corruption_Option_WJ(void* self,std::int32_t index); // 0x1403de390
bool Evaluate_Area_Threat_WJ(void* self,void* context,double* output); // 0x14072e410
std::uintptr_t Destroy_AI_Budget_WJ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140610ae0
void* Create_Formation_Grouping_Enum_WJ(); // 0x1405de0f0
void* Create_Unit_Collision_Enum_WJ(); // 0x1405e1110
std::uint32_t Override_Max_Speed_WJ(void* self,void* script,void* arguments); // 0x14057e590
std::uint32_t Set_GUI_Component_Text_WJ(void* self,void* script,void* arguments); // 0x1406a82d0
void* Wait_For_Ground_Base_WJ(void* self,void* script,void* arguments); // 0x14069a8b0
void Set_Label_Visible_WJ(void* self,std::uint8_t visible); // 0x1401e98a0
std::uint8_t Apply_Area_Timed_Effect_WJ(void* self,void* source,void* target,void* removeOwner,void* addOwner); // 0x14070f950
void* Any_Static_Collider_WJ(void* self,void* script,void* arguments); // 0x1406a4b50
void Parse_Trade_Route_WJ(void* self,void* cursor); // 0x1405c3840
bool Set_Object_Ability_11_WJ(void* self,std::uint8_t enabled); // 0x1403a3260
void Configure_Radar_Map_WJ(void* self,std::int32_t mode,std::int32_t index,void* reference); // 0x140358b00
void Update_Threat_Record_WJ(void* self,void* input); // 0x140653a50
void Pick_Low_Threat_Target_WJ(void* self,void* target,std::int32_t attachment); // 0x1404f5390
void Advance_Team_Movement_WJ(void* self,float speed,float altitude); // 0x1405c9e90
void Print_Goal_Bindings_WJ(void* self,void* input); // 0x1406d4e50
void* Give_Desire_Bonus_WJ(void* self,void* script,void* arguments); // 0x140699ab0
void* Collect_Internet_Players_WJ(void* self,void* name); // 0x140335060
void* Construct_Story_Subplot_WJ(void* self,const char* filename,std::uint8_t load); // 0x14052d400
void Transfer_GUI_Fleet_WJ(void* self,void* sourceGUI,void* destinationGUI); // 0x1403d02e0
bool Find_Graph_Path_WJ(void* self,void* input,void* output); // 0x1405a6d00
void* Construct_Faction_WJ(void* self,void* cursor); // 0x14033a580
}
