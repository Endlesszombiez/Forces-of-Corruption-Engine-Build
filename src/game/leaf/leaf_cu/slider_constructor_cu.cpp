#include "game/ui/slider.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
namespace {
// Class name comes from native RTTI; the five TextureRect members are opaque.
struct TextureRectCU {std::uint8_t Bytes[0x90];};
struct TrackbarSliderCU {void* Vtable;std::uint8_t Gap8[0x90];std::uint8_t Enabled;std::uint8_t Gap99[3];std::uint32_t Zero9c;float Maximum;std::uint8_t GapA4[8];std::uint16_t Flags;std::uint8_t GapAE[2];std::uint64_t ZeroB0[9];TextureRectCU Textures[5];std::uint64_t Tail[40];};
static_assert(sizeof(TrackbarSliderCU)==0x508 && offsetof(TrackbarSliderCU,Enabled)==0x98 && offsetof(TrackbarSliderCU,Maximum)==0xa0);
static_assert(offsetof(TrackbarSliderCU,Flags)==0xac && offsetof(TrackbarSliderCU,ZeroB0)==0xb0 && offsetof(TrackbarSliderCU,Textures)==0xf8 && offsetof(TrackbarSliderCU,Tail)==0x3c8);
}
namespace leaf {
void* Construct_Trackbar_Slider_CU(void* raw){return engine::ui::Construct_Slider(raw);}
REIMPL_REPLACE(0x1401d49e0,Construct_Trackbar_Slider_CU);
}
