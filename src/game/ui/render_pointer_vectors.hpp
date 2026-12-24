#pragma once
#include "game/io/dynamic_vector.hpp"
namespace engine::ui {
void Install_Render_Pointer_Vector(void*) noexcept;
void Destroy_Render_Pointer_Vector(void*);
void* Delete_Render_Pointer_Vector(void*,std::uint32_t);
DynamicVectorClass<void*>& Point_Label_Vector();
DynamicVectorClass<void*>& Timed_Text_Vector();
void Destroy_Point_Label_Storage();
void Destroy_Timed_Text_Storage();
}

namespace engine::ui {
// Mutable owner for original DynamicVectorClass at0x140a12160 (marker rectangles).
DynamicVectorClass<void*>& Minimap_Marker_Vector();
void Destroy_Minimap_Marker_Storage();
}
