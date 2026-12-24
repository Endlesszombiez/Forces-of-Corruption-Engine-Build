#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// Inputs are bottom-up 32-bit DIB rows. A null color source selects monochrome:
// mask then contains height XOR rows followed by height AND rows. Color input
// uses height mask rows. Output is top-down and may have padding between rows.
// Caller supplies valid nonoverlapping storage,aligned pixels and pitch>=width*4.
void Convert_Icon_Cursor_Pixels(void* output,std::size_t pitch,std::uint32_t width,
                               std::uint32_t height,const std::uint32_t* mask,
                               const std::uint32_t* color,std::int32_t overlay) noexcept;
}
