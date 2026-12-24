#pragma once
#include <cstdint>
namespace leaf {
void Resize_Dword_Vector_CE(void* self, std::int32_t capacity, bool set_count, bool copy_old); // 0x140022040
void Terrain_Height_Bounds_CE(void* self, float* bounds); // 0x1401320d0
float Terrain_Bilinear_Height_CE(void* self, float x, float y); // 0x140135140
void Reset_Pointer_Vector_Storage_CE(void* self); // 0x140139170
void Resize_Vector3_Vector_CE(void* self, std::int32_t capacity, bool set_count, bool copy_old); // 0x14019f6a0
float* Subtract_Euler_Once_CE(const float* self, float* result, const float* other); // 0x14020b100
bool Ray_Box_Candidate_CE(void* self); // 0x14020cd70
void SH_Irradiance_Matrices_CE(const float* coefficients, float* red, float* green, float* blue); // 0x1402374a0
void Remove_From_Six_Render_Lists_CE(void* self, void* item); // 0x14025c490
}
