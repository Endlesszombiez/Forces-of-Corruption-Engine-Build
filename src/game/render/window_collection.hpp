#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Window_Rect {std::int32_t Left,Top,Right,Bottom;};
struct Window_Record {
    std::uintptr_t Window,Device_Window;
    Window_Rect Outer,Client;
    void* Chain;
};
static_assert(sizeof(Window_Record)==0x38);
static_assert(offsetof(Window_Record,Client)==0x20 && offsetof(Window_Record,Chain)==0x30);
// Renderer callers serialize selection and collection mutations.
std::int32_t Add_Render_Window(std::uintptr_t window);
std::int32_t Remove_Render_Window(std::uintptr_t window);
std::int32_t Select_Render_Window(std::uintptr_t window);
std::int32_t Present_Render_Window();
std::uint64_t Main_Window_Presents() noexcept;
std::int32_t Prepare_Window_Reset();
std::int32_t Restore_Window_Chains();
std::int32_t Clear_Render_Windows();
std::size_t Render_Window_Count();
std::size_t Pending_Window_Count();
const Window_Record* Find_Render_Window(std::uintptr_t window);
}
