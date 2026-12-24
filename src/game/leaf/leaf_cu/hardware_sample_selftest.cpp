#include "game/render/multisample_quality.hpp"
#include "game/render/window_state.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
namespace game {
// Optional fixture: do not wire into the background selftest thread. It swaps
// live renderer device fields and requires a main-thread or isolated harness.
void Run_Hardware_Sample_Selftest(FILE* out) {
    struct Array {std::uint32_t Mode,Pad;void* Data;std::uint32_t Stride,Count;};
    struct Caps {std::uint8_t Pad[0x20];Array* Modes;Array* Levels;};
    auto* device=engine::graphics::Display_Field<std::uint8_t,0x0>();
    auto* threshold=engine::graphics::Device_Texture_Memory_Storage();
    std::array<std::uint8_t,0x84> saved;std::memcpy(saved.data(),device,saved.size());
    const auto savedThreshold=*threshold;unsigned fixture=0;
    std::int32_t modes[2]={0,1},levels[2]={5,300};
    std::int32_t* modePointers[2]={&modes[0],&modes[1]};
    std::int32_t* levelPointers[2]={&levels[0],&levels[1]};
    for(std::uint32_t primary:{0u,1u})for(std::uint32_t mode:{0u,1u})for(std::uint32_t speed:{0u,100000000u})for(std::uint32_t count:{0u,1u,2u})
    for(std::int32_t requested:{-1,0,1,2,3,256,300,301}) {
        std::memcpy(device,saved.data(),saved.size());
        Array modeArray{mode,0,mode?static_cast<void*>(modePointers):static_cast<void*>(modes),4,count};
        Array levelArray{mode,0,mode?static_cast<void*>(levelPointers):static_cast<void*>(levels),4,count};
        Caps caps{};caps.Modes=&modeArray;caps.Levels=&levelArray;Caps* capsPointer=&caps;
        device[0]=static_cast<std::uint8_t>(primary);*threshold=speed;
        std::memcpy(device+0x18,&capsPointer,8);std::memcpy(device+0x60,&capsPointer,8);
        std::memset(device+0x34,0xcc,8);std::memset(device+0x7c,0xdd,8);
        const auto result=engine::graphics::Set_Multisample_Quality(requested);
        std::uint32_t states[4];std::memcpy(states,device+0x34,8);std::memcpy(states+2,device+0x7c,8);
        std::fprintf(out,"hardware_sample %u %08x %08x %08x %08x %08x\n",fixture++,result,states[0],states[1],states[2],states[3]);
    }
    std::memcpy(device,saved.data(),saved.size());*threshold=savedThreshold;
}
}
