#include "core/hook.hpp"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include "game/audio/sfx_event_reference.hpp"
namespace {
// These52 constructors have no owning derived-tail allocations. Base destruction
// unregisters both NameReference vectors and SFX references created by48c780.
void Run_Ability_Constructor_CX_Selftest() {
    FILE* out=_wfopen(reimpl::game_path(L"reimpl_selftest_ability_cx.txt").c_str(),L"w");if(!out)return;
    constexpr std::uintptr_t addresses[]{0x14048c780,0x1406ee780,0x1406eeae0,0x1406ef7b0,0x1406f01a0,0x1406f19b0,0x1406f4140,0x1406f52c0,0x1406f6080,0x1406f6ab0,0x1406f7170,0x1406f8e50,0x1406f94a0,0x1406fa860,0x1406fb0e0,0x1406fe0e0,0x1406ff1b0,0x1407021f0,0x140703090,0x1407037d0,0x1406f7a30,0x1406fe780,0x1406f22f0,0x1406fcab0,0x1406f9980,0x1407081b0,0x1407089d0,0x140709590,0x140709bc0,0x14070a280,0x14070b040,0x14070bd00,0x14070d580,0x14070dbb0,0x14070e390,0x14070f3d0,0x140710080,0x140711230,0x140711680,0x140712d20,0x1407139f0,0x14071c820,0x14071d2d0,0x14071e710,0x1406cc4c0,0x1406f6500,0x1406fb7d0,0x1406ff460,0x1406ffb40,0x1406ffff0,0x140700680,0x140701150};
    unsigned index=0;
    for(auto address:addresses)for(std::uint8_t fill:{std::uint8_t{0},std::uint8_t{0xa5},std::uint8_t{0x5a},std::uint8_t{0xff}}) {
        alignas(16) std::array<std::uint8_t,0x220> storage;storage.fill(fill);
        void* result=reimpl::call<void*>(address,storage.data());auto normalized=storage;
        // All pointers in these pristine local objects are original image vtables.
        // Normalize image pointers for independent ASLR runs; preserve every byte
        // of the prefilled tail and guards, including unwritten padding.
        for(std::size_t offset=0;offset+8<=normalized.size();offset+=8) {
            std::uintptr_t value;std::memcpy(&value,normalized.data()+offset,8);
            if(value>=reimpl::image_base() && value<reimpl::image_base()+0x2000000) {
                value-=reimpl::image_base();std::memcpy(normalized.data()+offset,&value,8);
            }
        }
        if(address==0x140701150) {
            std::memset(normalized.data()+0x180,0,8);
            const auto& effect=*reinterpret_cast<const std::string*>(storage.data()+0x180);
            std::fprintf(out,"hack_effect %zu %zu %s\n",effect.size(),effect.capacity(),effect.c_str());
        }
        std::fprintf(out,"ability_ctor %u %llx %02x %d",index++,static_cast<unsigned long long>(address),fill,result==storage.data());
        for(auto byte:normalized)std::fprintf(out," %02x",byte);std::fputc('\n',out);
        if(address==0x1406ffb40) reimpl::call<void>(0x1404c46c0,storage.data()+0x180);
        if(address==0x1406ffff0) reinterpret_cast<SFXEventReferenceClass*>(storage.data()+0x1a0)->~SFXEventReferenceClass();
        if(address==0x140701150) reinterpret_cast<std::string*>(storage.data()+0x180)->~basic_string();
        reimpl::call<void>(0x14048c8d0,storage.data());
        normalized=storage;
        for(std::size_t offset=0;offset+8<=normalized.size();offset+=8) {
            std::uintptr_t value;std::memcpy(&value,normalized.data()+offset,8);
            if(value>=reimpl::image_base() && value<reimpl::image_base()+0x2000000) {
                value-=reimpl::image_base();std::memcpy(normalized.data()+offset,&value,8);
            }
        }
        if(address==0x140701150) std::memset(normalized.data()+0x180,0,8);
        std::fprintf(out,"ability_dtor %u %llx %02x",index-1,static_cast<unsigned long long>(address),fill);
        for(auto byte:normalized)std::fprintf(out," %02x",byte);std::fputc('\n',out);

    }
    std::fclose(out);
}
}
REIMPL_SELFTEST("ability_cx",Run_Ability_Constructor_CX_Selftest);
