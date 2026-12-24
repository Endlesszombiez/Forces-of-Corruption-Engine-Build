#include "render_state.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstring>
namespace engine::graphics {
namespace {float cloud_u[4]={100.f,0,0,0},cloud_v[4]={0,100.f,0,0};alignas(16) std::byte lighting[0x510]{};std::uint8_t lighting_workaround=0;}
// Original 0x140a12b70/0x140a12b80: distinct writable float4 CPU copies.
float* Fog_Texture_U_Storage() noexcept {alignas(16) static float value[4]={100.0f,0.0f,0.0f,0.0f};return value;}
float* Fog_Texture_V_Storage() noexcept {alignas(16) static float value[4]={0.0f,100.0f,0.0f,0.0f};return value;}
std::byte* Lighting_Storage() noexcept {return lighting+8;}
std::uint8_t* Lighting_Workaround_Storage() noexcept {return &lighting_workaround;}
std::uintptr_t Set_Render_State(std::int32_t state, std::uint32_t value) {
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1d04>();
    auto* cached = engine::graphics::Device_Cache_Field<std::uint32_t,0xe0>();
    std::uintptr_t result = 0;
    if (cached[state] != value) {
        cached[state] = value;
        // IDirect3DDevice9 slot 57: SetRenderState.
        result = static_cast<std::uint32_t>((*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetRenderState(static_cast<D3DRENDERSTATETYPE>(state), value));
    }
    if (*engine::graphics::Lighting_Workaround_Storage() != 0 && state == 0x89 && value == 1) {
        result = (Apply_Lighting_Workaround(), std::uintptr_t{0});
    }
    return result;
}
void Apply_Lighting_Workaround() {
    std::uint8_t& guard = *engine::graphics::Lighting_Field<std::uint8_t,0x140a7055c>();
    if (guard == 0) {
        guard = 1;
        Set_Render_State(std::int32_t{0x89}, std::int32_t{1});
        Set_Render_State(std::int32_t{0x8b}, std::int32_t{0});
        Device()->LightEnable(0,TRUE);
        Device()->LightEnable(1,TRUE);
        Device()->LightEnable(2,TRUE);
        alignas(16) std::uint8_t scratch[0x78];
        Fill_Spot_Light(std::int32_t{0}, static_cast<void*>(scratch));
        Device()->SetLight(0,reinterpret_cast<const D3DLIGHT9*>(scratch));
        Fill_Spot_Light(std::int32_t{1}, static_cast<void*>(scratch));
        Device()->SetLight(1,reinterpret_cast<const D3DLIGHT9*>(scratch));
        Fill_Spot_Light(std::int32_t{2}, static_cast<void*>(scratch));
        Device()->SetLight(2,reinterpret_cast<const D3DLIGHT9*>(scratch));
    }
    *engine::graphics::Lighting_Field<std::uint8_t,0x140a7055c>() = 0;
}
void Fill_Spot_Light(std::int32_t index, void* output) {
    auto* light = static_cast<D3DLIGHT9*>(output);
    const auto* diffuse = engine::graphics::Lighting_Field<D3DCOLORVALUE,0x140a700b8>() + index;
    const auto* specular = engine::graphics::Lighting_Field<D3DCOLORVALUE,0x140a703b8>() + index;
    light->Type = D3DLIGHT_SPOT;
    light->Diffuse.r = diffuse->r; light->Diffuse.g = diffuse->g; light->Diffuse.b = diffuse->b; light->Diffuse.a = 1.0f;
    light->Specular.r = specular->r; light->Specular.g = specular->g; light->Specular.b = specular->b; light->Specular.a = 0.0f;
    if (index == 0) {
        const auto* ambient = engine::graphics::Lighting_Field<D3DVECTOR,0x140a70080>();
        light->Ambient.r = ambient->x; light->Ambient.g = ambient->y; light->Ambient.b = ambient->z; light->Ambient.a = 1.0f;
    } else {
        light->Ambient.r = 0.0f; light->Ambient.g = 0.0f; light->Ambient.b = 0.0f; light->Ambient.a = 0.0f;
    }
    light->Position.x = 0.0f; light->Position.y = 0.0f; light->Position.z = 0.0f;
    const auto* direction = engine::graphics::Lighting_Field<D3DVECTOR,0x140a70148>() + index;
    light->Direction.x = std::bit_cast<float>(std::bit_cast<std::uint32_t>(direction->x) ^ 0x80000000u);
    light->Direction.y = std::bit_cast<float>(std::bit_cast<std::uint32_t>(direction->y) ^ 0x80000000u);
    light->Direction.z = std::bit_cast<float>(std::bit_cast<std::uint32_t>(direction->z) ^ 0x80000000u);
    light->Range = std::bit_cast<float>(0x49742400u);
    light->Falloff = 1.0f; light->Attenuation0 = 0.0f;
    light->Attenuation1 = std::bit_cast<float>(0x358637bdu); light->Attenuation2 = 0.0f;
    light->Theta = std::bit_cast<float>(0x40490e56u); light->Phi = std::bit_cast<float>(0x40490e56u);
}
}

namespace engine::graphics {
void Set_Cloud_Texture_U(const float* v) noexcept {float copy[4];std::memcpy(copy,v,sizeof copy);std::memcpy(cloud_u,copy,sizeof copy);std::memcpy(Lighting_Field<float,0x140a70370>(),copy,sizeof copy);}
void Set_Cloud_Texture_V(const float* v) noexcept {float copy[4];std::memcpy(copy,v,sizeof copy);std::memcpy(cloud_v,copy,sizeof copy);std::memcpy(Lighting_Field<float,0x140a70118>(),copy,sizeof copy);}
const float* Cloud_Texture_U() noexcept{return cloud_u;}
const float* Cloud_Texture_V() noexcept{return cloud_v;}
}
REIMPL_REPLACE(0x140196c70,engine::graphics::Set_Cloud_Texture_U);
REIMPL_REPLACE(0x140196ce0,engine::graphics::Set_Cloud_Texture_V);
