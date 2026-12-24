#pragma once
#include "game/ability/callbacks.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/render/global_colors.hpp"
#include "game/statics/msvc_stl.hpp"

namespace engine::abilities {
// These four outcomes use formatted display names. Planet production uses
// the localized three-marker message instead.
template<class... Args>
void Notify_Sabotage(const wchar_t* format, Args... args) {
    const auto notify = Callbacks().Notification;
    if (!notify) return;
    wchar_t buffer[256]{};
    const auto length = leaf::Format_Wide_Counted_IY(buffer, 256, format, args...);
    if (length <= 0 || length >= 256) return;
    game_stl::WString message{};
    message.Capacity = 7;
    leaf::Assign_Wide_Text_TC(&message, buffer, length);
    float color[4];
    leaf::Copy_Float4(color, graphics::Global_Color_Data(graphics::Global_Color::Notification_Text));
    notify(&message, color, nullptr, nullptr, nullptr);
    game_stl::Tidy(&message);
}
}
