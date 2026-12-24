#pragma once
#include "graphics_detail.hpp"
namespace engine::graphics {
struct Hardware_Profile;
struct Desktop_Dimensions {std::int32_t Width=0,Height=0;};
Desktop_Dimensions& Detected_Desktop() noexcept;
// Called at the same display-initialization boundary as the original metrics.
void Capture_Desktop_Dimensions() noexcept;
// Actual device/cached benchmark capture, diagnostic output and native XML match.
bool Capture_And_Match_Hardware_Profile(Hardware_Profile&);
void Apply_Detected_Hardware_Options(Graphics_Detail&);
std::uint32_t Limit_Detail_To_Desktop(Graphics_Detail&) noexcept;
}
