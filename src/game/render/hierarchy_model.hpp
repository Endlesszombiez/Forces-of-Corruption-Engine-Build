#pragma once
#include "renderable.hpp"
#include "particle_constants.hpp"
#include "game/anim/skeleton.hpp"
#include <string>
class ChunkReaderClass;
namespace engine::graphics {
struct Hierarchy_Attachment {std::int32_t Bone;std::uint32_t Reserved=0;Renderable* Object;};
static_assert(sizeof(Hierarchy_Attachment)==0x10);
struct Hierarchy_Settings {std::uint8_t Local_Lights=1,LOD_Enabled=1;float Mesh_Detail=1;};
Hierarchy_Settings& Hierarchy_Options() noexcept;
void Set_Hierarchy_Local_Lights(std::uint8_t) noexcept;
std::uint8_t Get_Hierarchy_Local_Lights() noexcept;
const Renderable_Type* Light_Renderable_Type() noexcept;
class Hierarchy_Model final:public Renderable {
public:
 Hierarchy_Model();
 Hierarchy_Model(const Hierarchy_Model&);
 Hierarchy_Model& operator=(const Hierarchy_Model&)=delete;
 ~Hierarchy_Model() override;
 void Release_Owned();
 void Destroy() override;
 const Renderable_Type* Runtime_Type() const noexcept override;
 void* Clone() override;
 const char* Name() const noexcept override;
 void Queue(void*) override;
 float Local_Bounds(float*) override;
 std::uintptr_t Set_Transform(const float*) override;
 void Attach_Scene(void*) override;
 void Detach_Scene(void*) override;
 void Update_Parent() override;
 std::uint32_t Intersect(void*) override;
 void Set_Render_Flag(std::uint8_t) override;
 void Add_Child(Renderable*,std::int32_t);
 bool Remove_Child(Renderable*);
 void Refresh_Bounds();
 void Update_Visibility(std::uint8_t force=0);
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 std::string Model_Name;
 animation::Skeleton* Skeleton=nullptr;
 game_stl::Vector<Hierarchy_Attachment> Children{};
 Renderable_Bounds Bounds{{0,0,0},{1,1,1}},Marked_Bounds{{0,0,0},{1,1,1}};
 std::uint32_t Padding138=0;
 float Color[4]{1,1,1,1};std::uint32_t Padding14c=0;
 void (*Before_Render)(void*,void*,std::uintptr_t,std::uintptr_t)=nullptr;
 float Explicit_Min[3]{},Explicit_Max[3]{};
 std::uint32_t Mode=0,Padding174=0;
 RefCountClass* ClipA=nullptr;float FrameA=0;std::uint32_t Padding184=0;
 RefCountClass* ClipB=nullptr;float FrameB=0,Blend=0;
 std::uint8_t LOD_Enabled=1,Padding199[3]{};
 float Screen_Coverage=1,LOD_Scale=1,Last_LOD=-1;
 std::int32_t Last_Variant=-2;std::uint32_t Padding1ac=0;
 Particle_Reference_List Passes;
};
static_assert(sizeof(Hierarchy_Model)==0x1f8);
static_assert(offsetof(Hierarchy_Model,Model_Name)==0xc8&&offsetof(Hierarchy_Model,Skeleton)==0xe8&&offsetof(Hierarchy_Model,Children)==0xf0);
static_assert(offsetof(Hierarchy_Model,Bounds)==0x108&&offsetof(Hierarchy_Model,Color)==0x13c&&offsetof(Hierarchy_Model,Before_Render)==0x150);
static_assert(offsetof(Hierarchy_Model,Mode)==0x170&&offsetof(Hierarchy_Model,ClipA)==0x178&&offsetof(Hierarchy_Model,ClipB)==0x188);
static_assert(offsetof(Hierarchy_Model,Screen_Coverage)==0x19c&&offsetof(Hierarchy_Model,Passes)==0x1b0);
void* Construct_Hierarchy(void*);
void* Copy_Hierarchy(void*,const void*);
void* Destroy_Hierarchy(void*);
void* Delete_Hierarchy(void*,std::uint32_t);
void Queue_Hierarchy(void*,void*,std::uintptr_t=0,std::uintptr_t=0);
std::uint32_t Orient_Hierarchy_Bone(void*,std::int32_t,void*);
void Update_Hierarchy_Billboards(void*,void*);
std::uint32_t Update_Hierarchy_Visibility(void*,std::uint8_t);
std::uintptr_t Refresh_Hierarchy_Bounds(void*);
std::uint32_t Intersect_Hierarchy(void*,void*);
// Context skeleton is borrowed: a hierarchy owns a separate instance. On failure
// the target and context references are preserved. Reader is inside 0x600.
using Hierarchy_Resolver=Renderable*(*)(void*,const char*);
HRESULT Load_Hierarchy(Hierarchy_Model&,ChunkReaderClass&,const void*,Hierarchy_Resolver=nullptr,void* resolver_context=nullptr) noexcept;
bool Load_Hierarchy_Entry(void*,ChunkReaderClass*,const void*);
}
