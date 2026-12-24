#pragma once
#include "graphics_detail.hpp"
#include <cstdint>
class PlayerProfileClass;
namespace engine::graphics {
// Original startup storage: zero-filled benchmark/fallback state and the
// initialized 4:3 camera aspect. Startup and settings application are serialized.
struct Graphics_Startup_State {
    float Measured_Fill_Rate=0;
    std::uint8_t Forced_Fallback=0;
    float Aspect=1.3333333730697632f;
};
Graphics_Startup_State& Graphics_Startup() noexcept;
void Set_Forced_Graphics_Fallback(std::uint8_t) noexcept;
float Graphics_Aspect() noexcept;
void Set_Graphics_Aspect(float) noexcept;
bool Needs_Graphics_Benchmarks(const PlayerProfileClass&,std::uint32_t device_id) noexcept;
void Publish_Cached_Fill_Rate(const PlayerProfileClass&) noexcept;
void Store_Primitive_Fill_Rate(PlayerProfileClass&,double rate) noexcept;
// Publish identity/version before indexed samples, then persist the actual
// profile. Zero-initialized caller output remains a valid unmeasured sample.
void Store_Graphics_Benchmarks(PlayerProfileClass&,std::uint32_t device_id,
    const double (&fill)[4],const double (&effects)[2]);
struct Startup_Display_Mode {std::uint8_t Fullscreen;std::uint32_t Width,Height;};
Startup_Display_Mode Apply_Startup_Display_Profile(PlayerProfileClass&,Startup_Display_Mode,bool preserve_requested_mode=false);
Graphics_Detail Apply_Startup_Detail_Profile(PlayerProfileClass&,const Graphics_Detail&);
// Preserve stored nonzero/non-NaN aspect choices, including infinities and
// negative values. Publish the camera aspect before the original final Save.
void Apply_Startup_Aspect(PlayerProfileClass&);
}
