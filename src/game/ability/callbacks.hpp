#pragma once
#include <cstdint>

namespace engine::abilities {
// The notification service accepts the five arguments supplied by ability
// consumers. Production uses an adapter to the two-argument priority-text API.
using Notification_Callback = void (*)(void*, void*, const char*, void*, void*);
using Slice_Callback = void (*)(void*, std::uint32_t, float, void*);
using Neutralize_Callback = void (*)(void*, std::uint32_t, void*);
struct Callback_State {
    Notification_Callback Notification{};
    Slice_Callback Slice{};
    Neutralize_Callback Neutralize{};
};
inline Callback_State& Callbacks() noexcept {
    static Callback_State state;
    return state;
}
inline bool Initialize_Callbacks(Notification_Callback notification,
                                 Slice_Callback slice,
                                 Neutralize_Callback neutralize) noexcept {
    auto& state = Callbacks();
    state.Notification = notification;
    state.Slice = slice;
    state.Neutralize = neutralize;
    return true;
}
bool Initialize_Production_Callbacks() noexcept;
}
