#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Project_Position_CB(void* self, const float* input, float* output); // 0x14012efa0
void* Heightmap_Cell_At_Position_CB(void* self, const float* position); // 0x140133b10
float Heightmap_Height_Clamped_CB(void* self, std::int32_t x, std::int32_t y); // 0x140135920
void Make_Perspective_Matrix_CB(float* matrix, float fov, float aspect, float near_z, float far_z); // 0x140232220
void Make_Orthographic_Matrix_CB(float* matrix, float left, float right, float bottom, float top, float near_z, float far_z); // 0x140232370
void Pause_Streams_Nested_CB(void* self); // 0x14022c7b0
void Add_Unique_Pointer_1c0_CB(void* self, void* value); // 0x14027f7c0
std::uint32_t Resolve_Changed_Name_CB(void* self, const std::string* name); // 0x1402c11a0
void Select_Camera_Limits_CB(void* self, std::uint8_t custom, std::uint8_t reset); // 0x1402cee30
void Set_Component_Progress_CB(void* self, float progress); // 0x140351a90
void Set_Id_Membership_CB(void* self, std::uint8_t add, std::int32_t id); // 0x140387d40
void* Assign_Wide_Record_CB(void* destination, const void* source); // 0x14007b720
}
