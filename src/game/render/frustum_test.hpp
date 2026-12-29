#pragma once
#include "camera_geometry.hpp"
#include <bit>
#include <cstring>

namespace engine::graphics {
// Shared arithmetic for the native query ABI and owned visibility snapshots.
inline std::uint32_t Test_Frustum_Box(const void* planes,const void* box,std::uint32_t* mask) noexcept {
    struct BoxBV {float Center[3],Extent[3];};
    const auto Negate=[](float v){return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v)^0x80000000U);};
    const auto* set=static_cast<const std::byte*>(planes)+offsetof(Camera_Frustum,Planes);
    BoxBV bounds;
    std::memcpy(&bounds,box,sizeof bounds);
    const auto* b=&bounds;
    std::uint32_t combined=0;
    for(unsigned i=0;i<6;++i){
        const auto bit=1U<<i;
        if(*mask&bit){combined|=1;continue;} // Original cached-plane quirk.
        float p[4],e[3];
        std::memcpy(p,set+i*sizeof p,sizeof p);
        for(unsigned j=0;j<3;++j)e[j]=std::bit_cast<float>((std::bit_cast<std::uint32_t>(p[j])&0x80000000U)|std::bit_cast<std::uint32_t>(b->Extent[j]));
        const float near_distance=((Negate(e[0])+b->Center[0])*p[0]+(Negate(e[1])+b->Center[1])*p[1])+(Negate(e[2])+b->Center[2])*p[2]-p[3];
        if(near_distance>1.0e-5f)return 1;
        const float far_distance=((e[0]+b->Center[0])*p[0]+(e[1]+b->Center[1])*p[1])+(e[2]+b->Center[2])*p[2]-p[3];
        if(far_distance < -1.0e-5f){*mask|=bit;combined|=2;}else combined|=8;
    }
    return combined==2 ? 2U:8U;
}
}
