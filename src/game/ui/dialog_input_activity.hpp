#pragma once
#include <cstdint>
namespace engine::ui {
// Independent zero-default bytes. The scoped exact at<uint8_t> aliases route
// existing producers and consumers to these same mutable fields.
struct Dialog_Input_Activity_State {
 std::uint8_t Game_Options=0,Story_Summary=0;
};
inline Dialog_Input_Activity_State& Dialog_Input_Activity() noexcept {
 static constinit Dialog_Input_Activity_State state;return state;
}
}
