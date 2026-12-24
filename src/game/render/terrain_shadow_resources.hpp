#pragma once
#include "multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
#include <cstddef>
class RefCountClass;
namespace engine::graphics {
class Terrain_Shadow_Blob;
struct Shadow_Resource { RefCountClass* Texture; std::int32_t Kind; std::uint32_t Padding; RefCountClass* Shader; };
static_assert(sizeof(Shadow_Resource)==24);
// Nonowning frame membership. Terrain's reference vector owns shadow objects.
class Shadow_Batch_List {
public:
 Shadow_Batch_List() noexcept;
 virtual ~Shadow_Batch_List();
 Shadow_Batch_List(const Shadow_Batch_List&)=delete;
 Shadow_Batch_List& operator=(const Shadow_Batch_List&)=delete;
 void Clear() noexcept;
 void Transfer(Shadow_Batch_List&) noexcept;
 MultiLinkedListNode Sentinel;
 std::uint32_t Count=0,Growth=1;
 std::int32_t Cache=-999;
 std::uint32_t Padding=0;
 void* Cached_Node=nullptr;
};
struct Shadow_Batch {
 std::uint32_t Key=0;
 std::int32_t Vertex_Count=0,Index_Count=0,Vertex_Buffer=-1,Vertex_Start=-1,Index_Buffer=-1,Index_Start=-1;
 std::uint32_t Padding=0;
 Shadow_Batch_List Members;
 game_stl::Vector<void*> Items{};
 ~Shadow_Batch();
};
static_assert(sizeof(Shadow_Batch_List)==0x48&&sizeof(Shadow_Batch)==0x80);
static_assert(offsetof(Shadow_Batch,Vertex_Count)==4&&offsetof(Shadow_Batch,Index_Count)==8);
static_assert(offsetof(Shadow_Batch,Vertex_Buffer)==0xc&&offsetof(Shadow_Batch,Vertex_Start)==0x10);
static_assert(offsetof(Shadow_Batch,Index_Buffer)==0x14&&offsetof(Shadow_Batch,Index_Start)==0x18);
static_assert(offsetof(Shadow_Batch,Members)==0x20&&offsetof(Shadow_Batch,Items)==0x68);
void* Shadow_Resources() noexcept;
Shadow_Resource* Shadow_Resource_At(void*,std::int32_t) noexcept;
std::int32_t Append_Shadow_Resource(void*,void*,std::int32_t,void*);
void Clear_Shadow_Resources(void*);
void Destroy_Shadow_Resources(void*);
std::int32_t Initialize_Shadow_Resources(void*);
void Reset_Shadow_Resources(void*);
void Add_Shadow_Batch(std::uint32_t);
void Clear_Shadow_Batches() noexcept;
void Destroy_Shadow_Batches() noexcept;
template<class T> T* Shadow_Batch_Data() noexcept;
void* Shadow_Batch_Data_Field() noexcept;
template<class T> T* Shadow_Batch_Data() noexcept {return static_cast<T*>(Shadow_Batch_Data_Field());}
std::int32_t* Shadow_Batch_Count_Field() noexcept;
// Called while the native primitive ranges are locked. Buffer identifiers are
// supplied by Commit_Primitive_Buffer_Ranges; quality is explicit until the
// shared current/pending graphics settings owner is reviewed.
void Append_Terrain_Shadow_Geometry(void*,void**,std::uint16_t**,std::uint32_t*,int quality);
bool Shadow_Batches_Require_Quality() noexcept;
void Fill_Terrain_Shadow_Batches(std::int32_t vertex_buffer,std::int32_t index_buffer,int quality);
struct Camera_Geometry;
bool Shadow_Draws_Require_Quality() noexcept;
// Applies the original near/far bias while drawing selected blobs and meshes.
// Restores the caller/applied camera on every exit. Retires counts/buffer IDs
// only after the complete draw succeeds; failed GPU work needs a target rebuild.
void Draw_Terrain_Shadow_Batches(Camera_Geometry& camera,int quality);
// Borrowed terrain-owned shadow references and auxiliary mesh records.
struct Shadow_Extra {std::int32_t Resource;std::uint32_t Padding;void* Mesh;};
struct Shadow_Collection_Source {
 std::byte Prefix[0x148];Terrain_Shadow_Blob** Shadows;std::int32_t Count;std::uint32_t Capacity;
 game_stl::Vector<Shadow_Extra> Extras;
};
static_assert(sizeof(Shadow_Extra)==16&&offsetof(Shadow_Collection_Source,Shadows)==0x148&&offsetof(Shadow_Collection_Source,Extras)==0x158);
std::uint8_t Terrain_Patch_Visibility(void* renderer,std::int32_t x,std::int32_t y) noexcept;
bool Terrain_Shadow_Visible(void* shadow,const Camera_Geometry& camera);
void Accumulate_Shadow_Geometry_Counts(void* shadow,std::int32_t* vertices,std::int32_t* indices,int quality) noexcept;
bool Shadow_Source_Requires_Quality(void* owner) noexcept;
// Build a complete frame selection before publishing memberships/counts. Failure
// preserves the previous selection, draw metadata and caller's accumulated totals.
void Collect_Terrain_Shadow_Batches(void* owner,const Camera_Geometry& camera,std::int32_t* totals,int quality);
void Set_Shadow_Source(void*,void*);
void Attach_Terrain_Shadow(void*,void*);
std::uintptr_t Detach_Terrain_Shadow(void*,void*);
}
