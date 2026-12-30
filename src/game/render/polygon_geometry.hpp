#pragma once
#include "shadow_fit.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace engine::graphics {
struct Polygon_Record {game_stl::Vector<Polygon_Point> Points,Auxiliary;};
using Polygon_List=game_stl::Vector<Polygon_Record>;
static_assert(sizeof(Polygon_Point)==12&&sizeof(Polygon_Record)==0x30);
void Resize_Polygons(void*,std::uint64_t);
void Destroy_Polygons(void*) noexcept;
void Clip_Polygon(void*,const float*);
void Clip_Polygons_To_Frustum(void*,const void*);
void Polygon_Bounds(void*,float*,float*);
void Transform_Polygon_Bounds(void*,const float*,float*,float*);
void Build_Fitting_Polygons(void*,const void*,const void*);
// Owned fit storage has no heap-backed vectors. Only Copy allocates, on ACT.
void Build_Shadow_Quads(Shadow_Polygons&,const float* box,const float* height) noexcept;
void Clip_Shadow_Quads(Shadow_Polygons&,const void* frustum) noexcept;
void Copy_Shadow_Quads(Polygon_List&,const Shadow_Polygons&);
void Build_Frustum_Faces(void*,const void*);
void Destroy_Clip_Workspace() noexcept;
void Draw_Polygon_Outlines(void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t);
void Draw_And_Clear_Cull_Boxes(void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t);
// Explicit ownership for temporary ABI vectors; records themselves have no
// implicit destructor because they are also stored in recovered containers.
struct Owned_Polygons {Polygon_List Values{};~Owned_Polygons(){Destroy_Polygons(&Values);}Owned_Polygons()=default;Owned_Polygons(const Owned_Polygons&)=delete;};
}
