#include "core/hook.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/render/color_components.hpp"
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

namespace {
// TextComponentClass, vtable 0x140863e70; evidence: assigned disassembly.
struct Text {
    std::uint8_t Pad0[0xac];
    float Remaining;
    float Intensity;
    std::int32_t Cycles;
    std::uint8_t PadB8[0x8];
    std::uint8_t Flags;
    std::uint8_t PadC1[0x73];
    float Red;
    float Green;
    float Blue;
};
static_assert(offsetof(Text, Remaining) == 0xac);
static_assert(offsetof(Text, Intensity) == 0xb0);
static_assert(offsetof(Text, Cycles) == 0xb4);
static_assert(offsetof(Text, Flags) == 0xc0);
static_assert(offsetof(Text, Red) == 0x134);
static_assert(offsetof(Text, Green) == 0x138);
static_assert(offsetof(Text, Blue) == 0x13c);

std::int32_t Truncate(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
}
namespace leaf {
float TextComponentClass_Update_Blink(void* object, float elapsed) {
    auto* self = static_cast<Text*>(object);
    self->Remaining = self->Remaining - elapsed;
    if (self->Remaining <= 0.0f) {
        self->Cycles = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Cycles) - 1);
        if (self->Cycles <= 0 && !(self->Flags & 0x10)) { self->Cycles = 0; self->Remaining = 0; }
        else self->Remaining = self->Remaining + 0.5f; // 0x1408007c0
    }
    if (!(self->Remaining > 0.0f)) return self->Remaining;
    self->Intensity = (self->Remaining * 255.0f) / 0.5f; // 0x1408054e8 / 0x1408007c0
    Store_Byte_As_Unit_Float_LO_Entry(&self->Red, static_cast<std::uint8_t>(Truncate(self->Intensity)));
    engine::graphics::Set_Color_Green(&self->Red, static_cast<std::uint8_t>(Truncate(self->Intensity)));
    engine::graphics::Set_Color_Blue(&self->Red, static_cast<std::uint8_t>(Truncate(self->Intensity)));
    return self->Blue;
}
REIMPL_REPLACE(0x140350910, leaf::TextComponentClass_Update_Blink);
extern "C" void* Owned_Component_Method_140350910() noexcept { return reinterpret_cast<void*>(&leaf::TextComponentClass_Update_Blink); }
}
