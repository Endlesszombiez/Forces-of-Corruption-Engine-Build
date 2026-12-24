#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstdint>
namespace leaf {
// Original name unknown. A difference of exactly180 uses the wrap path.
float Interpolate_Wrapped_Angle_CM(float first, float second, float fraction) {
    const float difference=first-second;
    const float magnitude=static_cast<float>(std::bit_cast<double>(std::bit_cast<std::uint64_t>(static_cast<double>(difference)) & std::uint64_t{0x7fffffffffffffffULL}));
    if (!(180.0f>magnitude)) { // .rdata1408524f8.
        const float original_second=second;
        if (first>second) second+=360.0f;
        if (original_second>first) first+=360.0f;
    }
    return Wrap_Degrees_To_0_360((second-first)*fraction+first);
}
REIMPL_REPLACE(0x14063efd0, Interpolate_Wrapped_Angle_CM);
// Original name unknown. Both inputs are normalized in place before output
// initialization; these writes and reloads also preserve overlapping buffers.
float* Interpolate_Wrapped_Angles_CM(float* result, float* first, float* second, float fraction) {
    first[0]=Wrap_Degrees_To_0_360(first[0]);
    first[1]=Wrap_Degrees_To_0_360(first[1]);
    first[2]=Wrap_Degrees_To_0_360(first[2]);
    second[0]=Wrap_Degrees_To_0_360(second[0]);
    second[1]=Wrap_Degrees_To_0_360(second[1]);
    const float last=Wrap_Degrees_To_0_360(second[2]);
    const float second_x=second[0];
    second[2]=last;
    const float first_x=first[0];
    result[0]=0.0f;
    result[1]=0.0f;
    result[2]=0.0f;
    const float x=Interpolate_Wrapped_Angle_CM(first_x,second_x,fraction);
    const float second_y=second[1];
    result[0]=x;
    const float y=Interpolate_Wrapped_Angle_CM(first[1],second_y,fraction);
    const float second_z=second[2];
    result[1]=y;
    result[2]=Interpolate_Wrapped_Angle_CM(first[2],second_z,fraction);
    return result;
}
REIMPL_REPLACE(0x14063ea50, Interpolate_Wrapped_Angles_CM);
}
