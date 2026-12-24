#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Story_Log_VY(); // 0x14001ab40
void Send_Wide_Steam_Chat_VY(void* self,const void* text); // 0x14006dfb0
void Select_Known_Broadcast_Player_VY(std::int32_t slot); // 0x1400ba9e0
void* Copy_Internet_Players_VY(void* self,const void* source); // 0x140332c30
void Reset_Graphic_Detail_VY(void* self,void* node); // 0x1406071a0
std::int32_t Append_Ref_Binding_VY(void* self,void* first,std::uint32_t kind,void* second); // 0x14014e540
void Set_Goal_Target_VY(void* self,void* target,std::uint32_t kind); // 0x14064abf0
bool Same_Connectivity_Region_VY(void* self,void* first,void* second,std::int32_t player,std::int32_t mode); // 0x14050ecd0
}

namespace leaf {
void* Highest_Aggregate_Object_VY(void* self); // 0x14069bf60
void Set_Pending_Position_VY(void* self,const std::uint32_t* position); // 0x1404ea3f0
std::uintptr_t Script_Component_Visibility_VY(void* self,void* script,void* params); // 0x1406a84e0
void* Script_Find_Player_VY(void* self,void* script,void* params); // 0x1406a4820
bool Can_Build_Type_VY(void* self,void* type); // 0x140288b80
std::uint32_t Apply_Effect_To_Player_VY(void* self,void* object,void* player); // 0x14070a640
std::uint32_t Apply_Effect_To_Player_Collection_VY(void* self,void* object,void* player); // 0x14070b1a0
std::uint32_t Remove_Effect_From_Player_VY(void* self,void* input,void* owner,void* target); // 0x14070fb90
}

namespace leaf {
void* Create_Subgame_Mode_Conversion_VY(); // 0x1405de710
void* Construct_Surface_Records_VY(void* self,void* node); // 0x1405ebcd0
std::uint32_t Load_Node_Collection_VY(void* self,void* input); // 0x1405d7f10
void Commit_Reserved_Object_VY(void* self,std::int32_t index,void* plan); // 0x140728fd0
void Open_Advanced_Video_Dialog_VY(); // 0x14007fad0
}

namespace leaf {
void Refresh_Perception_Values_VY(void* self,void* target); // 0x1406d8f80
bool Evaluate_Group_Perception_VY(void* self,void* input,std::uint32_t key,double* output); // 0x1406d9bd0
float Perception_Distance_VY(void* self,void** first,void** second,void* movement,void* storage,void* player,std::uint8_t simple); // 0x1403f06d0
}

namespace leaf {
void* Query_Radius_Objects_VY(void* self,std::int32_t kind,std::int32_t tree_index,const float* position,float radius,std::int32_t maximum,std::uint8_t sort); // 0x1402a8fb0
void Add_Steam_Lobby_Player_VY(void* self,std::uint64_t id); // 0x140073f20
}

namespace leaf {
void Parse_Text_Crawl_Database_VY(void* self,void* cursor); // 0x1405d9e10
void Shutdown_Connection_VY(void* self); // 0x14006a190
}
