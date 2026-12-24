#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Erase_Tree_Value_KT(void* self, const std::uint64_t* key);  // 0x14055b3a0
void* Construct_SpacePathFinder_KT(void* self);  // 0x140596850
void Recompute_Flags_KT(void* self, void* removed);  // 0x14059f020
void Clear_Hash_Flags_KT(void* self, std::uint64_t key, std::uint32_t flags);  // 0x1405a94e0
std::uint32_t Classify_Players_KT(void* first, void* second);  // 0x1405c28e0
bool Is_Clear_Of_Proximity_List_KT(void* unused, void* object, const float* point, void* list);  // 0x1405d4630
void Destroy_Named_Node_Owner_KT(void* self);  // 0x1405dcee0
bool Find_Candidate_Point_KT(void* self, float* result);  // 0x1405ea190
double Maximum_Matching_Weight_KT(void* filter, void* owner, std::uint64_t key);  // 0x1405f2150
double Nested_Type_Weight_KT(void* self, std::int32_t key);  // 0x1405f22c0
void* Get_Adjustment_Or_Dummy_KT(void* self, std::uint32_t index);  // 0x14060f560
void Decrement_Timers_KT(void* self, void* object, float delta);  // 0x140615700
void Update_Steering_KT(void* self, const float* current, float* output);  // 0x140624c10
void Erase_Int_Key_KT(void* self, std::int32_t key);  // 0x14064ed10
void Destroy_Linked_Vectors_KT(void* self);  // 0x140653470
bool Copy_Unused_Ticket_Record_KT(void* context, void* object, std::uint32_t* output);  // 0x140680510
void* Construct_PotentialPlan_KT(void* self);  // 0x1406be9c0
void Destroy_Four_Vectors_KT(void* self);  // 0x1406bf0d0
void Destroy_Laser_Defense_KT(void* self);  // 0x140715fa0
bool Contains_Target_Predicate_KT(void* self, void* const* reference);  // 0x140721a50

// Appended entry points for previously recovered helpers.
float Radius_Plus_Angle_Term_KT_Entry(void* self); // 0x1405d1d30
float Scale_By_Mode_Table_KT_Entry(void* self); // 0x1403724d0
double Entry_Value_0_At_KT_Entry(void* self, std::int32_t index); // 0x14068dc80
bool Game_Strings_Equal_KT_Entry(const void* a, const void* b); // 0x1402d8cf0
bool Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(void* context, void* object, const float* point); // 0x14050eeb0
std::int32_t Get_Vector34_Int_KT_Entry(void* self, std::uint32_t index); // 0x14054fcc0
void* Copy_Record52_Quad_KT_Entry(void* self, void* out, std::uint32_t index); // 0x14054fd00
}
