#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
// Shared TreeCullClass query ABI. The complete owner is 0x38 bytes; these
// first three words are also used by the scene query adapters.
struct Cull_Query_Entry {
 void* System;void* Object;Cull_Query_Entry* Object_Next;Cull_Query_Entry* Query_Next;
 void* Node;std::uint32_t Index;float Bounds[6];std::uint32_t Padding;
};
struct Cull_Query_Node {
 float Bounds[6];game_stl::Vector<Cull_Query_Entry*> Entries;
 Cull_Query_Node* Left;Cull_Query_Node* Right;Cull_Query_Node* Parent;
 std::uint16_t Embedded;std::uint8_t Padding[6];
};
struct Cull_Query_Owner {void* Table;Cull_Query_Entry* Results;Cull_Query_Node* Root;};
struct Cull_Query_Statistics {
 std::uint32_t Entries,Ray_Queries,Frustum_Queries,Box_Queries,Changes,Rebuilds;
 std::int32_t Maximum_Depth;
};
static_assert(sizeof(Cull_Query_Entry)==0x48&&offsetof(Cull_Query_Entry,Bounds)==0x2c);
static_assert(sizeof(Cull_Query_Node)==0x50&&offsetof(Cull_Query_Node,Embedded)==0x48);
std::uint32_t& Spatial_Prefetch_Mode() noexcept;
void Prefetch_Spatial_NTA(const void*) noexcept;
void Prefetch_Spatial_T0(const void*) noexcept;
Cull_Query_Statistics& Cull_Statistics() noexcept;
void Collect_Cull_Frustum(void*,const void*,std::uint32_t,void*,std::uint8_t);
void Collect_Cull_Ray(void*,const float*,void*);
void Build_Cull_Frustum_Chain(void*,const void*);
void Build_Cull_Ray_Chain(void*,const void*);
class Segment_Box_Test;
namespace rays { class Ray; }
void Build_Projectile_Chain(void*,const Segment_Box_Test&,const rays::Ray&);
void Append_Cull_Ray_Objects(void*,const void*,void*);
void Classify_Cull_Frustum(void*,const void*,void*,void*);
void Classify_Cull_Owner_Frustum(void*,const void*,void*,void*);
std::uintptr_t Queue_Cull_Frustum_Objects(void*,void*,const void*,void*);
std::uint32_t Intersect_Cull_Ray_Objects(void*,void*,void*);
}
