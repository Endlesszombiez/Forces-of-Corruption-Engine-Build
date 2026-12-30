#pragma once
#include "game/render/effect_globals.hpp"
namespace engine::graphics {
enum class Primitive_Effect : unsigned {
 Opaque,Additive,Alpha,Modulate,Depth_Sprite_Additive,Depth_Sprite_Alpha,
 Depth_Sprite_Modulate,Stencil_Darken,Stencil_Darken_To_Alpha,Stencil_Darken_Blur,
 Diffuse_Alpha,Heat,Particle_Bump_Alpha,Decal_Bump_Alpha,Alpha_Scanlines,Global,
 Bloom,Scene_Heat,Motion_Blur,Count
};
const char* Primitive_Effect_Name(Primitive_Effect) noexcept;
const char* Phase_Effect_Name(unsigned) noexcept;
alD3dEffect* Get_Primitive_Effect(Primitive_Effect) noexcept;
void* Primitive_Effect_Storage(Primitive_Effect) noexcept;
template<class T,Primitive_Effect Kind> T* Primitive_Effect_Field() noexcept {
 static_assert(sizeof(T)==sizeof(void*));return static_cast<T*>(Primitive_Effect_Storage(Kind));
}
void* Phase_Effect_Storage() noexcept;
template<class T> T** Phase_Effects() noexcept {return static_cast<T**>(Phase_Effect_Storage());}
game_stl::Vector<void*>& Primitive_Render_Queue() noexcept;
template<class T> game_stl::Vector<T>* Primitive_Queue() noexcept {
 static_assert(sizeof(T)==sizeof(void*));return reinterpret_cast<game_stl::Vector<T>*>(&Primitive_Render_Queue());
}
// Shader primitives default enabled, matching the original initialized byte.
// Quality remains explicit while the shared legacy settings owner is reviewed.
bool& Primitive_Shaders_Enabled() noexcept;
bool Primitive_Mode_Available(std::uint32_t kind,int quality);
namespace programs { class Draw; }
std::uintptr_t Begin_Primitive_Mode(std::uint32_t kind,std::int32_t alternate,std::int32_t cull,int quality,programs::Draw* program=nullptr);
std::uintptr_t End_Primitive_Mode(std::uint32_t kind,int quality,programs::Draw* program=nullptr);
// Borrowed factory results are retained once per slot, including duplicate phases.
using Primitive_Effect_Factory=HRESULT(*)(const char*,void*,alD3dEffect**);
class Texture_Cache;
HRESULT Bind_Effect_Texture_Annotations(alD3dEffect&,Texture_Cache*) noexcept;
HRESULT Initialize_Primitive_Effects(Primitive_Effect_Factory,void*,Texture_Cache*) noexcept;
HRESULT Initialize_Primitive_Effects(const Effect_Load_Options&,bool may_load,Texture_Cache*) noexcept;
void Release_Primitive_Effect(Primitive_Effect) noexcept;
void Release_Phase_Effects() noexcept;
void Release_Primitive_Effects() noexcept;
void Clear_Primitive_Render_Queue() noexcept;
std::uintptr_t Update_Primitive_Postprocess(float delta);
std::uintptr_t Set_Primitive_Motion_Blur(float blend,float radial);
}
