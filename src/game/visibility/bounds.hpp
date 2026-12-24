#pragma once
#include "game/io/dynamic_vector.hpp"
namespace engine::visibility {
struct Bounds_Point {float X,Y,Z;};
static_assert(sizeof(Bounds_Point)==12);
DynamicVectorClass<Bounds_Point>& Bounds_Scratch();
void Release_Bounds_Scratch();
}
