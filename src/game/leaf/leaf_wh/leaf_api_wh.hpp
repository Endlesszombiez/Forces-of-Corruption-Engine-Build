#pragma once
#include <cstdint>
namespace leaf {
bool Average_Default_Evaluations_WH(void* self,void* input,double* output); // 0x140667100
bool Evaluate_Default_Maximum_WH(void* self,void* request,double* output); // 0x1406e39e0
std::int32_t Initialize_Main_Log_WH(); // 0x14001aad0
void Print_Diagnostic_Children_WH(void* self); // 0x1405f4d60
std::uintptr_t Clear_Planner_Resources_WH(void* self); // 0x140474be0
std::uint32_t Apply_Or_Remove_Modifiers_WH(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140703f50
void Erase_Nested_Map_WH(void* self,void* allocator,void* node); // 0x1405267b0
}
namespace leaf {
float Evaluate_Spline_WH(void* self,float input); // 0x1402c84b0
void Print_Owned_Diagnostic_Items_WH(void* self); // 0x1404afa90
void Broadcast_Save_Game_Selection_WH(std::int32_t index); // 0x1400ba3e0
}
namespace leaf {
std::uint8_t Load_Goal_References_WH(void* self,void* script,void* source); // 0x1405fd470
}
namespace leaf {
bool Check_Object_Pair_WH(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140680650
std::uintptr_t Receive_Task_Event_WH(void* self,std::uintptr_t pass_rdx,std::uint32_t code,void* source); // 0x140696c20
}
namespace leaf {
void Parse_Faction_Database_WH(void* self,void* cursor); // 0x14033e9a0
}
namespace leaf {
void* Get_Map_Display_Name_WH(void* output,const void* source,std::int32_t category); // 0x1400c36a0
void Open_Network_Options_WH(std::uint8_t first,std::uint8_t second); // 0x1400ce6b0
void* Withdraw_Land_Units_WH(void* self,void* script); // 0x1406ec2b0
}
namespace leaf {
std::uint32_t Apply_Player_Effects_WH(void* self,void* source,void* destination); // 0x14070b3f0
std::uint32_t Remove_Player_Effects_WH(void* self,void* source,void* destination); // 0x14070ab50
}
namespace leaf {
std::uint8_t Load_Task_Fields_WH(void* self,void* script,void* source); // 0x140723820
}

namespace leaf {
bool Toggle_Unit_Ability_WH(void* self,std::int32_t ability,std::uint8_t enable); // 0x1403a4070
std::uint32_t Evaluate_Owner_Ratio_WH(void* self,void* input,double* output); // 0x140732f40
void Collide_And_Integrate_Particle_WH(void* self,std::int32_t index,float delta); // 0x140167350
}

namespace leaf {
void Sort_Float_Pairs_WH(void* begin,void* end,std::int64_t budget,std::uint8_t flag); // 0x1402c3c10
std::uint32_t Parse_Font_Styles_WH(void* self,void* cursor,void* records); // 0x1401c4bc0
}

namespace leaf {
void Initialize_Muzzle_Resources_WH(void* self); // 0x14054cb00
}

namespace leaf {
void Refresh_Label_Text_WH(void* self); // 0x1401e8520
}

namespace leaf {
bool Initialize_Graph_Adjacency_WH(void* self); // 0x1405a7da0
}

namespace leaf {
bool Count_Eligible_Evaluations_WH(void* self,void* request,double* output,std::uint32_t key); // 0x140668490
}

namespace leaf {
void Consider_Production_Candidate_WH(void* self,void* candidate,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140695c90
}
