#include "game/render/projected_coverage.hpp"
#include <bit>
#include <cstdio>
#include <random>
#include <limits>

using namespace engine::graphics;

__declspec(noinline) void project(const Camera_Geometry& c,float a,float b,float d,float* out) {
    auto row=[](const float* m,float x,float y,float z) {
        return (y*m[1]+x*m[0])+(z*m[2]+m[3]);
    };
    float x=row(c.Inverse,a,b,d), y=row(c.Inverse+4,a,b,d), z=row(c.Inverse+8,a,b,d);
    float w=1.f/row(c.Projection+12,x,y,z);
    for (unsigned i=0;i<3;++i) out[i]=row(c.Projection+i*4,x,y,z)*w;
}
struct Sample { Camera_Geometry camera; float b[6]; };
float scalar(const Sample& s,bool z_first) {
    float center[3],x[3],y[3],z[3];
    const auto* b=s.b;
    project(s.camera,b[0],b[1],b[2],center);
    project(s.camera,b[3]+b[0],b[1],b[2],x);
    project(s.camera,b[0],b[4]+b[1],b[2],y);
    project(s.camera,b[0],b[1],b[5]+b[2],z);
    auto area=[&](const float* p) {
        const float dx=center[0]-p[0],dy=center[1]-p[1];
        return dx*dx+dy*dy;
    };
    const auto best=[](float a,float b){return a>b ? a : b;};
    const auto first=z_first ? best(area(z),area(y)) : best(area(y),area(z));
    const auto scaled=best(first,area(x))*10.995574f;
    return scaled>=0 ? (scaled<1 ? scaled : 1.f) : 0.f;
}
float packed(const Sample& s,bool z_first) {
    const auto* b=s.b;
    return Projected_Coverage(s.camera,b[0],b[1],b[2],b[3],b[4],b[5],10.995574f,z_first);
}
int main() {
    std::mt19937 rng(1841);
    std::uniform_real_distribution<float> dist(-10,10);
    Sample s{};
    unsigned interior=0;
    for (unsigned i=0;i<1000000;++i) {
        for (auto& f:s.b) f=dist(rng);
        for (auto& f:s.camera.Inverse) f=dist(rng);
        for (auto& f:s.camera.Projection) f=dist(rng);
        if (!(i%7)) s.camera.Projection[15]=10000;
        if (!(i%17)) for (unsigned j=12;j<16;++j) s.camera.Projection[j]=0;
        if (!(i%37)) s.b[3+i%3]=std::numeric_limits<float>::infinity();
        if (!(i%47)) s.b[3+i%3]=std::numeric_limits<float>::quiet_NaN();
        for (bool order:{false,true}) {
            const auto a=scalar(s,order), b=packed(s,order);
            if (std::bit_cast<unsigned>(a)!=std::bit_cast<unsigned>(b)) return 1;
            interior+=a>0 && a<1;
        }
    }
    std::printf("2000000 projections matched, %u interior values\n",interior);
    return interior>100000 ? 0 : 1;
}
