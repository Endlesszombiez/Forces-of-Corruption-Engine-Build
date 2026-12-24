#pragma once
#include "game/net/packet_pool.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// Refcounted 3D alDrawPrimitive, distinct from the 2D UI Draw_Primitive queue.
struct Draw_Primitive_3D {
    void** Table;
    std::uint32_t References, Padding;
    void** MembershipTable;
    MultiLinkedListNode* Chain;
    std::uint32_t Vertices;
    std::uint8_t Removed;
    std::uint8_t Tail[3];
};
static_assert(sizeof(Draw_Primitive_3D)==0x28);
static_assert(offsetof(Draw_Primitive_3D,MembershipTable)==0x10);
static_assert(offsetof(Draw_Primitive_3D,Chain)==0x18);
static_assert(offsetof(Draw_Primitive_3D,Vertices)==0x20);
static_assert(offsetof(Draw_Primitive_3D,Removed)==0x24);
net::MembershipListLayout& Draw_Primitive_Registry();
std::uint32_t& Draw_Primitive_Vertex_Total() noexcept;
void* Construct_Draw_Primitive_3D(void* self,std::uint32_t vertices);
void Destroy_Draw_Primitive_3D(void* self);
void* Delete_Draw_Primitive_3D(void* self,std::uint32_t flags);
void* Delete_Draw_Primitive_Membership(void* self,std::uint32_t flags);
void Destroy_Draw_Primitive_Registry();
}
