// Standalone C++20 parity checks for the ordinary, unwrapped billboard path.
#include "game/render/quad_snapshot.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <type_traits>

using namespace engine::graphics::effects;

namespace {
struct Direct_Vertex { float xyz[3]; std::uint32_t color; float u,v; };
using Direct_Quad=std::array<Direct_Vertex,4>;
constexpr unsigned stride=96;
static_assert(sizeof(Direct_Quad)==stride && sizeof(Quad)==stride && sizeof(Billboard)==stride);
static_assert(std::is_trivially_copyable_v<Billboard> && std::is_trivially_copyable_v<Run>);

void Check(bool ok,int line) {
    if (!ok) {
        std::fprintf(stderr,"Emitter snapshot check failed at line %d\n",line);
        std::abort();
    }
}
#define CHECK(condition) Check((condition),__LINE__)

// Independent reference for the finite inputs below. The first interval
// holds key zero. Only keys 1 through 30 interpolate in leaf_nr.
template<class T> int Curve(const T* keys,float age) {
    const int index=static_cast<int>(age);
    if (index<=0) return static_cast<int>(keys[0]);
    if (index>=31) return static_cast<int>(keys[31]);
    const float weight=age-static_cast<float>(index);
    return static_cast<int>((1.f-weight)*keys[index]+weight*keys[index+1]);
}

Direct_Quad Direct(const Style& style,const Billboard& b,Point center) {
    const int frame=Curve(style.frames,b.age);
    const float step=1.f/static_cast<float>(style.columns);
    const float u=(frame%style.columns)*step,v=(frame/style.columns)*step;
    // Deltas saturate before tint. The final packing keeps the low byte.
    std::uint32_t color=0;
    constexpr unsigned shifts[]={16,8,0,24};
    for (int c=0;c<4;++c) {
        const int sample=Curve(style.colors[c],b.age);
        const int value=std::clamp(sample+b.delta[c],0,255);
        const int tinted=static_cast<int>(value*style.tint[c]);
        color|=(static_cast<std::uint32_t>(tinted)&255u)<<shifts[c];
    }
    if (b.direction) color=(color&0xff000000u)|(b.direction&0xffffffu);

    Direct_Quad out{};
    for (unsigned j=0;j<4;++j) {
        for (unsigned k=0;k<3;++k) {
            const float corner=b.axes[j][k]*b.size;
            out[j].xyz[k]=center.xyz[k]+corner;
        }
        out[j].color=color;
    }
    out[0].u=out[1].u=u;
    out[2].u=out[3].u=u+step;
    out[0].v=out[3].v=v+step;
    out[1].v=out[2].v=v;
    return out;
}

Style Emitter(int columns) {
    Style style{};
    style.columns=columns;
    for (int i=0;i<32;++i) {
        style.frames[i]=static_cast<float>((i*13+3)%(columns*columns))+.75f;
        for (int c=0;c<4;++c)
            style.colors[c][i]=static_cast<std::uint8_t>((i*(29+c*8)+c*67+17)%256);
    }
    style.tint[0]=.625f;
    style.tint[1]=1.25f;
    style.tint[2]=.93f;
    style.tint[3]=.375f;
    return style;
}

Billboard Particle() {
    return {0x100000021ULL,{{-6,4,1}},{{10,-4,9}},
            {{-1.5f,-2,.75f},{-1,3,.5f},{2,2,-.25f},{2.5f,-2,-.5f}},
            1.375f,17.75f,{-32,53,17,-7},0};
}

void Parity() {
    constexpr float ages[]={-3.f,0.f,.875f,.99999f,1.f,1.25f,1.99999f,
                            8.37f,16.5f,29.875f,30.99999f,31.f,34.f};
    for (int columns:{1,3,7,16}) {
        auto style=Emitter(columns);
        for (float age:ages) for (float size:{0.f,.5f,1.375f,12.25f})
        for (unsigned direction:{0u,0xff000000u,0xff12c79au}) {
            auto b=Particle();
            b.age=age;
            b.size=size;
            b.direction=direction;
            for (int variation=0;variation<3;++variation) {
                if (variation==1) { b.delta[0]=-128; b.delta[1]=127; }
                if (variation==2) { b.delta[2]=127; b.delta[3]=-128; }
                const auto q=b.Sample(style);
                CHECK(q.identity==b.identity && q.previous==b.previous && q.current==b.current);
                Direct_Quad result{};
                CHECK(q.Expand(.25f,result.data()));
                const auto expected=Direct(style,b,{{-2,2,3}});
                if (std::memcmp(&result,&expected,stride)) {
                    std::fprintf(stderr,"columns=%d age=%g size=%g direction=%08x variation=%d\n",
                                 columns,age,size,direction,variation);
                    std::abort();
                }
                CHECK(!q.Expand(1.f,result.data()));
                CHECK(std::memcmp(result.data(),Direct(style,b,b.current).data(),stride)==0);
            }
        }
    }
}

void Boundaries() {
    Ranges ranges{};
    auto style=Emitter(7);
    constexpr unsigned bytes=2*stride;
    for (int invalid:{0,-1}) {
        style.columns=invalid;
        CHECK(!ranges.Add(0,1,bytes,.5f,1,&style));
    }
    CHECK(!ranges.count);
    style.columns=7;
    const auto same=style;
    CHECK(ranges.Add(0,1,bytes,.5f,1,&style));
    CHECK(ranges.Add(stride,1,bytes,.5f,1,&same));
    CHECK(ranges.count==1 && ranges.runs[0].end==bytes);

    // Interleaved bare quads no longer duplicate an emitter's style.
    ranges.Reset();
    constexpr unsigned full=2*Ranges::limit*stride;
    for (unsigned i=0;i<1024;++i)
        CHECK(ranges.Add(i*stride,1,full,.5f,1,i%2 ? nullptr : &style));
    CHECK(ranges.count==1024 && ranges.used==1);
    CHECK(ranges.Bytes()==1024*sizeof(Run)+sizeof(Style));
    ranges.Reset();
    for (unsigned i=0;i<Ranges::capacity;++i) {
        style.columns=int(i+1);
        CHECK(ranges.Add(i*stride,1,full,.5f,1,&style));
    }
    style.columns=999;
    CHECK(!ranges.Add(Ranges::capacity*stride,1,full,.5f,1,&style));
    CHECK(ranges.Add(Ranges::capacity*stride,1,full,.5f,1));
    CHECK(ranges.used==Ranges::capacity && ranges.count==Ranges::capacity+1);
    style=Emitter(7);
    // Native float-to-int conversion maps invalid ages to INT_MIN.
    // Supply the corresponding first key explicitly to the finite oracle.
    auto b=Particle();
    b.age=0;
    const auto expected=Direct(style,b,b.current);
    for (float age:{std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}) {
        b.age=age;
        Direct_Quad out{};
        CHECK(!b.Sample(style).Expand(1.f,out.data()));
        CHECK(std::memcmp(out.data(),expected.data(),stride)==0);
    }
}

void Mixed_Upload() {
    constexpr unsigned prefix=24,gap=72,second=prefix+4*stride+gap;
    constexpr unsigned bytes=second+stride+48;
    std::array<std::byte,bytes> stage{};
    for (unsigned i=0;i<bytes;++i) stage[i]=std::byte((i*31+5)&255);
    auto expected=stage;
    Ranges ranges{};
    auto style=Emitter(7);
    auto b=Particle();
    auto write=[&](unsigned at,Point center) {
        std::memcpy(stage.data()+at,&b,stride);
        std::memcpy(expected.data()+at,Direct(style,b,center).data(),stride);
    };
    CHECK(ranges.Add(prefix,2,bytes,.25f,9,&style));
    write(prefix,{{-2,2,3}});
    b.identity=0;
    b.age=.75f;
    b.direction=0xff3355abu;
    write(prefix+stride,b.current);

    // Same style address, alpha and epoch, but a new emitter. The first
    // range must retain its own keys even before we freeze the run list.
    style=Emitter(3);
    style.tint[3]=1;
    b=Particle();
    CHECK(ranges.Add(prefix+2*stride,1,bytes,.25f,9,&style));
    write(prefix+2*stride,{{-2,2,3}});

    Quad bare{0,{{1,2,3}},{{9,8,7}},{{1,0,0},{0,1,0},{0,0,1},{1,1,1}},
              0x7fabcdefu,.125f,.5f,.25f};
    CHECK(ranges.Add(prefix+3*stride,1,bytes,.25f,9));
    std::memcpy(stage.data()+prefix+3*stride,&bare,stride);
    const Direct_Quad raw={{{{10,8,7},bare.color,.125f,.75f},{{9,9,7},bare.color,.125f,.5f},
                            {{9,8,8},bare.color,.375f,.5f},{{10,9,8},bare.color,.375f,.75f}}};
    std::memcpy(expected.data()+prefix+3*stride,raw.data(),stride);

    style=Emitter(16);
    b.age=30.875f;
    CHECK(ranges.Add(second,1,bytes,.75f,9,&style));
    write(second,{{6,-2,7}});
    CHECK(ranges.count==4);
    CHECK(!ranges.Add(second+stride,1,bytes,.75f,9,&style));

    const auto frozen=stage;
    alignas(Run) std::array<std::byte,4096> storage;
    CHECK(ranges.used==3 && ranges.Bytes()<=storage.size());
    const auto metadata=ranges.Freeze(storage.data());
    stage.fill(std::byte{0xdd});
    ranges={};
    style=Emitter(1);
    b={};
    std::array<std::byte,bytes+2> result;
    result.fill(std::byte{0xcc});
    const auto stats=Expand(result.data()+1,frozen.data(),bytes,metadata);
    CHECK(stats.quads==5 && stats.billboards==4 && stats.moved==3);
    CHECK(result.front()==std::byte{0xcc} && result.back()==std::byte{0xcc});
    CHECK(std::memcmp(result.data()+1,expected.data(),bytes)==0);
}
}

int main() {
    Parity();
    Boundaries();
    Mixed_Upload();
    std::puts("Emitter snapshot parity, mixed runs and ownership passed");
}
