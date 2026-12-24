#include "lazy_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include <array>
#include <cstdlib>

namespace engine::graphics {
namespace {
template<Lazy_Color kind> float* Color_Data() {
    // Separate template instances keep both the guard and storage independent.
    // The native CRT synchronizes first use without the original image's TLS epoch.
    static std::array<float, 4> color = [] {
        std::array<float, 4> value{};
        if constexpr (kind == Lazy_Color::Command_Line)
            Float4_From_Bytes(value.data(), 255, 128, 128, 128);
        else if constexpr (kind == Lazy_Color::Object_Default)
            Float4_From_Bytes(value.data(), 255, 255, 255, 255);
        else
            Float4_Set_One(value.data());
        return value;
    }();
    return color.data();
}
}
float* Lazy_Color_Data(Lazy_Color color) {
    switch (color) {
    case Lazy_Color::Command_Line: return Color_Data<Lazy_Color::Command_Line>();
    case Lazy_Color::Object_Default: return Color_Data<Lazy_Color::Object_Default>();
    case Lazy_Color::Locomotion: return Color_Data<Lazy_Color::Locomotion>();
    case Lazy_Color::Object_Fade: return Color_Data<Lazy_Color::Object_Fade>();
    case Lazy_Color::Stealth: return Color_Data<Lazy_Color::Stealth>();
    }
    std::abort();
}
void Blend_From_Lazy_Color(float* output, const float* target, float factor, Lazy_Color color) {
    const auto* base = Lazy_Color_Data(color);
    for (unsigned i = 0; i < 4; ++i) {
        const float start = base[i];
        output[i] = (target[i] - start) * factor + start;
    }
}
}
