#pragma once
// Narrow interface for mode and display transitions. Keep native headers
// and packet internals private to the renderer.
namespace engine::graphics::frames {
void Complete(const char* reason) noexcept;
void End_Generation(const char* reason);
// For a validated save only. A drain can dispose of cancelled work on a
// lost device without leaving it ready to replace a live campaign.
bool Ready_For_Load() noexcept;
bool Before_Display_Change() noexcept;
// Owner-side static geometry reads bypass the device proxy. Wait for an
// outstanding draw, without presenting or flushing a capture in progress.
long Before_Mesh_Read() noexcept;
void Invalidate_Window_Output() noexcept;
// Window owner only. Even input consumed by IME invalidates a retained HUD.
inline thread_local unsigned long long input_revision=0;
}
