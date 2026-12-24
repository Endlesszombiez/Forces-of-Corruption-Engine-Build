#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::ui {
// Original independent defaults;the opener,callback,close and activity alias
// all share these live fields. Scope installation never resets them.
struct Main_Options_State {
 std::uint8_t Active=0;
 std::int32_t Id=-1;
};
static_assert(offsetof(Main_Options_State,Active)==0&&offsetof(Main_Options_State,Id)==4);
inline Main_Options_State& Main_Options() noexcept {static constinit Main_Options_State state;return state;}
void Close_Main_Options();
}
