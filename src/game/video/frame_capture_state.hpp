#pragma once
#include <cstdint>
namespace engine::video {
// Distinct zero-default capture controls, independent of movie playback flags.
// Nonzero Continuous suppresses movie updates; Request clears only after capture.
struct Frame_Capture_State {
 std::uint8_t Continuous=0,Request=0;
 std::uint32_t Number=0;
};
inline Frame_Capture_State& Frame_Capture(){static Frame_Capture_State state;return state;}
}
