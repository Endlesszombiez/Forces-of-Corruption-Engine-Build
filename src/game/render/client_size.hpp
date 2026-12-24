#pragma once
#include <cstdint>
namespace engine::graphics {
// The host supplies its complete device-reset coordinator. No reset is needed
// before device creation. A failed geometry query publishes no partial state.
using Resize_Device_Reset = std::int32_t(*)();
std::int32_t Update_Client_Size(Resize_Device_Reset reset);
}
