#pragma once
#include "mesh_object.hpp"
#include <span>
namespace engine::graphics {
struct Mesh_Triangle {std::uint32_t Index[3];};
// Child nodes are adjacent; leaf Count/Index address the triangle-word list.
// Bounds are quantized relative to the decoded parent, in ten-byte records.
struct Quantized_Mesh_Node {std::uint8_t Minimum[3],Maximum[3];std::uint16_t Count,Index;};
static_assert(sizeof(Quantized_Mesh_Node)==10);
void Build_Mesh_Collision(Mesh_Collision_Data&,std::span<const Mesh_Point>,std::span<const Mesh_Triangle>);
void Build_Mesh_Collision_Entry(void*,void* triangles,void* vertices);
void Build_Mesh_Bounds(void*);
}
