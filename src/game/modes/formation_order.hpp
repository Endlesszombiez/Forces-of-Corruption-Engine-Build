#pragma once
#include "game/statics/msvc_stl.hpp"

namespace engine::modes {
// Both group arrangers use the same callback sort with no context parameter.
struct Formation_Order {
    inline static thread_local const Formation_Order* Current=nullptr;
    const Formation_Order* Previous=Current;
    struct Point {float X,Y,Z;};
    Point Average{},Origin{},Direction{};
    Formation_Order() {Current=this;}
    Formation_Order(const Formation_Order&)=delete;
    ~Formation_Order() {Current=Previous;}
    float Project(const float* p) const {
        return ((p[0]-Origin.X)*Direction.X+(p[1]-Origin.Y)*Direction.Y)+(p[2]-Origin.Z)*Direction.Z;
    }
};
template<class Group>
struct Formation_Selection : Formation_Order {
    game_stl::Vector<Group*> Groups{};
    ~Formation_Selection() {if(Groups.First)game_stl::Free_Storage(&Groups);}
};
}
