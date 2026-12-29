#pragma once
#include "frustum_test.hpp"
#include <cmath>
#include <algorithm>

namespace engine::graphics::visibility {
// Perspective planes are rebuilt from corners, so even a pure translation
// can change the last bits of their normals. Bound each coefficient, not
// just the eye distance. These widths affect hit rate only. Outside this
// range the next view takes the ordinary traversal.
struct Plane_Range {
    float low[6][4],high[6][4];
    bool valid;
    void Set(const Camera_Frustum& base) noexcept {
        valid=true;
        for (unsigned i=0;i<6;++i) for (unsigned j=0;j<4;++j) {
            const auto x=base.Planes[i][j];
            if (!(std::fabs(x)<1.e12f)) { valid=false; return; }
            const float width=j==3 ? 32.f : .00025f;
            low[i][j]=x-width;
            high[i][j]=x+width;
        }
    }
    bool Contains(const void* raw) const noexcept {
        if (!valid || !raw) return false;
        float values[6][4];
        std::memcpy(values,static_cast<const std::byte*>(raw)+offsetof(Camera_Frustum,Planes),sizeof values);
        for (unsigned i=0;i<6;++i) for (unsigned j=0;j<4;++j)
            if (!(low[i][j]<=values[i][j] && values[i][j]<=high[i][j])) return false;
        return true;
    }

    // The near and far corner products are monotone on each half of
    // the coefficient interval. Include zero when its sign can switch.
    // Use the same rounded products, sum order and comparisons as the
    // engine. Only a single outcome for every relevant test is reusable.
    bool Stable(const float* box,unsigned input,unsigned output,unsigned state,bool node) const noexcept {
        if (!valid) return false;
        float left[3],right[3];
        for (unsigned j=0;j<3;++j) {
            if (!(std::fabs(box[j])<1.e12f && box[j+3]>=0 && box[j+3]<1.e12f)) return false;
            left[j]=box[j]-box[j+3];
            right[j]=box[j]+box[j+3];
        }
        for (unsigned i=0;i<6;++i) {
            const unsigned bit=1u<<i;
            if (input&bit) continue;
            float near_low[3],near_high[3],far_low[3],far_high[3];
            for (unsigned j=0;j<3;++j) {
                const auto a=low[i][j],b=high[i][j];
                const auto n0=a*(a<0 ? right[j] : left[j]),n1=b*(b<0 ? right[j] : left[j]);
                const auto f0=a*(a<0 ? left[j] : right[j]),f1=b*(b<0 ? left[j] : right[j]);
                near_low[j]=(std::min)(n0,n1);
                near_high[j]=(std::max)(n0,n1);
                far_low[j]=(std::min)(f0,f1);
                far_high[j]=(std::max)(f0,f1);
                if (a<=0 && b>=0) {
                    near_low[j]=(std::min)(near_low[j],0.f);
                    near_high[j]=(std::max)(near_high[j],0.f);
                    far_low[j]=(std::min)(far_low[j],0.f);
                    far_high[j]=(std::max)(far_high[j],0.f);
                }
            }
            auto sum=[](const float* x) { return (x[0]+x[1])+x[2]; };
            if (state==1) {
                if (sum(near_low)-high[i][3]>1.e-5f) return true;
                continue;
            }
            if (sum(near_high)-low[i][3]>1.e-5f) return false;
            if (!node) continue; // entries never propagate the mask
            if (output&bit) {
                if (!(sum(far_high)-low[i][3]<-1.e-5f)) return false;
            } else if (sum(far_low)-high[i][3]<-1.e-5f) return false;
        }
        return state!=1;
    }
};
}
