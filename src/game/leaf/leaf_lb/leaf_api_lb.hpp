#pragma once
#include <cstdint>

namespace leaf {
void Find_Script_Block_LB(void* self, std::uint32_t* first, std::uint32_t* last); // 0x1405fc210
void Update_Weighted_Physics_LB(void* self, float elapsed); // 0x140614340
float* Select_Equivalent_Heading_LB(void* self, float* output, const float* current, const float* candidate); // 0x14061ca90
void Advance_Banked_Angles_LB(void* self, const float* current, const float* target, float* heading_budget, float* pitch_budget, float* output, bool gate); // 0x14063d530
void Advance_Positive_Heading_LB(void* self, const float* current, const float* target, float* heading_budget, float* pitch_budget, float* output); // 0x140646550
void* Construct_Plan_Definition_LB(void* self); // 0x14066ec20
void Destroy_Dynamic_Land_Path_Finder_LB(void* self); // 0x140673e20
void Select_Nearest_Path_Endpoints_LB(void* self); // 0x1406741f0
bool Update_Collision_Pass_State_LB(void* self); // 0x140683ee0
float Estimate_Collision_Clearance_Time_LB(void* unused, void* first, void* second, const float* heading); // 0x140686b20
std::uint32_t Begin_Paired_Transition_LB(void* self, std::uint32_t frame); // 0x1406aba30
void Rehash_Object_Id_Map_LB(void* self, std::uint64_t buckets); // 0x1406bb850
void* Move_Plan_Records_LB(void* first, void* last, void* destination); // 0x1406be320
void Clear_Potential_Plan_References_LB(void* self, void* key); // 0x1406c2520
void* Reset_Plan_Record_Storage_LB(void* self, void* storage, std::uint64_t count, std::uint64_t capacity); // 0x1406c5fa0
std::uint32_t Sift_Reverse_Goal_Heap_LB(std::uint32_t* end, std::int64_t hole, std::uint64_t count, const std::uint32_t* value, const void* weights); // 0x1406c7580
void* Construct_Goal_Map_Pair_LB(void* self); // 0x140721360
std::uint32_t Parse_Required_Property_Pair_LB(void* self, void* cursor); // 0x140724960
void* Construct_Tactical_Location_Evaluator_LB(void* self); // 0x14072c560

// Entry points appended to the recovered owners, without new registrations.
float* Degrees_To_Cos_Sin_LB_Entry(const void* angle, float* out); // 0x14041c000
float Length_From_Two_Outputs_LB_Entry(std::uint64_t self); // 0x140371df0
void Release_Pointer_Vector_Elements_LB_Entry(void* self); // 0x14067a030
void Clear_Owned_Entries_Then_Tidy_LB_Entry(void* self); // 0x140673c40
void* Move_Dword_Vector_LB_Entry(void* self, void* source); // 0x1406bf230
}
