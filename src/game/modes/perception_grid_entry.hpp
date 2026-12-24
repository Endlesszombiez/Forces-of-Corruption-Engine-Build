#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/render/multi_linked_list_member.hpp"
namespace engine::modes {
struct Perception_Entry_Table {void* (*Delete)(void*,std::uint32_t);};
struct Perception_Pair {float X,Y;};
struct Perception_Triple {float X,Y,Z;};
// Borrowed object and membership links; five owned, exact-capacity player arrays.
struct Perception_Entry {
    const Perception_Entry_Table* Table;
    MultiLinkedListNode* Chain;
    void* Object;
    std::int32_t Index;
    float Radius;
    Perception_Pair Position;
    Perception_Triple Rotation;
    float Scale;
    std::int32_t State;
    std::uint32_t Padding3c;
    game_stl::Vector<float> Radii;
    game_stl::Vector<Perception_Pair> Positions;
    game_stl::Vector<Perception_Triple> Rotations;
    game_stl::Vector<float> Scales;
    game_stl::Vector<std::int32_t> States;
};
static_assert(sizeof(Perception_Entry)==0xb8);
static_assert(offsetof(Perception_Entry,Radii)==0x40);
static_assert(offsetof(Perception_Entry,Positions)==0x58);
static_assert(offsetof(Perception_Entry,Rotations)==0x70);
static_assert(offsetof(Perception_Entry,Scales)==0x88);
static_assert(offsetof(Perception_Entry,States)==0xa0);
void* Delete_Perception_Entry(void*,std::uint32_t);
}
