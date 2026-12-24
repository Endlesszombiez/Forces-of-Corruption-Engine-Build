#include "game/render/window_state.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
Window_State& Windows() noexcept {static Window_State state;return state;}
bool Vsync_Enabled() noexcept {return (*Display_Field<std::uint8_t>()?*Display_Field<std::uint32_t,0x40>():*Display_Field<std::uint32_t,0x88>())!=0x80000000u;}
void Set_Vsync_Enabled(std::uint8_t enabled) noexcept {
 const auto value=(std::uint32_t{enabled}^1u)<<31;
 *Display_Field<std::uint32_t,0x88>()=value;
 *Display_Field<std::uint32_t,0x40>()=value;
}
}
namespace leaf {
void* Display_Configuration_Address(){return engine::graphics::Display_Field<void>();}
REIMPL_REPLACE(0x140176550,leaf::Display_Configuration_Address);
std::uint8_t Is_Render_Windowed() {return *engine::graphics::Windowed_Field();}
REIMPL_REPLACE(0x1401766d0,leaf::Is_Render_Windowed);
}

REIMPL_REPLACE(0x14013d3b0,leaf::Is_Render_Windowed);
REIMPL_REPLACE(0x14013ef10,leaf::Is_Render_Windowed);
REIMPL_REPLACE(0x14013ee30,leaf::Display_Configuration_Address);
