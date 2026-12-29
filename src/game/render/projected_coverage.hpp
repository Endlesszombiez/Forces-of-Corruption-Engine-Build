#pragma once
#include "camera_geometry.hpp"
#include <xmmintrin.h>

namespace engine::graphics {
// Each lane projects one of the four samples of a renderable's extent.
// Match Project_Position_CB's order of operations and exact division.
// The unused clip-space depth never feeds LOD selection.
inline float Projected_Coverage(const Camera_Geometry& camera, float cx,float cy,float cz,
                                float ex,float ey,float ez,float scale,bool z_first) noexcept {
    const auto x=_mm_setr_ps(cx,ex+cx,cx,cx);
    const auto y=_mm_setr_ps(cy,cy,ey+cy,cy);
    const auto z=_mm_setr_ps(cz,cz,cz,ez+cz);
    const auto row=[](const float* m,__m128 a,__m128 b,__m128 c) noexcept {
        const auto left=_mm_add_ps(_mm_mul_ps(b,_mm_set1_ps(m[1])),_mm_mul_ps(a,_mm_set1_ps(m[0])));
        const auto right=_mm_add_ps(_mm_mul_ps(c,_mm_set1_ps(m[2])),_mm_set1_ps(m[3]));
        return _mm_add_ps(left,right);
    };
    const auto vx=row(camera.Inverse,x,y,z);
    const auto vy=row(camera.Inverse+4,x,y,z);
    const auto vz=row(camera.Inverse+8,x,y,z);
    const auto w=row(camera.Projection+12,vx,vy,vz);
    const auto inv=_mm_div_ps(_mm_set1_ps(1),w);
    const auto squared=[&](const float* m) noexcept {
        const auto projected=_mm_mul_ps(row(m,vx,vy,vz),inv);
        const auto delta=_mm_sub_ps(_mm_shuffle_ps(projected,projected,0),projected);
        return _mm_mul_ps(delta,delta);
    };
    const auto area=_mm_add_ps(squared(camera.Projection),squared(camera.Projection+4));
    const auto right=_mm_shuffle_ps(area,area,0x55);
    const auto up=_mm_shuffle_ps(area,area,0xaa);
    const auto forward=_mm_shuffle_ps(area,area,0xff);
    // PD and ACQ differ in their first two MAXSS operands on unordered inputs.
    const auto best=z_first ? _mm_max_ss(forward,up) : _mm_max_ss(up,forward);
    const float result=_mm_cvtss_f32(_mm_max_ss(best,right))*scale;
    if (!(result>=0)) return 0;
    return result<1 ? result : 1;
}
}
