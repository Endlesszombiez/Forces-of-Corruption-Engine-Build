#pragma once
#include <cstdio>
#include <cstdint>
namespace engine::graphics {
// Releases renderer-owned device resources and the device; retains the API,
// deferred frame resource and pending window records for device recreation.
std::uint32_t Release_Render_Device(std::FILE* report=stderr);
// Ends application rendering, clears deferred ownership, releases the device
// and API. Caller-owned resources remain registered and are reported explicitly.
void Shutdown_Renderer(std::FILE* report=stderr);
}
