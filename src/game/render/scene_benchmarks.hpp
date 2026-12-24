#pragma once
#include "benchmark_providers.hpp"
#include "benchmark_timing.hpp"
#include "simple_scene.hpp"
#include <array>
namespace engine::graphics {
struct Scene_Benchmark_Options {Scene_Frame_Options Scene;Benchmark_Frame_Options Frame;};
using Scene_Benchmark_Measure=std::uint32_t(*)(void*,void*,void*,std::int32_t);
using Scene_Benchmark_Measure_Precise=double(*)(void*,void*,void*,std::int32_t);
struct Scene_Benchmark_Services {Simple_Scene_Frame Render;Scene_Benchmark_Measure Measure;Scene_Benchmark_Measure_Precise Precise=nullptr;};
Camera_Geometry Make_Scene_Benchmark_Camera(bool vertex);
// Complete recovered workloads:150 quads at levels0..3;10000 triangles x25
// layers at levels0..1. Returned native millisecond samples explain each rate;
// zero samples preserve the corresponding caller output, including sub-ms work.
std::array<std::uint32_t,4> Measure_Fill_Rates(double*,alD3dEffectInstance&,void* texture,const Scene_Benchmark_Options&);
std::array<std::uint32_t,2> Benchmark_Render_Effects(double*,alD3dEffectInstance&,void* texture,const Scene_Benchmark_Options&);
// Legacy adapters pass the existing actual frame/measurement services so their
// quality remains sampled at the recovered boundaries. An optional precise
// service computes rates from fractional milliseconds; returned integer samples
// remain truncated diagnostics and can be zero for successful sub-ms work. Provider is retained for
// the run;unretained factory outputs are consumed and released on every exit.
std::array<std::uint32_t,4> Measure_Fill_Rates_With_Services(double*,Renderable_Mesh*,const Scene_Benchmark_Services&);
std::array<std::uint32_t,2> Benchmark_Render_Effects_With_Services(double*,Renderable_Mesh*,const Scene_Benchmark_Services&);
}
