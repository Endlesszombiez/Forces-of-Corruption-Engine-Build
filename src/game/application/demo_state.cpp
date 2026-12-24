#include "demo_state.hpp"
namespace engine::application {
Demo_State& Demo() noexcept{static Demo_State state;return state;}
}
