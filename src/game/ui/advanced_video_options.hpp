#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::ui {
// Original independent defaults;all producer,callback,close and dirty accesses
// share these fields. In particular Dirty begins at one before the opener.
struct Advanced_Video_Options_State {
 std::uint8_t Active=0;
 std::int32_t Id=-1;
 std::uint8_t Initial_Windowed=1,Dirty=1;
};
static_assert(sizeof(Advanced_Video_Options_State)==12&&offsetof(Advanced_Video_Options_State,Active)==0&&offsetof(Advanced_Video_Options_State,Id)==4&&offsetof(Advanced_Video_Options_State,Initial_Windowed)==8&&offsetof(Advanced_Video_Options_State,Dirty)==9);
inline Advanced_Video_Options_State& Advanced_Video_Options() noexcept {static constinit Advanced_Video_Options_State state;return state;}
void Close_Advanced_Video_Options();
}
