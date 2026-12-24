#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
struct Planning_Node {Planning_Node* Next;Planning_Node* Previous;void* Object;std::int32_t State;std::uint32_t Padding;};
struct Planning_Map {float Load;std::uint32_t Padding;Planning_Node* Head;std::uint64_t Size;game_stl::Vector<Planning_Node*> Buckets;std::uint64_t Mask,Count;};
struct Planning_System {std::uint8_t Base[0x38];void* Current_List;std::uint8_t Initialized,Padding[7];Planning_Map Objects;};
static_assert(sizeof(Planning_Node)==0x20 && sizeof(Planning_Map)==0x40 && offsetof(Planning_Map,Head)==8 && offsetof(Planning_Map,Buckets)==0x18);
static_assert(sizeof(Planning_System)==0x88 && offsetof(Planning_System,Current_List)==0x38 && offsetof(Planning_System,Initialized)==0x40 && offsetof(Planning_System,Objects)==0x48);
void* Construct_Planning_System(void*,void*);
void* Delete_Planning_System(void*,unsigned);
}
