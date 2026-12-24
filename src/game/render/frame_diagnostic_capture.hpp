#pragma once
#include <cstdint>
namespace engine::graphics {
void Capture_Development_Frame(std::uint32_t frame) noexcept;
// Bounded background diagnostics only; the next normal pre-present hook owns capture.
void Request_Development_Stage_Capture();
}
