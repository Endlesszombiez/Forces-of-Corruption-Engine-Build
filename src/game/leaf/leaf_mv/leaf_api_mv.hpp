#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Signed_Byte_MV(void* self, void* result, const void* value); // 0x14040c530
void Insert_Signed_Byte_Range_MV(void* self, void* begin, void* end); // 0x14040ccb0
void* Insert_Unsigned_Default_MV(void* self, void* result, const void* key); // 0x1405a84f0
void* Insert_Unsigned_Byte_MV(void* self, void* result, const void* value); // 0x1405a8770
void* Insert_Signed_Float_MV(void* self, void* result, const void* value); // 0x1406de370
std::uint64_t Erase_Unsigned_Key_MV(void* self, const void* key); // 0x14047f960
std::uint64_t Erase_Signed_Key_MV(void* self, const void* key); // 0x1406ad620
void Rehash_Composite_Key_MV(void* self, std::uint64_t requested); // 0x1404e0270
void* Insert_Moved_String_Int_MV(void* self, void* result, void* source); // 0x1405a89f0
bool Save_Timed_Maps_MV(void* self, void* writer); // 0x1405367e0
bool Save_Spatial_Collection_MV(void* self, void* writer); // 0x1405d83e0
float Measure_Clamped_Path_MV(void* self, const void* point, const void* a, const void* b); // 0x1405a1e70
float Sum_Eligible_Object_Ratings_MV(void* self, std::int32_t group, std::uint8_t parent_filter, std::uint8_t mode_filter); // 0x1402ab6c0
void Remove_Grid_Influence_MV(void* self, void* entry); // 0x140656d10
void Select_Weighted_Effect_MV(void* unused, void* policy, void* type, void* candidates, void* baseline, float* best, std::uint32_t* index, float scale, std::uint8_t force); // 0x14072b3e0
}
