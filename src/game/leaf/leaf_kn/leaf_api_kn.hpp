#pragma once
#include <cstdint>

namespace leaf {
void* Delete_Locomotor_Common_KN(void* self, std::uint32_t flags); // 0x14062f680
void* Delete_Surface_FX_KN(void* self, std::uint32_t flags); // 0x140644e90
void Delete_Membership_Context_KN(void* self); // 0x1406477f0
void* Construct_AI_Build_Task_KN(void* self); // 0x1406478c0
std::uint64_t Reset_Record18_Vector_KN(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity); // 0x1406597f0
std::uint64_t Find_Byte_KN(void* self, std::uint64_t key); // 0x140671c90
void* Construct_Land_Path_Finder_KN(void* self); // 0x140673b10
std::uint32_t Blocked_Neighbor_Mask_KN(const std::int32_t* origin); // 0x14067a2d0
void* Create_Moving_Collision_KN(void* first, void* second, std::int32_t value); // 0x140680420
void* Construct_Execution_Path_Finder_KN(void* self); // 0x140690bf0
void Destroy_Execution_Path_Finder_KN(void* self); // 0x140690d90
bool Contains_Qword_KN(void* self, std::uint64_t key); // 0x1406b83c0
void Sort_Three_Goal_Keys_KN(std::uint32_t* first_end, std::uint32_t* middle_end, std::uint32_t* last_end, void* weights); // 0x1406c7190
void* Construct_Space_Ship_Evaluator_KN(void* self, void* owner, std::uint64_t third, std::uint64_t fourth); // 0x1406d1d70
bool Remove_Matching_Object_Keys_KN(void* holder, void* object, void* list_owner); // 0x14070c180
void* Construct_Laser_Defense_KN(void* self); // 0x140715eb0
void* Construct_Drain_Life_KN(void* self); // 0x14071aac0
std::uint64_t Find_Nested_Identity_Value_KN(void* self, std::uint64_t key, std::uint64_t nested_key); // 0x140721e90
std::int64_t Find_Key_Vector_Size_KN(void* self, std::int32_t key); // 0x140721f70
void* Create_Region_Target_KN(void* owner, const std::uint32_t* position, std::int32_t region); // 0x140725340

// 0x140690ce0, appended entry point in leaf_jh/leaf_jh_misc.cpp.
void Tidy_Two_Byte_Vectors_Masked_KN_Entry(void* self);
}
