#pragma once
#include <cstdint>
namespace leaf {
bool Remove_String_Vector_Entry_CG(void* vector, std::int32_t index); // 0x140446780
void Recompute_Position_Tangents_CG(void* track); // 0x140499ef0
void Recompute_Rotation_Tangents_CG(void* track); // 0x14049a1d0
void* Construct_Music_Event_Reference_CG(void* self); // 0x1404c3b10
void* Construct_Speech_Event_Reference_CG(void* self); // 0x1404c41c0
std::uint8_t Apply_Effect_To_Two_Objects_CG(void* self, void* first, void* second); // 0x14048e4d0
bool Solve_Projectile_Launch_CG(void* self, const float* from, const float* to, float* angle, float* speed); // 0x14054a6f0
float* Path_Facing_Orientation_CG(void* self, float* result, void* path, std::uint32_t index, const void* position, std::uint8_t steering); // 0x1405ab840
}
