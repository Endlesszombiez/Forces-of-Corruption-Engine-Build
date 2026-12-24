#pragma once
#include <cstdint>
struct IDirect3DIndexBuffer9;
namespace engine::graphics {
// Borrowed pool ranges: offsets are absolute buffer positions and are retained
// after drawing. Quad ranges without explicit indices use owned quad storage.
std::uintptr_t Draw_Pooled_Primitive_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,unsigned mode,int alternate,int cull,int quality,bool* submitted=nullptr);
std::uintptr_t Draw_Pooled_Effect_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,void* effect);
// Wide pool uses36-byte lit vertices and fixed-function lighting. Set record=false
// only for legacy callers whose outer wrapper already recorded the draw.
std::uintptr_t Draw_Pooled_Lit_Primitive_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,unsigned mode,int alternate,int cull,int quality,bool record=true);
std::uintptr_t Draw_Pooled_Lit_Effect_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,void* effect);
struct Dynamic_Vertex_Buffer;
struct Dynamic_Index_Buffer;
using Quad_Index_Source=IDirect3DIndexBuffer9*(*)();
// Supply quad indices explicitly until shared fullscreen-resource lifetime is native.
std::uintptr_t Draw_Stream_Passes(std::int32_t topology,void* effect,
    IDirect3DIndexBuffer9* quad_indices=nullptr,Quad_Index_Source quad_source=nullptr);
bool Lock_Stream_Vertices(std::int32_t count,std::uint64_t* output);
std::uint8_t Draw_Stream(std::int32_t topology,void* effect,
    IDirect3DIndexBuffer9* quad_indices=nullptr,Quad_Index_Source quad_source=nullptr);
bool Draw_Indexed_Stream_Range(Dynamic_Vertex_Buffer& vertices,std::int32_t topology,
    Dynamic_Index_Buffer& indices,std::uint8_t consume);
}
