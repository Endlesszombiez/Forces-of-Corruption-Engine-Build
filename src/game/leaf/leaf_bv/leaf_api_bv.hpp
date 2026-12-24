#pragma once
#include <cstdint>
namespace leaf {
void* Scale_And_Clamp_Color_BV(const void* color, void* result, float scale); // 0x1401f9860
void* Copy_Oriented_Rect_BV(void* result, const void* source); // 0x14020cfe0
bool Oriented_Rect_Contains_Point_BV(const void* rectangle, const void* point); // 0x14020da80
std::uint32_t Classify_Box_Against_Box_BV(const void* outer, const void* inner); // 0x14020bb60
std::uint32_t Classify_Box_Against_Planes_BV(const void* planes, const void* box, std::uint32_t* mask); // 0x14020be80
void* Direction_To_Euler_BV(void* result, const void* from, const void* to); // 0x14020acd0
bool Remove_First_Vector_Pointer_BV(void* vector, const void* value); // 0x1400474a0
void Resize_Pointer_Vector_BV(void* vector, std::uint32_t capacity, std::uint8_t activate, std::uint8_t preserve); // 0x140047aa0
void Resize_Reference_Vector_BV(void* vector, std::uint32_t capacity, std::uint8_t activate, std::uint8_t preserve); // 0x1401399c0
bool Add_Vector_Pointer_BV(void* vector, const void* value); // 0x140046fc0
bool Add_Vector_Dword_BV(void* vector, const void* value); // 0x14008c8d0
void* Construct_Utf8_From_Wide_BV(void* result, const wchar_t* text); // 0x140200710
bool Add_Indexed_Membership_BV(void* self, void* target, std::int32_t index); // 0x140149490
void Reset_State_And_Record_Indices_BV(void* self); // 0x1401610d0
void Add_Unique_Reference_Notification_BV(std::uint64_t destination, std::uint64_t saved, std::uint64_t context, std::uint64_t auxiliary, std::uint32_t flags); // 0x1401fe5f0
void Clear_Selection_And_Release_Objects_BV(void* self); // 0x140036140
}
