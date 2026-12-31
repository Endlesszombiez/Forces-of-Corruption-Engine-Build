#pragma once
#include "game/anim/billboard_math.hpp"
#include <cstring>

namespace engine::graphics::sky_facing {
// Kind 6 projects the principal light onto the plane normal to the
// camera-facing axis. Kind 7 is relative to the eye. Both preserve the
// original third column's length. Only numbers travel on the draw tape.
struct Source {
    unsigned kind;
    float axis[3],origin[3],offset;
    void Base(const float* basis,const float* parent) noexcept {
        for (unsigned i=0;i<3;++i) {
            axis[i]=basis[i*4+2];
            origin[i]=kind==6 ? parent[i*4+3] : 0.f;
        }
    }
};
struct Recipe : Source {
    float view[12],light[3];
    bool Expand(float* out) const noexcept {
        using namespace engine::animation::billboard;
        if ((kind!=6 && kind!=7) || !std::isfinite(offset)) return false;
        for (unsigned i=0;i<3;++i) {
            out[i*4+2]=axis[i];
            out[i*4+3]=kind==6 ? origin[i] : light[i]*offset+view[i*4+3];
        }
        Toward(out,view);
        if (kind==6) {
            float a[3]={light[0],light[1],light[2]},b[3]={out[1],out[5],out[9]};
            Normalize(a);
            const float scale=Normalize(b)*offset;
            const float dot=(a[0]*b[0]+a[1]*b[1])+a[2]*b[2];
            for (unsigned i=0;i<3;++i) out[i*4+3]=scale*(a[i]-b[i]*dot)+origin[i];
        }
        for (unsigned i=0;i<12;++i) if (!std::isfinite(out[i])) return false;
        return true;
    }
};
// Kept on the application thread for this publication only. The native
// orientation step preserves the *length* of its previous third column.
// On a repeat, rounding that column again can change the next scale.
// Retain only a column computed from a previously verified recipe, never
// copy a display transform back into the simulation's pose publication.
struct Continuation {
    float axis[3]{};
    bool available=false;
    enum Match { Different, Original, Repeated };
    Match Resolve(Recipe& recipe,const float* expected) noexcept {
        float result[12];
        auto matches=[&] {
            return recipe.Expand(result) && !std::memcmp(result,expected,sizeof result);
        };
        auto match=Original;
        if (!matches()) {
            if (!available) return Different;
            std::memcpy(recipe.axis,axis,sizeof axis);
            if (!matches()) return Different;
            match=Repeated;
        }
        for (unsigned i=0;i<3;++i) axis[i]=result[i*4+2];
        available=true;
        return match;
    }
};
}
