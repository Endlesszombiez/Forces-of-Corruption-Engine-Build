#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Terrain_Query_Node {
 std::int32_t Height_Index,X,Y;float Box[4],Plane[3],Split;std::uint32_t Reserved;
 Terrain_Query_Node* Left;Terrain_Query_Node* Right;
};
// The first word is a node count, not a virtual function table.
struct Terrain_Query_Tree {std::uint32_t Count,Reserved;Terrain_Query_Node* Root;};
static_assert(sizeof(Terrain_Query_Node)==0x40&&offsetof(Terrain_Query_Node,Left)==0x30);
static_assert(sizeof(Terrain_Query_Tree)==0x10&&offsetof(Terrain_Query_Tree,Root)==8);
void* Initialize_Terrain_Tree(void*) noexcept;
void* Construct_Terrain_Tree_Node(void*,const std::int32_t*);
void Number_Terrain_Tree_Nodes(void*,std::uint32_t*) noexcept;
void* Delete_Terrain_Tree_Node(void*,std::uint32_t) noexcept;
void Clear_Terrain_Tree_Children(void*) noexcept;
void Destroy_Terrain_Tree_Root(void*) noexcept;
std::uint32_t Build_Terrain_Tree(void*,std::int32_t,std::int32_t,float);
}
