#include "global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstring>

namespace engine::graphics {
namespace {
using Color = std::array<float, 4>;
using Palette = std::array<Color, static_cast<std::size_t>(Global_Color::Count)>;
Palette& Colors() {
    // Function-local initialization is synchronized. Recovered startup entries
    // may arrive after a consumer; they must not overwrite runtime mutations.
    static Palette colors = [] {
        Palette value{};
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Health_Disabled)].data(), 128, 128, 128, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Health_Low)].data(), 255, 32, 32, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Health_Unavailable)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Tactical_Border)].data(), 200, 50, 50, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Tactical_Fill)].data(), 200, 50, 50, 50);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::List_Text)].data(), 200, 200, 200, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Dialog_Text)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Gadget_Shade)].data(), 64, 64, 64, 128);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Frame_Primary)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Background)].data(), 128, 128, 180, 200);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Selected_Secondary)].data(), 255, 100, 100, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Selected_Primary)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Normal_Secondary)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Normal_Primary)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Inactive_Background)].data(), 10, 10, 30, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Highlight)].data(), 200, 200, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Active_Text)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Text)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Primary)].data(), 255, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Edit_Active_Background)].data(), 10, 10, 90, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Notification_Text)].data(), 230, 255, 255, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Overlay_Shade)].data(), 100, 100, 100, 100);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Overlay_Secondary)].data(), 128, 128, 128, 100);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Health_High)].data(), 32, 255, 32, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Health_Medium)].data(), 255, 255, 32, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Selection_Pale)].data(), 255, 255, 128, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Frame_Clear)].data(), 0, 0, 0, 0);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::List_Background)].data(), 0, 0, 0, 168);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Frame_Secondary)].data(), 0, 0, 170, 255);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Tooltip_Background)].data(), 15, 25, 45, 240);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Tooltip_Border)].data(), 51, 113, 190, 200);
        Float4_From_Bytes(value[static_cast<std::size_t>(Global_Color::Tooltip_Text)].data(), 51, 113, 190, 255);
        Float4_Set(value[static_cast<std::size_t>(Global_Color::Overlay_Half_Alpha)].data(), 1, 1, 1, 0.5);
        Float4_Set_One(value[static_cast<std::size_t>(Global_Color::Tutorial_Text)].data());
        return value;
    }();
    return colors;
}
}
float* Global_Color_Data(Global_Color color) {
    return Colors()[static_cast<std::size_t>(color)].data();
}
std::int32_t Initialize_Global_Colors() {
    (void)Colors();
    return 0;
}
float* Health_Color_For_Factor(float factor) {
    if (!(factor >= 0.66f))
        return Global_Color_Data(factor >= 0.33f ? Global_Color::Health_Medium : Global_Color::Health_Low);
    return Global_Color_Data(Global_Color::Health_High);
}
void Set_Tactical_Selection_Colors(const float* color) {
    // Both recovered paths copy before replacing just the fill alpha.
    std::memcpy(Global_Color_Data(Global_Color::Tactical_Fill), color, 16);
    std::memcpy(Global_Color_Data(Global_Color::Tactical_Border), color, 16);
    Global_Color_Data(Global_Color::Tactical_Fill)[3] = 0.2f;
}
}

// Retained entry identities are metadata; storage and lifetime are owned above.
REIMPL_REPLACE(0x140011f40, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140011fc0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140012000, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400120a0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400120e0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400127e0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013660, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013d80, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013dc0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013ee0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013f20, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013f60, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013fa0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013fe0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140014020, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140014060, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400140a0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400140e0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140014120, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140014160, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140017c30, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140018150, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140018680, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140011f80, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140012040, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140011e80, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400124a0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400127b0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013e00, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140018050, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140018090, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x1400180d0, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140018220, engine::graphics::Initialize_Global_Colors);
REIMPL_REPLACE(0x140013630, engine::graphics::Initialize_Global_Colors);
