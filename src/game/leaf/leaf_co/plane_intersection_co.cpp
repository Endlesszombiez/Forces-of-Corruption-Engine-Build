#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstdint>
namespace leaf {
// Original name unknown. This is an infinite line intersection; no fraction
// range clamp. COMISD/JB rejects unordered magnitudes along with parallel lines.
bool Intersect_Plane_Line_CO(const float* plane,const float* start,const float* end,float* result,float* fraction) {
    const float numerator=((plane[3]*plane[1]-start[1])*plane[1]+(plane[3]*plane[0]-start[0])*plane[0])+(plane[3]*plane[2]-start[2])*plane[2];
    const float denominator=((end[1]-start[1])*plane[1]+(end[0]-start[0])*plane[0])+(end[2]-start[2])*plane[2];
    const double magnitude=std::bit_cast<double>(std::bit_cast<std::uint64_t>(static_cast<double>(denominator)) & std::uint64_t{0x7fffffffffffffffULL});
    if (!(magnitude>=static_cast<double>(0.0001f))) {
        if (result) {result[0]=0.0f;result[1]=0.0f;result[2]=0.0f;}
        if (fraction) *fraction=0.0f;
        return false;
    }
    const float t=numerator/denominator;
    if (result) {
        const float z=(end[2]-start[2])*t+start[2];
        const float y=(end[1]-start[1])*t+start[1];
        const float x=(end[0]-start[0])*t+start[0];
        result[2]=z;result[1]=y;result[0]=x;
    }
    if (fraction) *fraction=t;
    return true;
}
REIMPL_REPLACE(0x140233de0, Intersect_Plane_Line_CO);
}
