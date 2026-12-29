#pragma once
#include <cstdint>

namespace engine::graphics::frame_metrics {
// Only the render owner may open a sample. Capture GPU and pixel data in
// separate diagnostic runs so neither affects the timed presentation trace.
void Begin(std::uint32_t sync) noexcept;
std::uint32_t Current_Id() noexcept;
void Before_Present() noexcept;
void Presented(std::int32_t status) noexcept;
void Finish() noexcept;
void Reset() noexcept;
}
