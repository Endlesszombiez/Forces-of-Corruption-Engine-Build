#pragma once
#include "camera_geometry.hpp"
#include <cstdint>
namespace engine::graphics {
struct Camera_Object {void** Vtable;std::uint32_t References;std::uint8_t Padding[4];float Transform[12];Camera_Geometry* State;};
static_assert(sizeof(Camera_Object)==0x48 && offsetof(Camera_Object,State)==0x40);
void* Construct_Camera_Object(void*);
void* Destroy_Camera_Object(void*) noexcept;
void* Delete_Camera_Object(void*,std::uint32_t) noexcept;
}
