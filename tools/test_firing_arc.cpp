#include "game/gameobject/firing_arc.hpp"
#include <cstdio>
#include <random>
#include <limits>
using namespace engine::targeting;
bool Reference(const float* local,bool bone,float yaw,float pitch) {
    const auto x=local[0],y=local[1],z=local[2];
    const float degrees=360.f/(3.1415927410125732421875f*2.f);
    float angle=x==0 && y==0 ? 0.f : std::atan2(y,x)*degrees;
    if (angle<0) angle+=360;
    if (bone) angle+=90;
    if (angle>180) angle-=360;
    if (std::fabs(angle)>yaw) return false;
    return bone || !(std::fabs(std::atan2(z,std::sqrt(y*y+x*x))*degrees)>pitch);
}
int main() {
    std::mt19937 rng(751);
    unsigned resolved=0, uncertain=0;
    for (unsigned i=0;i<4000000;++i) {
        const bool bone=rng()%2;
        const float yaw=float(rng()%361)/2, pitch=float(rng()%181)/2;
        const float angle=(yaw+float(int(rng()%101)-50)*.00001f-(bone?90.f:0.f))*.01745329252f;
        const float elevation=pitch*.01745329252f;
        auto value=[&](){return float(int(rng()%200000)-100000);};
        float p[3]={value(),value(),value()};
        if (i%4==1) {p[0]=std::cos(angle);p[1]=std::sin(angle);p[2]=std::tan(elevation);}
        if (i%4==2) p[rng()%3]=0;
        if (i%23==0) p[rng()%3]=std::numeric_limits<float>::quiet_NaN();
        if (i%19==0) p[rng()%3]=std::numeric_limits<float>::infinity();
        const auto result=Test_Arc(p,bone,yaw,pitch);
        if (result==Arc::Uncertain) {++uncertain;continue;}
        if ((result==Arc::Inside)!=Reference(p,bone,yaw,pitch)) return 1;
        ++resolved;
    }
    std::printf("Resolved %u, exact fallback %u\n",resolved,uncertain);
    return resolved<2000000 || uncertain<500000;
}
