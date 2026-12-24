#pragma once
#include <cstdint>
namespace engine::camera {
enum class Parameter_Kind {Base,String,Ranged};
enum class Camera_Effect_Kind {Base,Shake,Spiral};
void** Parameter_Table(Parameter_Kind) noexcept;
void** Camera_Effect_Table(Camera_Effect_Kind) noexcept;
void** Parameter_Vector_Table(bool references) noexcept;
void** Camera_Tracker_Table() noexcept;
void Install_Reference_Base(void*) noexcept;
void Destroy_Parameter_Vector_Base(void*);
void* Parameter_At(void*,std::int32_t);
// Native immutable text; original addresses identify the shared literal aliases.
const char* Camera_Parameter_Literal(std::uintptr_t);
}
