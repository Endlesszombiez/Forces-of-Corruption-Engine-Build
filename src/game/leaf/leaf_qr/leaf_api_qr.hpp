#pragma once
#include <cstdint>
namespace leaf {
bool Meets_Primary_Threshold_QR(void* self, void* object); // 0x1406129c0
bool Meets_Secondary_Threshold_QR(void* self, void* object); // 0x1406139f0
bool Insert_Evaluator_Record_QR(void* self, std::uint32_t key, void* value); // 0x14064cbd0
void Destroy_Game_Object_Type_Evaluator_QR(void* self); // 0x14064f440
void* Destroy_Weighted_Type_List_QR(void* self); // 0x14068d730
std::uint64_t Reallocate_Weighted_Entries_QR(void* self, std::uint64_t capacity); // 0x14068e810
void Advance_Path_Position_QR(void* self, void* object, void* target, void* path, std::int32_t index); // 0x1406f2490
}
