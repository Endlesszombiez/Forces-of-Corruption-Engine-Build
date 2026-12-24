#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
game_stl::Vector<std::uint32_t>& Owner_Unit_Ids_Scratch();
void Clear_Owner_Unit_Ids_Scratch();
struct Group_Pair_Record {std::uint64_t A,B;};
static_assert(sizeof(Group_Pair_Record)==16);
game_stl::Vector<Group_Pair_Record>& Matching_Group_Pairs_Scratch();
void Clear_Matching_Group_Pairs_Scratch();
struct Group_Object_Record {void* Object;std::uint32_t Group,Padding;};
struct Group_Visited_Bits {game_stl::Vector<std::uint32_t> Words;std::uint64_t Count;};
static_assert(sizeof(Group_Object_Record)==16);
static_assert(offsetof(Group_Visited_Bits,Count)==0x18);
game_stl::Vector<Group_Object_Record>& Group_Objects_Scratch();
game_stl::Vector<Group_Object_Record>& Key_Groups_Scratch();
Group_Visited_Bits& Group_Visited_Scratch();
void Clear_Group_Objects_Scratch();
void Clear_Key_Groups_Scratch();
void Clear_Group_Visited_Scratch();
}
