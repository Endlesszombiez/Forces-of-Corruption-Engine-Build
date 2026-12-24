#pragma once
#include <cstdint>

namespace leaf {
// Borrowed 0x18-byte image descriptor: signed channels/width/height at 0/4/8,
// byte pointer at 0x10. These facades retain no storage and do not allocate.
// Span clips inclusive endpoints; reversed spans are outside its input contract.
bool Fill_Image_Row_Span_KE(void* image, std::int32_t x_begin, std::int32_t x_end,
                            std::int32_t y, const float* value); // 0x1407d6270
// Point checks upper bounds only; callers must supply nonnegative coordinates.
bool Set_Image_Pixel_KE(void* image, std::int32_t x, std::int32_t y,
                        const float* color); // 0x1407d62f0
} // namespace leaf
