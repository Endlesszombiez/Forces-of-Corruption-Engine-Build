#pragma once
// Narrow interface for mode and display transitions. Keep native headers
// and packet internals private to the renderer.
namespace engine::graphics::frames {
void Complete(const char* reason) noexcept;
void End_Generation(const char* reason);
bool Before_Display_Change() noexcept;
void Invalidate_Window_Output() noexcept;
}
