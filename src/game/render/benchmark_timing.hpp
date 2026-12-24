#pragma once
#include "frame_begin.hpp"
#include <cstdint>
namespace engine::graphics {
class Renderable_Mesh;
struct Benchmark_Frame_Options {int Water_Level;Frame_Start_Policy Policy;Frame_Start_Recovery Recovery;};
// Synchronize real GPU event queries before/after one full scene frame. Returns
// the unsigned32 WinMM millisecond interval, including zero for sub-ms work.
// No technique at the exact requested level, no event-query support, or rejected
// frame start returns zero without rendering. Device/query errors propagate.
std::uint32_t Measure_Render_Effect(void* scene,void* camera,Renderable_Mesh&,int index,const Benchmark_Frame_Options&);
// Fractional milliseconds for automatic hardware selection on fast GPUs.
// Keeps zero for rejected/unsupported work; does not invent a minimum sample.
double Measure_Render_Effect_Milliseconds_With_Frame(void* scene,void* camera,Renderable_Mesh&,int index,int water_level,bool(*begin)());
// Legacy frame-start policy remains explicit; scene owns its actual render
// policy. Both paths use native queries, scene end and frame-time completion.
std::uint32_t Measure_Render_Effect_With_Frame(void* scene,void* camera,Renderable_Mesh&,int index,int water_level,bool(*begin)());
}
