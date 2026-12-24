#pragma once
#include <cstdint>
namespace engine::graphics {
std::uint32_t& Display_Timer_Nesting() noexcept;
float Adjust_Display_Timer(std::uint8_t enter) noexcept;
std::uint32_t Enter_Display_Timer() noexcept;
void Leave_Display_Timer() noexcept;
// True means the caller must run the existing client-size/reset orchestration.
bool Process_Activation(std::uintptr_t action) noexcept;
std::uint32_t Leave_Display_Timer_And_Resize();
}
