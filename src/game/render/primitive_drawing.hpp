#pragma once
#include "game/render/dynamic_buffers.hpp"
namespace engine::graphics {
std::uint8_t Draw_Vertex_Buffer(Dynamic_Vertex_Buffer& buffer,std::int32_t topology,
    std::uint8_t consume,std::uint32_t stride);
bool Draw_Indexed_Vertex_Buffer(Dynamic_Vertex_Buffer& buffer,std::int32_t topology,
    IDirect3DIndexBuffer9* indices,std::uint32_t primitive_count,std::uint8_t consume,
    std::uint32_t stride);
}
