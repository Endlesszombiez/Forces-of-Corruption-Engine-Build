#pragma once
#include "renderable.hpp"
#include "renderable_mesh_type.hpp"
#include "mesh_support.hpp"
#include "mesh_queries.hpp"
#include <string>
namespace engine::graphics {
const Renderable_Type* Mesh_Renderable_Type() noexcept;
class Renderable_Mesh final:public Renderable {
public:
 Renderable_Mesh();
 Renderable_Mesh(const Renderable_Mesh&);
 Renderable_Mesh& operator=(const Renderable_Mesh&)=delete;
 ~Renderable_Mesh() override=default;
 void Destroy() override;
 const Renderable_Type* Runtime_Type() const noexcept override;
 void* Clone() override;
 const char* Name() const noexcept override;
 void Queue(void*) override;
 float Local_Bounds(float*) override;
 std::uint32_t Intersect(void*) override;
 void Set_Render_Flag(std::uint8_t) override;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 std::string Mesh_Name;
 Mesh_Submeshes Submeshes;
 float Centre[3]{},Half_Extent[3]{1,1,1};
 std::int32_t First_Bone=0,LOD=-1;
};
static_assert(sizeof(Renderable_Mesh)==0x120&&offsetof(Renderable_Mesh,Mesh_Name)==0xc8&&offsetof(Renderable_Mesh,Submeshes)==0xe8&&offsetof(Renderable_Mesh,Centre)==0x100&&offsetof(Renderable_Mesh,First_Bone)==0x118);
void Aggregate_Renderable_Mesh_Bounds(void*);
std::uintptr_t Append_Renderable_Submesh(Renderable_Mesh&,RefCountClass*,RefCountClass*);
void* Construct_Renderable_Mesh(void*);
void* Copy_Renderable_Mesh(void*,const void*);
void* Destroy_Renderable_Mesh(void*);
void* Delete_Renderable_Mesh(void*,std::uint32_t);
class Hierarchy_Model;
bool Queue_Published_Mesh(Renderable_Mesh&,void*,Hierarchy_Model&,unsigned);
void Queue_Renderable_Mesh(void*,void*);
std::uint32_t Intersect_Renderable_Mesh(void*,void*);
void Set_Renderable_Mesh_Mode(void*,std::uint8_t);
}
