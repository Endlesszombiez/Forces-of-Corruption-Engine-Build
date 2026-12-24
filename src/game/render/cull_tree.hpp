#pragma once
#include "cull_queries.hpp"
#include <cstdio>
namespace engine::graphics {
struct Cull_Tree: Cull_Query_Owner {
 std::uint32_t Count;std::int32_t Depth;std::uint8_t Dirty,Padding21[3];
 std::uint32_t Relocations;float Threshold,Time;std::uint8_t Diagnostics,Padding31[7];
 Cull_Tree();~Cull_Tree() noexcept(false);
 Cull_Tree(const Cull_Tree&)=delete;Cull_Tree& operator=(const Cull_Tree&)=delete;
};
static_assert(sizeof(Cull_Tree)==0x38&&offsetof(Cull_Tree,Count)==0x18&&offsetof(Cull_Tree,Diagnostics)==0x30);
game_stl::Vector<Cull_Tree*>& Cull_Tree_Registry() noexcept;
void Destroy_Cull_Tree_Registry();int Register_Cull_Tree_Registry_Exit();
void** Cull_Tree_Table();void** Cull_System_Table();
void* Construct_Cull_Tree(void*);void Destroy_Cull_Tree(void*);
void* Delete_Cull_Tree(void*,std::uint32_t);void* Delete_Cull_System(void*,std::uint32_t);
void* Initialize_Cull_Node_Bank(void*);void* Delete_Cull_Node_Bank(void*,std::uint32_t);
void Clear_Cull_Tree(void*);void Add_Cull_Object(void*,void*);void Remove_Cull_Object(void*,void*);
void Relocate_Cull_Entry(void*,void*,const void*);void Remove_Cull_Node_Entry(void*,void*);
void Insert_Cull_Node_Entry(void*,void*);void Flatten_Cull_Tree(void*);
void* Find_Cull_Node(void*,const void*);void Scale_Cull_Node_Bounds(void*,float);
std::uint32_t Classify_Cull_Box(const void*,const void*);void Union_Cull_Box(void*,const void*);
void Partition_Cull_Entries(void*,std::int32_t,void*,void*);
std::int32_t Split_Cull_Tree(void*,void*,std::int32_t);
void Rebuild_Cull_Tree(void*);void Refresh_Cull_Trees(float);
// The native diagnostic writer is functional. The full legacy build installs
// its existing log adapter, preserving its global gates/path/format behavior.
using Cull_Bounds_Reporter=void(*)(const Cull_Query_Node*,const Cull_Query_Entry*);
Cull_Bounds_Reporter& Cull_Bounds_Reporter_Storage() noexcept;
std::FILE*& Cull_Bounds_Log() noexcept;
}
