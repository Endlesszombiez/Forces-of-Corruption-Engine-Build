#pragma once
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
namespace engine::modes {
struct Space_Entry_Ship {void* Object;std::int32_t Anchor;std::uint32_t Padding;};
struct Space_Entry_Formation_State {
    DynamicVectorClass<void*> Anchors{};
    DynamicVectorClass<Space_Entry_Ship> Ships{};
    DynamicVectorClass<void*> Categories[6]{};
    std::uint8_t Changed=0;
};
static_assert(sizeof(Space_Entry_Ship)==0x10);
static_assert(offsetof(Space_Entry_Formation_State,Ships)==0x18);
static_assert(offsetof(Space_Entry_Formation_State,Categories)==0x30);
static_assert(offsetof(Space_Entry_Formation_State,Changed)==0xc0);
Space_Entry_Formation_State* Space_Entry_Formations();
void Shutdown_Space_Entry_Formations();
void Install_Space_Entry_Pair_Table(void* vector);
}
