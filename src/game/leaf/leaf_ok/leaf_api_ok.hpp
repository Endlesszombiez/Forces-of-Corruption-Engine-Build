#pragma once
#include <cstdint>
namespace leaf {
void* Select_Minimum_Ranked_OK(void* self, std::uint8_t contained); // 0x140038290
void* Move_Inspection_Record_OK(void* self, void* source); // 0x14010e1d0
void Destroy_Inspection_Record_OK(void* self); // 0x14010ed20
bool Read_Animation_Record_OK(void* self, void* input); // 0x1401a0f40
void Destroy_Dialog_OK(void* self); // 0x1401e05d0
void Write_Image_Pixel_OK(void* self, const float* point, std::int32_t size, std::uint32_t color); // 0x14026add0
std::uint32_t Count_Player_Groups_OK(void* self, void* key, std::uint8_t all); // 0x140281ac0
std::uint32_t Query_Related_Player_Flag_OK(void* unused, void* object, void* owner); // 0x1402c0340
std::uint8_t Query_Object_Property_OK(void* self, void* object); // 0x14048d5e0
std::uintptr_t Evaluate_Next_Token_OK(void* self, void* context, void* output); // 0x1404dd1d0
float Minimum_Collision_Speed_OK(void* self, float speed, void* object, std::uint8_t* flag); // 0x140509ea0
void Remove_Instantiated_Goal_OK(void* self, void* const* goal_ref); // 0x1407225d0
}
