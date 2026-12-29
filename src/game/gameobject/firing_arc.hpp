#pragma once
#include <cmath>
#include <array>

namespace engine::targeting {
// Conservative classification for ordinary half-degree arcs. Keep authored
// fractional limits, non-finite inputs and the narrow boundary band on the
// exact Euler path. That path also defines the coincident-axis conventions.
enum class Arc { Outside, Inside, Uncertain };
inline Arc Classify(float along, float squared, float limit) noexcept {
    if (!(squared>=1.e-20f && squared<=1.e30f && limit>=0 && limit<=180))
        return Arc::Uncertain;
    const auto half_units=limit*2;
    const auto index=static_cast<unsigned>(half_units);
    if (half_units!=float(index)) return Arc::Uncertain;
    static const auto cosine=[] {
        std::array<float,361> result{};
        for (unsigned i=0;i<=360;++i)
            result[i]=float(std::cos(double(i)*0.00872664625997164788));
        return result;
    }();
    const float axis=along/std::sqrt(squared);
    const float gap=axis-cosine[index];
    if (gap>0.00002f) return Arc::Inside;
    if (gap< -0.00002f) return Arc::Outside;
    return Arc::Uncertain;
}
inline Arc Test_Arc(const float* local,bool bone,float yaw,float pitch) noexcept {
    const auto x=local[0], y=local[1], z=local[2];
    const float planar=y*y+x*x;
    // Bone weapons measure yaw around -Y. Ordinary weapons use +X.
    const auto horizontal=Classify(bone ? -y : x,planar,yaw);
    if (bone || horizontal!=Arc::Inside) return horizontal;
    if (pitch>=90.001f) return Arc::Inside;
    return Classify(std::sqrt(planar),planar+z*z,pitch);
}
}
