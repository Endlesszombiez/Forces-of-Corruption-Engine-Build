#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// Owned CPU-side fog vectors; initial data is copied from the original image.
float* Fog_Texture_U_Storage() noexcept;
float* Fog_Texture_V_Storage() noexcept;
std::byte* Lighting_Storage() noexcept;
std::uint8_t* Lighting_Workaround_Storage() noexcept;
template<class T,std::size_t Address> T* Lighting_Field() noexcept {
    static_assert(Address>=0x140a70058 && Address<0x140a70560);
    return reinterpret_cast<T*>(Lighting_Storage()+Address-0x140a70058);
}
template<std::size_t Address> float Lighting_Float() noexcept {return *Lighting_Field<float,Address>();}
template<std::size_t Address> void* Lighting_Address() noexcept {return Lighting_Field<void,Address>();}
template<std::size_t Address> void* Lighting_Entry16(std::int32_t index) noexcept {return Lighting_Field<std::byte,Address>()+index*16;}
std::uintptr_t Set_Render_State(std::int32_t state,std::uint32_t value);
void Set_Cloud_Texture_U(const float*) noexcept;
void Set_Cloud_Texture_V(const float*) noexcept;
const float* Cloud_Texture_U() noexcept;
const float* Cloud_Texture_V() noexcept;
void Apply_Lighting_Workaround();
void Fill_Spot_Light(std::int32_t index,void* output);
}
