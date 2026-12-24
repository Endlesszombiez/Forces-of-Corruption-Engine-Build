#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// One owner for all aliased device binding, render/sampler and upload caches.
// Entries are non-owning: D3D9 owns references to bound resources.
struct Device_Cache {
    std::uint64_t First[3];std::uint8_t Gap18[4];std::uint32_t Value1c;
    std::uint64_t Vectors[16],Tail[8];std::uint8_t Stage0[0x3fc];std::uint32_t StageCount;
    std::uint8_t Stage1[0x400],Stage2[0x400],Zeros[0xff0];std::uint32_t Counts[14];
};
static_assert(offsetof(Device_Cache,Vectors)==0x20);
static_assert(offsetof(Device_Cache,Stage0)==0xe0);
static_assert(offsetof(Device_Cache,StageCount)==0x4dc);
static_assert(offsetof(Device_Cache,Stage1)==0x4e0);
static_assert(offsetof(Device_Cache,Stage2)==0x8e0);
static_assert(offsetof(Device_Cache,Zeros)==0xce0);
static_assert(offsetof(Device_Cache,Counts)==0x1cd0);
static_assert(sizeof(Device_Cache)==0x1d08);
Device_Cache* Device_Cache_Storage() noexcept;
void Invalidate_Device_Bindings() noexcept;
void Reset_Device_Cache() noexcept;
std::uint32_t* High_Constant_Begin() noexcept;
std::uint32_t* High_Constant_End() noexcept;
template<class T,std::size_t Offset> T* Device_Cache_Field() noexcept {
    static_assert(Offset<sizeof(Device_Cache));
    return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(Device_Cache_Storage())+Offset);
}
}
namespace leaf {
std::uint64_t Set_Mode_And_Notify_Global();
std::uint64_t Set_Current_And_Notify(void* value);
}
