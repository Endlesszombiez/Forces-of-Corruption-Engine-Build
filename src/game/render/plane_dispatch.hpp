#pragma once
#include "renderable.hpp"
namespace engine::graphics {
const Renderable_Type* Plane_Type() noexcept;
const char* Plane_Name() noexcept;
void** Plane_Table();
void** Plane_Member_Table();
void** Plane_Cull_Table();
void Install_Plane_Tables(void*) noexcept;
}
