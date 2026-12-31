#pragma once
#include <cmath>

namespace engine::graphics::shadow_bounds {
// Six support values in world coordinates. Preserve the clipping sentinels,
// comparison direction and floating point operation order of the native box.
struct Limits {
    float low[3]{1.e18f,1.e18f,1.e18f}, high[3]{-1.e18f,-1.e18f,-1.e18f};

    void Add(const float* center,const float* extent) noexcept {
        for (unsigned i=0;i<3;++i) {
            const float x=center[i]-extent[i], y=center[i]+extent[i];
            low[i]=x<low[i] ? x : low[i];
            high[i]=y>high[i] ? y : high[i];
        }
    }
    void Write(float* center,float* extent) const noexcept {
        center[0]=(low[0]+high[0])*.5f;
        extent[0]=std::fabs(high[0]-low[0]);
        center[2]=(high[2]+low[2])*.5f;
        center[1]=(low[1]+high[1])*.5f;
        extent[1]=std::fabs(high[1]-low[1]);
        extent[0]*=.5f;
        extent[2]=std::fabs(high[2]-low[2]);
        extent[2]*=.5f;
        extent[1]*=.5f;
    }
    // Remember only faces missed at the cut. Reusing the whole previous
    // box would prevent a moving current face from receding. Always learn
    // from unmodified observations, never from the prediction.
    Limits Missing(const Limits& prefix) const noexcept {
        Limits extra;
        for (unsigned i=0;i<3;++i) {
            if (low[i]<prefix.low[i]) extra.low[i]=low[i];
            if (high[i]>prefix.high[i]) extra.high[i]=high[i];
        }
        return extra;
    }
    Limits Predict(const Limits& extra) const noexcept {
        auto guess=*this;
        for (unsigned i=0;i<3;++i) {
            if (extra.low[i]<low[i]) guess.low[i]=extra.low[i];
            if (extra.high[i]>high[i]) guess.high[i]=extra.high[i];
        }
        return guess;
    }
};

// ACT-only scope for one collection. Sample typed arguments while the
// submitter owns them. Unknown tasks are deliberately omitted here. The
// final native traversal still includes them and vetoes any bad prediction.
class Collection {
    inline static thread_local Collection* active=nullptr;
    Collection* outer=active;
    const void* context;
    Limits observed;
    bool populated=false,split=false;
public:
    explicit Collection(const void* owner) noexcept : context(owner) { active=this; }
    Collection(const Collection&)=delete;
    Collection& operator=(const Collection&)=delete;
    ~Collection() { active=outer; }
    static void Submit(const void* owner,const float* center,const float* extent) noexcept {
        auto* scope=active;
        if (scope && owner && scope->context==owner) {
            scope->observed.Add(center,extent);
            scope->populated=true;
        }
    }
    bool Cut(Limits& prefix,bool keep_suffix=false) noexcept {
        if (!context || split || !populated) return false;
        prefix=observed;
        if (!keep_suffix) context=nullptr;
        else {
            observed={};
            populated=false;
            split=true;
        }
        return true;
    }
    bool Close(Limits& prefix) noexcept {
        if (!context || !split) return false;
        context=nullptr;
        if (!populated) return false;
        prefix=prefix.Predict(observed);
        return true;
    }
};
}
