#include "category_scratch.hpp"
#include "core/hook.hpp"
namespace engine::ai {
namespace {
void Free_Modifiers(game_stl::Vector<float>& value) {
    if(value.First) game_stl::Free_Storage(&value);
}
void Free_Visited(Category_Visited_Bits& value) {
    if(!value.First) return;
    game_stl::Vector<std::uint32_t> words{value.First,value.Last,value.End};
    game_stl::Free_Storage(&words);
    value.First=words.First;value.Last=words.Last;value.End=words.End;
    // The recovered vector destructor leaves the separate bit count untouched.
}
void Free_Masks(game_stl::Vector<Category_Weighted_Mask>& value) {
    if(value.First) game_stl::Free_Storage(&value);
}
void Free_Production_Types(game_stl::Vector<void*>& value) {
    if(value.First) game_stl::Free_Storage(&value);
}
struct Production_Type_Owner {
    game_stl::Vector<void*> Value{};
    ~Production_Type_Owner() { Free_Production_Types(Value); }
};
Production_Type_Owner& Production() { static Production_Type_Owner owner;return owner; }
struct Mask_Owner {
    game_stl::Vector<Category_Weighted_Mask> Value{};
    ~Mask_Owner() { Free_Masks(Value); }
};
Mask_Owner& Masks() { static Mask_Owner owner;return owner; }
struct Modifier_Owner {
    game_stl::Vector<float> Value{};
    ~Modifier_Owner() { Free_Modifiers(Value); }
};
struct Visited_Owner {
    Category_Visited_Bits Value{};
    ~Visited_Owner() { Free_Visited(Value); }
};
Modifier_Owner& Modifiers() { static Modifier_Owner owner;return owner; }
Visited_Owner& Visited() { static Visited_Owner owner;return owner; }
}
game_stl::Vector<float>* Category_Modifiers() { return &Modifiers().Value; }
Category_Visited_Bits* Category_Visited() { return &Visited().Value; }
void Destroy_Category_Modifiers() { Free_Modifiers(Modifiers().Value); }
void Destroy_Category_Visited() { Free_Visited(Visited().Value); }
game_stl::Vector<Category_Weighted_Mask>* Weighted_Masks() { return &Masks().Value; }
void Destroy_Weighted_Masks() { Free_Masks(Masks().Value); }
game_stl::Vector<void*>* Production_Types() { return &Production().Value; }
void Destroy_Production_Types() { Free_Production_Types(Production().Value); }
}
REIMPL_REPLACE(0x1407f9520,engine::ai::Destroy_Category_Modifiers);
REIMPL_REPLACE(0x1407f9440,engine::ai::Destroy_Category_Visited);
REIMPL_REPLACE(0x1407f0350,engine::ai::Destroy_Weighted_Masks);
REIMPL_REPLACE(0x1407f94b0,engine::ai::Destroy_Production_Types);
