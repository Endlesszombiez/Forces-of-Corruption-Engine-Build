#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace engine::graphics {
// Full 48-byte record shared by hardware profiles, options and render consumers.
struct Graphics_Detail {
 std::int32_t Texture, Shader, Water;
 bool Shadow_Volumes, Soft_Shadows, Heat, Bloom;
 std::int32_t Dynamic_Lighting;
 float Particles, Mesh;
 std::int32_t Shadow_Detail;
 float Environment;
 std::int32_t Screen_Width, Screen_Height, Screen_AA;
};
static_assert(sizeof(Graphics_Detail)==0x30);
static_assert(offsetof(Graphics_Detail,Shadow_Volumes)==0xc);
static_assert(offsetof(Graphics_Detail,Dynamic_Lighting)==0x10);
static_assert(offsetof(Graphics_Detail,Particles)==0x14);
static_assert(offsetof(Graphics_Detail,Environment)==0x20);
static_assert(offsetof(Graphics_Detail,Screen_Width)==0x24);
static_assert(offsetof(Graphics_Detail,Screen_AA)==0x2c);

// Snapshot of user choices. Unspecified overrides retain the selected record.
// No player profile is fabricated: callers supply initialized profile settings.
struct Graphics_Options {
 std::int32_t Level;
 std::array<std::int32_t,11> Overrides;
 std::int32_t Screen_Width, Screen_Height, Screen_AA;
};
struct Graphics_Detail_State {
 bool Hardware_Failed=false;
 std::uint8_t Reduced=0;
};
Graphics_Detail_State& Graphics_Settings() noexcept;
const Graphics_Detail& Fallback_Graphics_Detail(std::uint32_t level);
// Provider returns a selected hardware record. Failure latches until the owner
// is explicitly reinitialized, as in the recovered settings path.
using Graphics_Detail_Provider=bool(*)(void*,std::uint32_t,Graphics_Detail&);
Graphics_Detail Resolve_Graphics_Detail(Graphics_Detail_State& state,
 const Graphics_Options& options,Graphics_Detail_Provider provider,void* context);
std::uint32_t Reduced_Graphics() noexcept;
void Set_Reduced_Graphics(std::uint8_t enabled) noexcept;
}
