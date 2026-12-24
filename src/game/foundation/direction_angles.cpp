#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
namespace leaf {
namespace {
struct PointBV{float X,Y,Z;};
float Negate(float v){return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v)^0x80000000u);}
}
void* Direction_To_Euler_BV(void* result,const void* from,const void* to) {
    auto* out=static_cast<PointBV*>(result);const auto* a=static_cast<const PointBV*>(from);const auto* b=static_cast<const PointBV*>(to);
    // Constants360,180 and pi are original immutable rdata floats.
    const float radians_to_degrees=360.0f/(3.1415927410125732421875f*2.0f);
    if(a->X==b->X && a->Y==b->Y)out->Z=0.0f;
    else{out->Z=std::atan2(b->Y-a->Y,b->X-a->X)*radians_to_degrees;if(out->Z<0.0f)out->Z+=360.0f;}
    float pitch=0.0f;
    // The original compares Z and X here, deliberately not Y.
    if(a->Z!=b->Z || a->X!=b->X){
        const float dy=b->Y-a->Y,dx=b->X-a->X;
        const float distance=foundation::Square_Root(dy*dy+dx*dx);
        pitch=Negate(std::atan2(b->Z-a->Z,distance)*radians_to_degrees);
    }
    out->Y=pitch;out->X=0.0f;return result;
}
REIMPL_REPLACE(0x14020acd0,Direction_To_Euler_BV);
}
