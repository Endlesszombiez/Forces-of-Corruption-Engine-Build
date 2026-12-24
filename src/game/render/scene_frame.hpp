#pragma once
#include "terrain_submission.hpp"
#include "camera_geometry.hpp"
#include <cstdint>
namespace engine::graphics {
struct Scene_Frame_Options {int Shader_Level;Terrain_Submission_Options Terrain;float Debug_Height=1500;};
// Legacy policy boundaries are explicit: quality is sampled after queued
// geometry preparation; terrain uses its live recovered virtual submit entry.
struct Scene_Frame_Services {int (*Shader_Level)();void (*Submit_Terrain)(void*,void*);float Debug_Height;};
float& Scene_Debug_Camera_Height() noexcept;
void Build_Scene_Debug_Camera(Camera_Geometry&,const Camera_Geometry&,float);
void Accumulate_Queued_Task_Bounds(void*,float*);
void Set_Render_Context_Flags(void*,std::uint32_t);
std::uintptr_t Drain_Scene_Pending(void*);
void Render_Simple_Scene(void*,std::uint32_t,const Scene_Frame_Options&);
void Render_Simple_Scene_With_Services(void*,std::uint32_t,const Scene_Frame_Services&);
// As recovered, Debug_Camera with Submit==false has unwritten bounds. That
// historical undefined path is preserved, not assigned an invented box.
// Camera/light/terrain, tasks and scene callbacks must remain live for the frame.
}
