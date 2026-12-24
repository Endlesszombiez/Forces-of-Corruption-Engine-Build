#include "game/ui/menu_state.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
// Small input/timer helpers. Original names unknown.
#include "game/timing/clock.hpp"
#include <cstddef>
#include <cstdint>
#include "core/hook.hpp"

namespace {
struct InputTimer {
    std::uint8_t Reserved_00[8];
    std::uint32_t LastActivity;
    std::uint8_t Running;
    std::uint8_t PauseWithGlobal;
};
static_assert(offsetof(InputTimer, LastActivity) == 8);
static_assert(offsetof(InputTimer, Running) == 0xc);
static_assert(offsetof(InputTimer, PauseWithGlobal) == 0xd);
void Refresh_Input_Timer(void* object) {
    auto* timer = static_cast<InputTimer*>(object);
    if (timer->Running || (timer->PauseWithGlobal && engine::ui::Main_Menu_Active())) {
        using TimeGetTime = std::uint32_t (*)();
        timer->LastActivity = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
    }
}
REIMPL_REPLACE(0x140022ea0, Refresh_Input_Timer);

struct InputMode {
    std::uint8_t Reserved_00[0x120];
    std::uint8_t Enabled;
    std::uint8_t Suppressed;
};
static_assert(offsetof(InputMode, Enabled) == 0x120);
static_assert(offsetof(InputMode, Suppressed) == 0x121);
void Suppress_Input_Mode(void* object, std::uint8_t suppress) {
    engine::ui::Set_Input_Mode(object,suppress);
}
REIMPL_REPLACE(0x140036d60, Suppress_Input_Mode);
}

namespace engine::application {void Refresh_Demo_Activity(void* p){Refresh_Input_Timer(p);}}
