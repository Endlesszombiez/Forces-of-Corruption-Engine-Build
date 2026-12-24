#pragma once
#include <array>
#include <span>
#include <cstddef>
#include <cstdint>
namespace engine::text {
enum class Embedded_Font : unsigned {Bold,Light,Medium,Stencil};
using Embedded_Font_Data=std::array<std::span<const std::byte>,4>;
const char* Embedded_Font_Name(Embedded_Font);
std::span<const std::byte> Embedded_Font_Bytes(Embedded_Font);
// The no-argument production path reads RCDATA from this module, never the game.
// The explicit data form supports engine resource packages with the same faces.
bool Initialize_Embedded_Fonts();
bool Initialize_Embedded_Fonts(const Embedded_Font_Data&);
// Destroy borrowing drawables and cached raster fonts before removing resources.
// Partial Windows removal failure retains each failed handle for a later retry.
bool Shutdown_Embedded_Fonts();
std::uintptr_t Embedded_Font_Handle(Embedded_Font);
std::uint32_t Embedded_Font_Face_Count(Embedded_Font);
}
