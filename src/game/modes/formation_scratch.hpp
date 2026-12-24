#pragma once
#include "game/anim/animation_bits.hpp"
#include "game/statics/msvc_stl.hpp"
#include <type_traits>

namespace engine::modes {
// Each placement owns the scratch buffers until all members have been placed.
// A nested placement must not invalidate the outer member positions.
template<class Point>
struct Formation_Points {
    static_assert(std::is_trivially_destructible_v<Point> && sizeof(Point)==12);
    game_stl::Vector<Point> Values{};
    Formation_Points()=default;
    Formation_Points(const Formation_Points&)=delete;
    ~Formation_Points() {if(Values.First)game_stl::Free_Storage(&Values);}
};
struct Formation_Flags {
    AnimationBits Values{};
    Formation_Flags()=default;
    Formation_Flags(const Formation_Flags&)=delete;
    ~Formation_Flags() {clear_animation_auxiliary_storage(&Values);}
};

// Delay ordering compares every member at the same path sample (0x140b2f0e8).
class Formation_Sample {
    inline static thread_local std::uint32_t index=0;
    std::uint32_t previous=index;
public:
    explicit Formation_Sample(std::uint32_t sample) {index=sample;}
    Formation_Sample(const Formation_Sample&)=delete;
    Formation_Sample& operator=(const Formation_Sample&)=delete;
    ~Formation_Sample() {index=previous;}
    static std::uint32_t Index() noexcept {return index;}
};

// The existing pointer sort accepts a plain callback. Restore its projection
// when a nested placement ends, and keep simultaneous callers independent.
struct Formation_Projection {
    inline static thread_local const Formation_Projection* Current=nullptr;
    const Formation_Projection* Previous=Current;
    float X,Y,Z,AxisX,AxisY;
    Formation_Projection(float x,float y,float z,const float* direction)
        :X(x),Y(y),Z(z),AxisX(direction[0]),AxisY(direction[1]) {Current=this;}
    Formation_Projection(const Formation_Projection&)=delete;
    ~Formation_Projection() {Current=Previous;}
    static bool Greater(const void* first,const void* second);
};
}
