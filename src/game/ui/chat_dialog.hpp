#pragma once
#include <cstdint>
namespace engine::ui {
// Independent process-owned globals,shared by chat open/input/dismiss/close.
struct Chat_Dialog_State {
 std::uint8_t Active=0,Team_Only=0;
 std::int32_t Id=-1;
};
inline Chat_Dialog_State& Chat_Dialog() noexcept {static constinit Chat_Dialog_State state;return state;}
void Close_Chat_Dialog();
}
