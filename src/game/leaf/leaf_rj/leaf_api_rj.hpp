#pragma once
#include <cstdint>
namespace leaf {
bool Initialize_Steam_Identity_RJ(); // 0x14006a050
bool Send_Steam_Packet_RJ(void* self, void* data, std::uint64_t size, std::uint64_t* sent, const std::uint64_t* id); // 0x14006c010
bool Read_Lobby_Double_RJ(void*, std::uint64_t lobby, const void* key, double* output); // 0x14006d9d0
bool Request_Lobby_List_RJ(void* self, std::uint64_t lobby); // 0x140078710
void Request_UGC_Details_RJ(void* self, const std::uint32_t* event); // 0x140072730
void Reset_Model_Animation_RJ(void* self); // 0x1402640d0
std::uint32_t Read_Chunk_Sequence_RJ(void* self, void* context, void* input); // 0x140699010
std::uintptr_t Queue_Hero_Pair_RJ(void* self); // 0x14056ceb0
void* Construct_Difficulty_Manager_RJ(void* self, const void* name); // 0x140484b90
bool Test_Model_Target_RJ(void* self, const std::uint64_t* target, void* candidate); // 0x14048a920
bool Evaluate_Missing_Fraction_RJ(void* self, void*, double* output); // 0x14065e840
bool Has_Persistent_Entry_RJ(void*, void* object, void* mode); // 0x1402f8b30
std::uintptr_t Register_Evaluator_RJ(std::uintptr_t passthrough, std::int32_t id, void* function); // 0x140696630
void* Copy_Owned_Records_RJ(void* begin, void* end, void* destination, void* allocator); // 0x1401cabe0
void Detach_Hero_Pair_RJ(void* self); // 0x1405db2c0
std::uintptr_t Attach_Three_Signals_RJ(void* self, void* value, void* target); // 0x140511950
float Get_Modified_Other_Speed_RJ(void* self, void* object); // 0x140372320
float Get_Modified_Speed_RJ(void* self, void* object); // 0x1403727a0
std::uint32_t Evaluate_Plan_Condition_RJ(void* self, void* object); // 0x140670cf0
void Cull_Bounds_List_RJ(void*, void* filter, void* planes, void* list); // 0x1401b3e50
void Update_Speed_Sliders_RJ(); // 0x1400a27e0
void Begin_Hero_Combat_RJ(void* self); // 0x1406abcd0
bool Start_Pending_Action_RJ(void* self, void* owner, void* target, std::uint64_t context, std::uint32_t mode, float fraction, float amount, std::uint32_t flags, const std::uint32_t* position); // 0x14063fe50
void Add_Camera_Transition_RJ(void* self, void* object); // 0x1404a1560
}
