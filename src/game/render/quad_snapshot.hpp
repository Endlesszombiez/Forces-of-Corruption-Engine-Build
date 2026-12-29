#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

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

struct Run {
    unsigned begin,end;
    float alpha;
    Id epoch;
};
struct Ranges {
    static constexpr unsigned limit=128;
    Run runs[limit];
    unsigned count=0;

    bool Add(unsigned offset,unsigned quads,unsigned bytes,float alpha,Id epoch) noexcept {
        if (!epoch || !quads || offset>bytes || quads>(bytes-offset)/sizeof(Quad)) return false;
        const auto end=offset+unsigned(sizeof(Quad))*quads;
        if (count) {
            auto& last=runs[count-1];
            if (offset<last.end) return false;
            if (offset==last.end && last.alpha==alpha && last.epoch==epoch) {
                last.end=end;
                return true;
            }
        }
        if (count==limit) return false;
        runs[count++]={offset,end,alpha,epoch};
        return true;
    }
};
struct Expanded {
    unsigned quads=0,moved=0;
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
            std::memcpy(&input,in+cursor,sizeof input);
            result.moved+=input.Expand(run.alpha,out+cursor);
            ++result.quads;
        }
    }
    if (cursor<bytes) std::memcpy(out+cursor,in+cursor,bytes-cursor);
    return result;
}
}
