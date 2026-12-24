#pragma once
#include <cstdint>
namespace engine::graphics {
// End the D3D scene, then unbind target0 followed by depth. Preserve the
// recovered residual result: depth status, else target status, else zero.
std::uintptr_t End_Render_Scene();
}
