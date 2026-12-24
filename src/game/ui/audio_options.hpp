#pragma once
#include <cstdint>
namespace engine::ui {
// Independent original defaults shared by every Audio Options producer/consumer.
struct Audio_Options_State {
 std::uint8_t Active=0;
 std::int32_t Id=-1;
 float Saved_Scales[4]{};
};
inline Audio_Options_State& Audio_Options() noexcept {static constinit Audio_Options_State state;return state;}
}
