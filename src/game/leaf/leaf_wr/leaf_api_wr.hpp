#pragma once
#include <cstdint>
namespace leaf {
bool Evaluate_Inactive_Ability_Ratio_WR(void* self,void* input,double* output); // 0x14072d5c0
void* Delete_Adjusted_Task_Force_WR(void* self,std::uint32_t flags); // 0x1405f96ac
std::uint8_t Evaluate_Global_Context_WR(void* self,void* request,double* output); // 0x1406d9570
bool Evaluate_Recent_Or_Cache_WR(void* self,void* input,double* output,std::uint32_t selector); // 0x14065e380
bool Evaluate_Weighted_Map_WR(void* self,void* input,double* output); // 0x14065a980
void Get_Float_Pair_Bounds_WR(void* self,std::uint32_t* first,std::uint32_t* last); // 0x1402c8360
void Get_Spline_Bounds_WR(void* self,std::uint32_t* first,std::uint32_t* last); // 0x1402c82d0
void Check_Audio_Constants_Reload_WR(void* self); // 0x140445370
std::uint32_t Find_Fitting_Arc_Prefix_WR(void* self,void* items,float radius,void* target); // 0x1405d1a50
void* Construct_Victory_Conversion_WR(); // 0x140341ff0
void* Construct_Damage_Conversion_WR(); // 0x1405e1ac0
void* Construct_Hardpoint_Conversion_WR(); // 0x14053f7b0
void* Construct_Move_Action_Conversion_WR(); // 0x1405ea440
void Add_Perception_Diagnostics_WR(void* self); // 0x1406c8180
void Populate_Goal_Diagnostics_WR(void* self); // 0x1404dbad0
void* Delete_AI_Player_WR(void* self,std::uint32_t flags); // 0x1404af870
void* Construct_Thread_Value_WR(std::uint32_t id); // 0x140254b30
void Update_Recursive_Planet_Score_WR(void* self,void* source,void* object,void* score,void* record); // 0x140435020
void Assign_Contrast_Type_WR(void* self,std::int32_t index,void* input); // 0x14072a720
std::uint32_t Load_Perception_Lua_Map_WR(void* self,void* context,void* input); // 0x140696990
bool Remove_Object_Type_Effects_WR(void* self,void* object,void* player); // 0x14070b810
void Reassign_Lobby_Player_Slots_WR(void* self); // 0x140070840
void Print_Parameter_Binding_WR(void* self,void* input); // 0x1406dfd40
bool Load_Game_Constants_WR(void* self,const void* input); // 0x1402cb210
bool Load_Dynamic_Track_Fx_WR(void* self,const void* input); // 0x14046ffe0
}
namespace leaf {
void* Set_Cinematic_Weight_WR(void* self,void* script,void* params); // 0x14069d110
void* Find_Deadly_Enemy_WR(void* self,void* script,void* params); // 0x14069c080
}
namespace leaf {
void Show_Production_Options_WR(void* self,void* object); // 0x1402dcdd0
}
namespace leaf {
void Load_Gameplay_UI_Textures_WR(void* self); // 0x140030010
}
namespace leaf {
void Reset_Command_Bar_WR(void* self); // 0x1403035c0
}
namespace leaf {
void Update_Planet_Command_Buttons_WR(void* self,void* record,std::int32_t index); // 0x1403ec380
}
