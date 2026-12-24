#include "frame_completion.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
namespace {
// The full engine retains its existing device-loss recovery coordinator.
// Binding this callback does not initialize frame-resource ownership.
const bool recovery_bound=[](){engine::graphics::Set_Frame_Recovery(&leaf::Reset_D3D_Device_ZG);return true;}();
}
