#include "game/render/device_cache.hpp"
#include <cstring>
namespace engine::graphics {
namespace {
void Invalidate(Device_Cache& cache) noexcept {
    for(auto& value:cache.First)value=0xdeadbeefdeadbeef;
    for(auto& value:cache.Tail)value=0xdeadbeefdeadbeef;
    for(auto& value:cache.Vectors)value=0xdeadbeefdeadbeef;
    std::memset(cache.Stage0,0xef,sizeof cache.Stage0);
    std::memset(cache.Stage1,0xef,sizeof cache.Stage1);
    std::memset(cache.Stage2,0xef,sizeof cache.Stage2);
    std::memset(cache.Zeros,0,sizeof cache.Zeros);
    cache.Value1c=0;cache.StageCount=0;for(auto& count:cache.Counts)count=0;
}
struct Owner {
    Device_Cache Cache{};std::uint32_t HighBegin=72,HighEnd=72;
    Owner() noexcept {Invalidate(Cache);}
};
Owner& Storage() noexcept {static Owner owner;return owner;}
}
Device_Cache* Device_Cache_Storage() noexcept {return &Storage().Cache;}
std::uint32_t* High_Constant_Begin() noexcept {return &Storage().HighBegin;}
std::uint32_t* High_Constant_End() noexcept {return &Storage().HighEnd;}
void Invalidate_Device_Bindings() noexcept {Invalidate(Storage().Cache);}
void Reset_Device_Cache() noexcept {Invalidate_Device_Bindings();std::memset(Storage().Cache.Gap18,0,sizeof Storage().Cache.Gap18);Storage().HighBegin=72;Storage().HighEnd=72;}
}
