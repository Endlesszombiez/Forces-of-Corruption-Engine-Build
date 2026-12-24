#pragma once
#include <cstdint>
namespace engine::graphics {
struct Particle_Point {float X,Y,Z;};
// Owned atlas offsets recovered from a125e0/a125f8.
const float* Particle_Triangle_UVs() noexcept;
const float* Particle_Quad_UVs() noexcept;
// Raw override byte initially1, recovered from the executable data image.
std::uint8_t* Particle_Override_Field() noexcept;
std::uint8_t* Particle_Submission_Mode_Field() noexcept;
float* Particle_Detail_Field() noexcept;
void Initialize_Particle_Geometry();
const void* Particle_Base_Triangle() noexcept;
const void* Particle_Base_Quad() noexcept;
const void* Particle_Rotated_Triangles();
const void* Particle_Rotated_Quads();
const void* Particle_Colors();
template<class T> const T* Base_Triangle() noexcept {return static_cast<const T*>(Particle_Base_Triangle());}
template<class T> const T* Base_Quad() noexcept {return static_cast<const T*>(Particle_Base_Quad());}
template<class T> const T* Rotated_Triangles(){return static_cast<const T*>(Particle_Rotated_Triangles());}
template<class T> const T* Rotated_Quads(){return static_cast<const T*>(Particle_Rotated_Quads());}
template<class T> const T* Particle_Color_Table(){return static_cast<const T*>(Particle_Colors());}
}
