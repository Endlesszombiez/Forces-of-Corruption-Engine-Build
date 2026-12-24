#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Statistics_Frame {float Values[12];};
struct alignas(16) Render_Statistics {
    std::int32_t Index;
    float Rate;
    std::uint32_t Reserved;
    float Mesh_Bytes;
    Statistics_Frame Samples[20];
    Statistics_Frame Average;
};
static_assert(sizeof(Statistics_Frame)==0x30);
static_assert(offsetof(Render_Statistics,Samples)==0x10);
static_assert(offsetof(Render_Statistics,Average)==0x3d0);
static_assert(sizeof(Render_Statistics)==0x400);
Render_Statistics& Statistics() noexcept;
void Reset_Render_Statistics() noexcept;
void* Advance_Render_Statistics(float elapsed) noexcept;
// Recovered caller field views share this owned block. One skeleton counter
// uses a view beginning eight bytes before Index; only its field+0x2c is read.
std::byte* Statistics_Bytes() noexcept;
template<class T,std::ptrdiff_t Offset=0> T* Statistics_Field() noexcept {
    static_assert(Offset>=-8 && Offset<static_cast<std::ptrdiff_t>(sizeof(Render_Statistics)));
    return reinterpret_cast<T*>(Statistics_Bytes()+Offset);
}
}
