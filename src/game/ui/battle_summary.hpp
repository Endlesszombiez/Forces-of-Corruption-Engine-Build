#pragma once
#include <cstdint>
#include "game/statics/msvc_stl.hpp"
namespace engine::modes {struct Vote_Resources;}
namespace engine::ui {
struct Battle_Summary_Tree {
    void* Head=nullptr;
    std::uint64_t Size=0;
    Battle_Summary_Tree();
    ~Battle_Summary_Tree();
    Battle_Summary_Tree(const Battle_Summary_Tree&)=delete;
};
struct Battle_Summary_State {
    Battle_Summary_Tree Trees[2];
    std::int32_t Offset[2]{},Limit[2]{};
    game_stl::Vector<std::int32_t> Invaders{};
    void* Target=nullptr; // Borrowed live planet/fleet target.
    std::uint8_t Invade=0;
    ~Battle_Summary_State(){game_stl::Free_Storage(&Invaders);}
};
Battle_Summary_State& Battle_Summary_Lists();
engine::modes::Vote_Resources* Battle_Result_Votes();
}
