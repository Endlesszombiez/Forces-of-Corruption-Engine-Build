#pragma once
#include <cstdint>
namespace leaf {
void Register_Unit_Ability_Cancelled_UE(); // 0x14001b260
void Register_Original_Target_Destroyed_UE(); // 0x14001cd10
float Forward_Production_Income_UE(void* self,void* object,std::uint8_t untaxed); // 0x1403f85d0
float* Compute_Equivalent_Path_Heading_UE(void* self,float* output,void* path,std::uint32_t index,const float* point,const float* current,std::uint8_t adjust,std::uint8_t force); // 0x14061dff0
void Format_Tree_Cull_Statistics_UE(void* output); // 0x14020eba0
float Query_Path_Range_UE(void* self,void* target,std::uint32_t kind); // 0x14073f5f0
void Clear_Managed_Vector_Groups_UE(void* self); // 0x140653cd0
void Collect_Collision_Peers_UE(void* self,std::int32_t kind,void* object,void* output); // 0x140505490
void* Copy_Configuration_UE(void* self,const void* source); // 0x1405226b0
std::uintptr_t Draw_Fade_Quad_UE(void* self); // 0x1401b22a0
void Cleanup_Ability_Effects_UE(void* self,void* object,std::int32_t force); // 0x14071bcc0
void Parse_Story_Planet_Lists_UE(void* self,std::int32_t mode,void* input); // 0x140463ec0
void Parse_Story_Planet_Selection_UE(void* self,std::int32_t mode,void* input); // 0x140464990
void Parse_Story_Hero_Planet_Lists_UE(void* self,std::int32_t mode,void* input); // 0x140466370
void Clear_Steam_Player_Lobby_Data_UE(void* unused,std::uint64_t lobby,std::int32_t player); // 0x140073410
std::uint32_t Load_Steam_Player_Lobby_Data_UE(void* unused,std::uint64_t lobby,std::uint32_t player,void* output); // 0x140075ee0
std::uintptr_t Remove_Formation_UE(void* self,void* target); // 0x1404f7b40
void Merge_Formation_UE(void* self,void* source,std::uint8_t preserve); // 0x14041fa90
std::uint8_t Load_Plan_Micro_Chunks_UE(void* self,void* input); // 0x1406bc0e0
std::uint32_t Load_Reference_Chunks_UE(void* self,void* input); // 0x140664620
void Parse_Scrollbar_UE(void* self,void* owner,void* input); // 0x1401dea50
void* Format_Scored_Record_UE(void* self,void* output); // 0x1404ddc70
void Post_Landed_Story_Events_UE(void* self,void* planet,void* team); // 0x140328720
bool Evaluate_Required_Objects_UE(void* self,void* parameters,double* output); // 0x1407357d0
void Build_Weighted_Pairs_UE(void* self,void* input,void* output,void* object,void* modifiers); // 0x140619680
void Setup_Movement_Signals_UE(void* self); // 0x14073c6f0
void Setup_Child_Scrollbar_UE(void* self,void* owner); // 0x1401cfca0
void* Copy_Light_Source_UE(void* self,const void* source); // 0x14014a200
void Service_File_Transfer_UE(void* self); // 0x14022ef80
}
