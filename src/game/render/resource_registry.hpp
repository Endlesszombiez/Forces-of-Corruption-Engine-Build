#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// The recovered resource subobject is shared by targets, depth buffers and effects.
// This ABI table also accepts their existing derived resource tables. The owner
// does not own resources; every resource must unlink before its storage is freed.
struct Resource_Node;
struct Resource_Methods {
    void* (*Delete)(void*,std::uint64_t);
    std::uint8_t (*Check)(void*);
    bool (*Restore)(void*);
};
struct Resource_Node {
    const Resource_Methods* Methods;
    Resource_Node* Next;
    Resource_Node* Previous;
};
static_assert(sizeof(Resource_Node)==0x18);
static_assert(offsetof(Resource_Node,Next)==8);
static_assert(offsetof(Resource_Node,Previous)==0x10);
static_assert(offsetof(Resource_Methods,Restore)==0x10);
Resource_Node** Resource_Head_Storage() noexcept;
// As in the recovered destruction path, resets the base table and retains the
// removed node's links. Call exactly once for each linked lifetime.
void Unlink_Resource(void* self);
}
namespace leaf {
void* Construct_D3dResource_Linked(void* self);
void* alD3dResource_Delete_LP(void* self,std::uint64_t flags);
std::uint32_t Check_All_D3d_Resources_MM();
std::uint32_t Restore_D3d_Resources_ML();
}
