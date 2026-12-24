#pragma once
#include <cstdint>
namespace engine::graphics {
// Separate from the engine main-thread identity. Zero means no renderer has
// been initialized. Reads may occur on workers; rebinding is coordinated by
// application/device initialization after producers and old work are stopped.
std::uint32_t Render_Thread_Id() noexcept;
bool Is_Render_Thread() noexcept;
void Bind_Render_Thread() noexcept;
// The identity survives device release so pending resources can still be
// destroyed by their renderer. A failed creation/reset never changes it.
}
