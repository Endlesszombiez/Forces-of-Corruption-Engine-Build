#pragma once
#include <cstdint>

namespace leaf {
// Borrowed 0x18-byte image descriptor: channels/width/height at 0/4/8,
// pixels at 0x10. Valid positive dimensions and matching storage are required.
// Flip/difference allocate a private temporary before changing image pixels.
bool Flip_Image_Vertically_KE(void* image); // 0x1407d55f0
void Neighbour_Difference_Mask_KE(void* image, std::int32_t threshold); // 0x1407d4880
// Output may alias either complete input buffer; no storage is retained.
void Image_Bytes_Or_KE(void* first, void* second, void* output); // 0x1407d5440
} // namespace leaf
