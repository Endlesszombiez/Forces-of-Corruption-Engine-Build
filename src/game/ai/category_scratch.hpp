#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::ai {
// Shared process scratch; independent lazy owners retain construction chronology.
struct Category_Visited_Bits {
    std::uint32_t* First;
    std::uint32_t* Last;
    std::uint32_t* End;
    std::uint64_t Size;
};
static_assert(sizeof(Category_Visited_Bits)==0x20);
static_assert(offsetof(Category_Visited_Bits,Size)==0x18);
game_stl::Vector<float>* Category_Modifiers();
Category_Visited_Bits* Category_Visited();
void Destroy_Category_Modifiers();
void Destroy_Category_Visited();
// Recovered mask records retain sign-extended bit31 and a separate float weight.
struct Category_Weighted_Mask { std::int64_t Mask;float Weight;std::uint32_t Padding; };
static_assert(sizeof(Category_Weighted_Mask)==0x10);
static_assert(offsetof(Category_Weighted_Mask,Weight)==8);
game_stl::Vector<Category_Weighted_Mask>* Weighted_Masks();
void Destroy_Weighted_Masks();
game_stl::Vector<void*>* Production_Types();
void Destroy_Production_Types();
}
