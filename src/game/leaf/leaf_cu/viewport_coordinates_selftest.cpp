#include "core/hook.hpp"
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
namespace game {
void Run_Viewport_Coordinates_Selftest(FILE* out) {
    alignas(16) std::uint8_t object[0x4d0]{};
    auto put=[&](std::size_t offset,float value){std::memcpy(object+offset,&value,4);};
    constexpr std::array<std::uint32_t,8> scales{0x3f800000,0x3f000000,0,0xbf800000,0x7fc12345,0x7f800000,0x80000000,0x40000000};
    unsigned fixture=0;
    for(unsigned rotate=0;rotate<2;++rotate)for(auto scale:scales)for(unsigned bounds=0;bounds<6;++bounds) {
        object[0x4c0]=static_cast<std::uint8_t>(rotate);put(0xa0,std::bit_cast<float>(scale));
        put(0x60,-10);put(0x64,4);put(0x68,26);put(0x6c,44);
        put(0xa4,bounds==1?2.0f:-2.0f);put(0xa8,-3);put(0xac,bounds==1?-2.0f:2.0f);put(0xb0,3);
        if(bounds==2)put(0xac,-2);if(bounds==3)put(0xa4,std::bit_cast<float>(0x7fc23456u));
        if(bounds==4)put(0xac,std::bit_cast<float>(0x7fc34567u));if(bounds==5){put(0xa8,0);put(0xb0,-0.0f);}
        const float corners[8]={0.3f,0.2f,0.1f,0.4f,0.7f,0.9f,0.6f,0.8f};
        std::memcpy(object+0xf0,corners,sizeof(corners));
        for(unsigned point=0;point<4;++point) {
            const float x=point==0?-2.0f:point==1?0.0f:point==2?8.0f:std::bit_cast<float>(0x7fc45678u);
            const float y=point==0?-3.0f:point==1?0.0f:point==2?-9.0f:std::bit_cast<float>(0x7fc56789u);
            float result[2]{};auto* returned=reimpl::call<float*>(0x140269b30,object,result,x,y);
            std::fprintf(out,"viewport_coordinates %u %u %08x %08x\n",fixture++,unsigned(returned==result),std::bit_cast<std::uint32_t>(result[0]),std::bit_cast<std::uint32_t>(result[1]));
        }
    }
}
}
