#pragma once
namespace leaf {
bool Record_Lists_Contain_Key_CH(void* self, void* key); // 0x140370630
void Alternate_Dimensions_CH(void* self, float* width, float* height); // 0x140371d20
float Scaled_Width_CH(void* self); // 0x140371e70
float Alternate_Scaled_Width_CH(void* self); // 0x140371f30
float Scaled_Height_CH(void* self); // 0x140372040
void Euler_Degrees_Matrix_CH(const float* angles, float* matrix); // 0x14020b350
void Look_At_Matrix_CH(float* matrix, const float* start, const float* end, float roll); // 0x14022d600
void Accumulate_SH_Irradiance_CH(float* coefficients, const float* direction, const float* color, float weight); // 0x140236550
void Vertex_Bounds_CH(void* self); // 0x14015c6f0
}
