#pragma once
namespace engine::graphics {
struct Renderable_Type;
const Renderable_Type* Mesh_Renderable_Type() noexcept;
// Legacy recovered field views share the same owned runtime type identity.
template<class T> T* Mesh_Type() noexcept{return reinterpret_cast<T*>(const_cast<Renderable_Type*>(Mesh_Renderable_Type()));}
}
