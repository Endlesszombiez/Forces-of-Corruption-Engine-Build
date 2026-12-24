#pragma once
#include "camera_geometry.hpp"
#include "polygon_geometry.hpp"
namespace engine::graphics {
void* Copy_Camera_State(void*,const void*);
bool Fit_Camera_To_Box(void*,const float*,const void*,const void*,std::uint8_t);
Polygon_List& Camera_Fit_Workspace() noexcept;
void Destroy_Camera_Fit_Workspace() noexcept;
}
