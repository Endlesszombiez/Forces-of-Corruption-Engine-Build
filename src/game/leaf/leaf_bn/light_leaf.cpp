#include "game/render/light_shadow.hpp"
#include "game/render/light_shadow.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>

namespace {
// RTTI alLightSource; original field and method names are unknown.
struct alLightSource {
    std::uint8_t Unknown00[0xf0];
    float Red;
    float Green;
    float Blue;
    float Intensity;
    float OuterRadius;
    float InnerRadius;
    std::uint8_t Unknown108[0x10];
    float FadeRemaining;
    float FadeDuration;
};
static_assert(offsetof(alLightSource, Red) == 0xf0);
static_assert(offsetof(alLightSource, Green) == 0xf4);
static_assert(offsetof(alLightSource, Blue) == 0xf8);
static_assert(offsetof(alLightSource, Intensity) == 0xfc);
static_assert(offsetof(alLightSource, OuterRadius) == 0x100);
static_assert(offsetof(alLightSource, InnerRadius) == 0x104);
static_assert(offsetof(alLightSource, FadeRemaining) == 0x118);
static_assert(offsetof(alLightSource, FadeDuration) == 0x11c);
} // namespace

namespace leaf {
void Get_Light_Faded_Color(void* self, float* color) { engine::graphics::Light_Faded_Color(self,color); }

float Get_Light_Distance_Attenuation(void* self, float distance) { return engine::graphics::Light_Distance_Attenuation(self,distance); }
} // namespace leaf
