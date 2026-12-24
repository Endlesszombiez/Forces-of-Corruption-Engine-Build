#pragma once
#include "camera_geometry.hpp"
#include "frame_begin.hpp"
#include <cstdint>
namespace engine::graphics {
class Texture_Cache;
struct Primitive_Fill_Result {
 double Rate;
 std::uint32_t Milliseconds,Priority_Before,Priority_During;
 bool Priority_Request_Applied;
};
Camera_Geometry Make_Primitive_Fill_Camera();
// Recovered wrapping32 pixel product and float millisecond scaling. A zero
// measured interval retains IEEE division behavior,including infinity/NaN.
double Primitive_Fill_Rate(std::uint32_t width,std::uint32_t height,std::uint32_t milliseconds) noexcept;
// Full600quad frame,5 warmup and5 post frames. Native Win32 priority is requested
// after warmup and restored on success or exception. Uses the recovered missing
// texture request and actual texture cache fallback. Frame services must reject
// before beginning a scene when they throw or return false.
Primitive_Fill_Result Benchmark_Primitive_Fill_Rate(Texture_Cache&,Frame_Start_Policy,Frame_Start_Recovery);
Primitive_Fill_Result Benchmark_Primitive_Fill_Rate_With_Frame(Texture_Cache&,bool(*begin)());
}
