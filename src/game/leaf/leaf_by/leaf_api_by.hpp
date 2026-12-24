#pragma once
#include <cstdint>
namespace leaf {
void* Create_Texture2D_For_Format_BY(std::int32_t width, std::uint32_t height, const void* pixels, std::uint32_t format); // 0x14013e1b0
void Rebuild_Terrain_Normal_Indices_BY(void* self, std::int32_t x_begin, std::int32_t x_end, std::int32_t y_begin, std::int32_t y_end); // 0x140137bf0
char* Normalize_Asset_Basename_BY(char* destination, const char* path); // 0x140143740
void Rebuild_Spline_Segments_BY(void* self); // 0x14015b020
bool Get_Render_Property_BY(const void* self, std::int32_t property, void* output); // 0x140161560
void Set_Box_From_Corners_BY(float* box, const float* first, const float* second); // 0x14016f660
void Camera_Point_On_Near_Plane_BY(const void* self, const float* screen, float* world); // 0x140170630
void* Lock_Vertex_Stream36_BY(void* self, std::int32_t count); // 0x140185400
void* Lock_Vertex_Stream24_BY(void* self, std::int32_t count); // 0x1401854d0
std::uint32_t Append_Raw_Array_Element_BY(void* self, std::uintptr_t value); // 0x1401a82e0
bool Assign_Mutable_Wide_Buffer_BY(void* self, const wchar_t* text); // 0x1401d28e0
bool Intersect_Ray_Box_BY(const float* ray, const float* box, void* result); // 0x14020c6d0
}
