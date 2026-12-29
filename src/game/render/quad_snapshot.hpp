#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace engine::graphics::effects {
using Id=std::uint64_t;
struct Point {
    float xyz[3];
    bool operator==(const Point&) const = default;
    bool Blend(float* current,float fraction) const noexcept {
        if (!(fraction>=0 && fraction<1)) return false;
        const auto dx=current[0]-xyz[0],dy=current[1]-xyz[1],dz=current[2]-xyz[2];
        const auto d=dx*dx+dy*dy+dz*dz;
        if (!(d>0 && d<=4096)) return false;
        current[0]=xyz[0]+dx*fraction;
        current[1]=xyz[1]+dy*fraction;
        current[2]=xyz[2]+dz*fraction;
        return true;
    }
};

// A quad occupies the same number of bytes before and after expansion.
// The owner fills the staging range in sort order. The consumer reads the
// frozen range and writes only the native discard/no-overwrite mapping.
struct Vertex {
    float position[3];
    std::uint32_t color;
    float u,v;
};
struct Quad {
    Id identity;
    Point previous,current;
    float corners[4][3];
    std::uint32_t color;
    float u,v,scale;

    bool Expand(float alpha,void* destination) const noexcept {
        auto center=current;
        const bool moved=identity && previous.Blend(center.xyz,alpha);
        Vertex vertices[4];
        for (unsigned j=0;j<4;++j) {
            auto& out=vertices[j];
            for (unsigned k=0;k<3;++k) out.position[k]=center.xyz[k]+corners[j][k];
            out.color=color;
            out.u=j<2 ? u : u+scale;
            out.v=j==0 || j==3 ? v+scale : v;
        }
        std::memcpy(destination,vertices,sizeof vertices);
        return moved;
    }
};
static_assert(sizeof(Vertex)==24 && sizeof(Quad)==4*sizeof(Vertex));

// One emitter's authored curves, frozen in the mapping before publication.
// columns==0 selects the fully resolved Quad format for legacy materials.
struct Style {
    float frames[32];
    std::uint8_t colors[4][32];
    float tint[4];
    int columns;
};
struct Billboard {
    Id identity;
    Point previous,current;
    float axes[4][3];
    float size,age;
    std::int8_t delta[4];
    std::uint32_t direction;

    Quad Sample(const Style& style) const noexcept {
        // Match the native sampler's special first interval and endpoint
        // clamps, including CVTTSS2SI for nonfinite authored values.
        auto truncate=[](float x) { return _mm_cvttss_si32(_mm_set_ss(x)); };
        const auto whole=truncate(age);
        auto sample=[&](const auto* values) -> float {
            if (whole<=0) return float(values[0]);
            if (whole>=31) return float(values[31]);
            const float part=age-float(whole);
            return (1.f-part)*float(values[whole])+part*float(values[whole+1]);
        };
        Quad q;
        q.identity=identity;
        q.previous=previous;
        q.current=current;
        for (unsigned j=0;j<4;++j)
            for (unsigned k=0;k<3;++k) q.corners[j][k]=axes[j][k]*size;
        unsigned channels[4];
        for (unsigned i=0;i<4;++i) {
            const auto adjusted=(truncate(sample(style.colors[i]))&255)+delta[i];
            const auto value=adjusted<0 ? 0 : adjusted>255 ? 255 : adjusted;
            channels[i]=unsigned(truncate(float(value)*style.tint[i]))&255;
        }
        q.color=(channels[3]<<24) | (direction ? direction&0xffffffu :
            (channels[0]<<16)|(channels[1]<<8)|channels[2]);
        const auto frame=truncate(sample(style.frames));
        const auto row=frame/style.columns;
        q.scale=1.f/float(style.columns);
        q.u=float(frame-row*style.columns)*q.scale;
        q.v=float(row)*q.scale;
        return q;
    }
};
static_assert(sizeof(Billboard)==sizeof(Quad));
static_assert(sizeof(Style)==276);

struct Run {
    unsigned begin,end;
    float alpha;
    Id epoch;
    Style style;
};
struct Ranges {
    static constexpr unsigned limit=128;
    Run runs[limit];
    unsigned count=0;

    bool Add(unsigned offset,unsigned quads,unsigned bytes,float alpha,Id epoch,const Style* style=nullptr) noexcept {
        if (style && style->columns<=0) return false;
        if (!epoch || !quads || offset>bytes || quads>(bytes-offset)/sizeof(Quad)) return false;
        const auto end=offset+unsigned(sizeof(Quad))*quads;
        if (count) {
            auto& last=runs[count-1];
            if (offset<last.end) return false;
            if (offset==last.end && last.alpha==alpha && last.epoch==epoch &&
                (style ? !std::memcmp(&last.style,style,sizeof(Style)) : !last.style.columns)) {
                last.end=end;
                return true;
            }
        }
        if (count==limit) return false;
        runs[count++]={offset,end,alpha,epoch,style ? *style : Style{}};
        return true;
    }
};
struct Expanded {
    unsigned quads=0,moved=0,billboards=0;
};
inline Expanded Expand(void* target,const void* source,unsigned bytes,const Run* runs,unsigned count) noexcept {
    auto* out=static_cast<std::byte*>(target);
    auto* in=static_cast<const std::byte*>(source);
    Expanded result;
    unsigned cursor=0;
    for (unsigned i=0;i<count;++i) {
        const auto& run=runs[i];
        if (cursor<run.begin) std::memcpy(out+cursor,in+cursor,run.begin-cursor);
        for (cursor=run.begin;cursor<run.end;cursor+=sizeof(Quad)) {
            Quad input;
            if (run.style.columns) {
                Billboard frozen;
                std::memcpy(&frozen,in+cursor,sizeof frozen);
                input=frozen.Sample(run.style);
                ++result.billboards;
            } else std::memcpy(&input,in+cursor,sizeof input);
            result.moved+=input.Expand(run.alpha,out+cursor);
            ++result.quads;
        }
    }
    if (cursor<bytes) std::memcpy(out+cursor,in+cursor,bytes-cursor);
    return result;
}
}
