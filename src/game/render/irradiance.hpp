#pragma once
#include <cstdint>
namespace engine::graphics {
struct Light_Vector3 {float X,Y,Z;};
struct Light_Context {
    std::uint8_t Unknown[0x10];Light_Vector3 Ambient;float Weights[3];
    Light_Vector3 Colors[3],Specular[3],Directions[3];float Coefficients[27];
};
static_assert(sizeof(Light_Context)==0x100);
std::uint8_t* Basis_Dirty_Storage() noexcept;
std::uint8_t* Combined_Irradiance_Dirty_Storage() noexcept;
std::uint8_t* Fill_Irradiance_Dirty_Storage() noexcept;
float* Shadow_Distance_Storage() noexcept;
float Shadow_Distance() noexcept;
void SH_Irradiance_Matrices(const float*,float*,float*,float*);
void Accumulate_SH_Irradiance(float*,const float*,const float*,float);
void Stage_Light_Context(const void*);
void Store_Matrices(const float* coefficients,float* stored);
void Stage_SH_Irradiance(const float*);
void Accumulate_Staged_SH_Irradiance();
void Update_Combined_Irradiance();
void* Combined_Irradiance();
void* Fill_Irradiance();
void* Transformed_Light_Basis(bool inverse,std::int32_t index);
void Evaluate_Wind_Vector(void* wind,const float* input,float* output);
}
