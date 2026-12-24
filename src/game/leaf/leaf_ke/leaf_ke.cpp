#include "game/camera/effect_parameters.hpp"
// Leaf group ke: byte-image helpers (difference masks, bit operations, colour
// expansion and conversion, row fills and pixel plots, one constructor).
// Original names are unknown; the names describe the behaviour.
// REPORT.txt lists every assigned address and whether it was done or skipped.
//
// ByteImage layout as used by every routine here: Channels at +0, Width at +4,
// Height at +8, Data at +0x10. Data holds Width * Height * Channels bytes, rows
// stored top to bottom, pixels left to right, channels interleaved.

#include "game/foundation/byte_memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ke/image_operations.hpp"
#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_ke/leaf_api_ke.hpp"
#include "game/leaf/leaf_ke/image_pixels.hpp"

namespace {

struct ByteImage {
    std::int32_t Channels_00;
    std::int32_t Width_04;
    std::int32_t Height_08;
    std::uint8_t Unused_0c[4];  // not read by these routines
    std::uint8_t* Data_10;
};
static_assert(sizeof(ByteImage) == 0x18);
static_assert(offsetof(ByteImage, Width_04) == 0x04);
static_assert(offsetof(ByteImage, Height_08) == 0x08);
static_assert(offsetof(ByteImage, Data_10) == 0x10);

// Game allocator: operator new (0x140769c9c) and operator delete (0x140769c94).
std::uint8_t* Allocate_Bytes(std::int64_t size) {
    return static_cast<std::uint8_t*>(game_stl::Game_New(static_cast<std::uint64_t>(size)));
}

// The original passes edx = 1 with the pointer on its delete tail.
void Free_Bytes_With_Flag(std::uint8_t* block) {
    game_stl::Game_Delete(block, std::uint64_t{1});
}

// The original passes only the pointer (rdx is whatever the caller left).
void Free_Bytes(std::uint8_t* block) {
    foundation::Deallocate(block);
}

// memmove (0x14076bd80) and memset (0x14076c430) as the original calls them.
void Move_Bytes(void* destination, const void* source, std::int64_t count) {
    foundation::Move_Bytes( destination, source, static_cast<std::uint64_t>(count));
}

void Fill_Bytes(void* destination, std::int32_t value, std::int64_t count) {
    foundation::Fill_Bytes( destination, value, static_cast<std::uint64_t>(count));
}

// cvttss2si of (value * 255.0f) in single precision; the low byte is stored.
// Out-of-range values give 0x80000000 and so store 0, as the original does.
std::uint8_t Color_Byte(float value) {
    return static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(value * 255.0f)));
}

// ---- 0x1407d46b0: difference to the row above, thresholded -----------------------
// Row 0 is zero (memset of Width bytes, as the original does); every later byte is
// 0xff when pixel - pixel above lies outside [-threshold, threshold], else 0. The mask
// then replaces the image data.
void Vertical_Difference_Mask(ByteImage* image, std::int32_t threshold) {
    const std::int32_t width = image->Width_04;
    const std::int32_t height = image->Height_08;
    const std::int32_t count = height * width;
    std::uint8_t* mask = Allocate_Bytes(count);
    Fill_Bytes(mask, 0, width);
    const std::uint8_t* data = image->Data_10;
    if (height > 1) {
        for (std::int32_t y = 1; y < height; ++y) {
            for (std::int32_t x = 0; x < width; ++x) {
                const std::int32_t i = y * width + x;
                const std::int32_t diff = static_cast<std::int32_t>(data[i]) - static_cast<std::int32_t>(data[i - width]);
                mask[i] = static_cast<std::uint8_t>((diff < -threshold || threshold < diff) ? 0xff : 0);
            }
        }
    }
    Move_Bytes(image->Data_10, mask, count);
    Free_Bytes_With_Flag(mask);
}
REIMPL_REPLACE(0x1407d46b0, Vertical_Difference_Mask);

// ---- 0x1407d47a0: difference to the pixel on the left, thresholded -----------------
// Same thresholding as 0x1407d46b0, but each row starts with a zero byte and compares
// with its left neighbour.
void Horizontal_Difference_Mask(ByteImage* image, std::int32_t threshold) {
    const std::int32_t width = image->Width_04;
    const std::int32_t height = image->Height_08;
    const std::int32_t count = height * width;
    std::uint8_t* mask = Allocate_Bytes(count);
    const std::uint8_t* data = image->Data_10;
    for (std::int32_t y = 0; y < height; ++y) {
        const std::int32_t row = y * width;
        mask[row] = 0;
        for (std::int32_t x = 1; x < width; ++x) {
            const std::int32_t i = row + x;
            const std::int32_t diff = static_cast<std::int32_t>(data[i]) - static_cast<std::int32_t>(data[i - 1]);
            mask[i] = static_cast<std::uint8_t>((diff < -threshold || threshold < diff) ? 0xff : 0);
        }
    }
    Move_Bytes(image->Data_10, mask, count);
    Free_Bytes_With_Flag(mask);
}
REIMPL_REPLACE(0x1407d47a0, Horizontal_Difference_Mask);

// ---- 0x1407d4880: combined vertical and horizontal difference, banded --------------
// The threshold is doubled (2P) and split into thirds (2P / 3, signed division). The
// first pixel of each row, and the first row, use one neighbour; other pixels use the
// sum of both neighbour differences, taken as a byte (wrapped modulo 256). A value
// above 2P becomes 0xff, a value above 2P/3 is kept as is, anything else is 0.
std::uint8_t Classify_Difference(std::int32_t magnitude, std::int32_t doubled, std::int32_t third) {
    if (magnitude > doubled) {
        return 0xff;
    }
    return static_cast<std::uint8_t>(magnitude > third ? magnitude : 0);
}

std::int32_t Absolute_Difference(std::int32_t a, std::int32_t b) {
    const std::int32_t d = a - b;
    return d < 0 ? -d : d;
}

void Neighbour_Difference_Mask(ByteImage* image, std::int32_t threshold) {
    const std::int32_t doubled = threshold * 2;
    const std::int32_t third = doubled / 3;
    const std::int32_t width = image->Width_04;
    const std::int32_t height = image->Height_08;
    const std::int32_t count = height * width;
    std::uint8_t* mask = Allocate_Bytes(count);
    const std::uint8_t* data = image->Data_10;

    mask[0] = 0;
    for (std::int32_t x = 1; x < width; ++x) {
        mask[x] = Classify_Difference(Absolute_Difference(data[x], data[x - 1]), doubled, third);
    }
    for (std::int32_t y = 1; y < height; ++y) {
        const std::int32_t row = y * width;
        mask[row] = Classify_Difference(Absolute_Difference(data[row], data[row - width]), doubled, third);
        for (std::int32_t x = 1; x < width; ++x) {
            const std::int32_t i = row + x;
            const std::int32_t vertical = Absolute_Difference(data[i], data[i - width]);
            const std::int32_t horizontal = Absolute_Difference(data[i], data[i - 1]);
            // The original adds the two magnitudes as bytes, so the sum wraps modulo 256.
            const std::int32_t sum = static_cast<std::uint8_t>(vertical + horizontal);
            mask[i] = Classify_Difference(sum, doubled, third);
        }
    }
    Move_Bytes(image->Data_10, mask, count);
    Free_Bytes_With_Flag(mask);
}
REIMPL_REPLACE(0x1407d4880, Neighbour_Difference_Mask);

// ---- 0x1407d5290: byte-wise AND of two images into a third ----------------------
// Count is Channels * Width * Height of the output. The original's block path only runs
// when the buffers do not overlap; otherwise it is the same byte loop, so one loop covers
// both.
void Image_Bytes_And(ByteImage* first, ByteImage* second, ByteImage* output) {
    const std::int32_t count = output->Channels_00 * output->Width_04 * output->Height_08;
    for (std::int32_t i = 0; i < count; ++i) {
        output->Data_10[i] = static_cast<std::uint8_t>(first->Data_10[i] & second->Data_10[i]);
    }
}
REIMPL_REPLACE(0x1407d5290, Image_Bytes_And);

// ---- 0x1407d5440: byte-wise OR of two images into a third -----------------------
void Image_Bytes_Or(ByteImage* first, ByteImage* second, ByteImage* output) {
    const std::int32_t count = output->Channels_00 * output->Width_04 * output->Height_08;
    for (std::int32_t i = 0; i < count; ++i) {
        output->Data_10[i] = static_cast<std::uint8_t>(first->Data_10[i] | second->Data_10[i]);
    }
}
REIMPL_REPLACE(0x1407d5440, Image_Bytes_Or);

// ---- 0x1407d55f0: flips the image top to bottom ----------------------------------
// The row size is Width * Channels; Height / 2 row pairs are exchanged through a
// temporary row buffer (memmove three times per pair). The temporary is freed without a
// size argument, as in the original.
bool Flip_Image_Vertically(ByteImage* image) {
    const std::int32_t row_bytes = image->Width_04 * image->Channels_00;
    const std::int64_t bytes = row_bytes;
    std::uint8_t* temp = Allocate_Bytes(bytes);
    std::uint8_t* top = image->Data_10;
    std::uint8_t* bottom = image->Data_10 + static_cast<std::int64_t>((image->Height_08 - 1) * row_bytes);
    const std::int32_t pairs = image->Height_08 >> 1;
    for (std::int32_t pair = 0; pair < pairs; ++pair) {
        Move_Bytes(temp, top, bytes);
        Move_Bytes(top, bottom, bytes);
        Move_Bytes(bottom, temp, bytes);
        top += bytes;
        bottom -= bytes;
    }
    Free_Bytes(temp);
    return true;
}
REIMPL_REPLACE(0x1407d55f0, Flip_Image_Vertically);

// ---- 0x1407d56b0: 3- or 4-channel image to one-channel grey ----------------------
// grey = (int)(c0 * 0.222 + c1 * 0.707 + c2 * 0.071) per pixel, summed left to right in
// double precision. Both images must have the same size; the source has 3 or 4 channels
// and the destination 1.
bool Rgb_Image_To_Gray(ByteImage* rgb, ByteImage* gray) {
    if (gray->Width_04 != rgb->Width_04 || gray->Height_08 != rgb->Height_08 ||
        gray->Data_10 == nullptr || rgb->Data_10 == nullptr) {
        return false;
    }
    const std::int32_t channels = rgb->Channels_00;
    if (channels != 3 && channels != 4) {
        return false;
    }
    if (gray->Channels_00 != 1) {
        return false;
    }
    const std::int32_t count = gray->Height_08 * gray->Width_04;
    for (std::int32_t i = 0; i < count; ++i) {
        const std::uint8_t* pixel = rgb->Data_10 + static_cast<std::ptrdiff_t>(i) * channels;
        const double value = static_cast<double>(pixel[0]) * 0.222 + static_cast<double>(pixel[1]) * 0.707 +
                             static_cast<double>(pixel[2]) * 0.071;
        gray->Data_10[i] = static_cast<std::uint8_t>(static_cast<std::int32_t>(value));
    }
    return true;
}
REIMPL_REPLACE(0x1407d56b0, Rgb_Image_To_Gray);

// ---- 0x1407d5910: one-channel image to 3- or 4-channel (grey replicated) ---------
// Each source byte is written to every channel of the matching destination pixel.
bool Gray_Image_To_Rgb(ByteImage* gray, ByteImage* rgb) {
    if (rgb->Width_04 != gray->Width_04 || rgb->Height_08 != gray->Height_08 ||
        rgb->Data_10 == nullptr || gray->Data_10 == nullptr) {
        return false;
    }
    const std::int32_t channels = rgb->Channels_00;
    if (channels != 3 && channels != 4) {
        return false;
    }
    if (gray->Channels_00 != 1) {
        return false;
    }
    const std::int32_t count = rgb->Height_08 * rgb->Width_04;
    std::uint8_t* out = rgb->Data_10;
    const std::uint8_t* src = gray->Data_10;
    for (std::int32_t i = 0; i < count; ++i) {
        const std::uint8_t value = src[i];
        for (std::int32_t channel = 0; channel < channels; ++channel) {
            out[channel] = value;
        }
        out += channels;
    }
    return true;
}
REIMPL_REPLACE(0x1407d5910, Gray_Image_To_Rgb);

// ---- 0x1407d6270: fills a horizontal span of a one-channel image -------------------
// Returns false when the image has no data, is not one channel, or the row or the
// span start is outside the image. The span end is clamped to the last column. The
// original does not check that the span is non-empty: a reversed span passes a negative
// count to memset, so it is kept as is.
bool Fill_Image_Row_Span(ByteImage* image, std::int32_t x_begin, std::int32_t x_end, std::int32_t y,
                         const float* value) {
    if (image->Channels_00 != 1 || image->Data_10 == nullptr || y >= image->Height_08 ||
        x_begin >= image->Width_04 || x_end < 0 || y < 0) {
        return false;
    }
    const std::int32_t start = x_begin >= 0 ? x_begin : 0;
    if (x_end >= image->Width_04) {
        x_end = image->Width_04 - 1;
    }
    const std::int32_t count = x_end - start + 1;
    std::uint8_t* destination = image->Data_10 + (y * image->Width_04 + start);
    Fill_Bytes(destination, Color_Byte(*value), count);
    return true;
}
REIMPL_REPLACE(0x1407d6270, Fill_Image_Row_Span);

// ---- 0x1407d62f0: sets one pixel from a float colour -----------------------------
// Colours are stored per channel (1, 3 or 4 channels). Other channel counts succeed
// without writing. Only the upper bounds of x and y are checked, as in the original.
bool Set_Image_Pixel(ByteImage* image, std::int32_t x, std::int32_t y, const float* color) {
    if (image->Data_10 == nullptr || x >= image->Width_04 || y >= image->Height_08) {
        return false;
    }
    const std::int32_t channels = image->Channels_00;
    const std::int32_t index = (y * image->Width_04 + x) * channels;
    std::uint8_t* pixel = image->Data_10 + index;
    if (channels == 1) {
        pixel[0] = Color_Byte(color[0]);
    } else if (channels == 3) {
        pixel[0] = Color_Byte(color[0]);
        pixel[1] = Color_Byte(color[1]);
        pixel[2] = Color_Byte(color[2]);
    } else if (channels == 4) {
        pixel[0] = Color_Byte(color[0]);
        pixel[1] = Color_Byte(color[1]);
        pixel[2] = Color_Byte(color[2]);
        pixel[3] = Color_Byte(color[3]);
    }
    return true;
}
REIMPL_REPLACE(0x1407d62f0, Set_Image_Pixel);


// ---- 0x1407d60d0: plots the eight points symmetric about (x, y) -------------------
// (x, y) is the centre; p and q are the two offsets. When fill is set, each of the
// eight pixels is written with Set_Image_Pixel, in the original's order. Otherwise four
// spans are filled with Fill_Image_Row_Span: (x-p..x+p, y+q), (x-p..x+p, y-q),
// (x-q..x+q, y+p), (x-q..x+q, y-p). The result is the OR of the eight (or four) results.
// The colour object is released through 0x1401f9440, an empty routine, so no call is made.
std::uint32_t Plot_Octant_Points(ByteImage* image, std::int32_t x, std::int32_t y, std::int32_t p,
                                 std::int32_t q, const float* color, std::uint8_t fill) {
    std::uint32_t result = 0;
    if (fill != 0) {
        result |= Set_Image_Pixel(image, x + p, y + q, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x - p, y + q, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x + p, y - q, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x - p, y - q, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x + q, y + p, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x - q, y + p, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x + q, y - p, color) ? 1u : 0u;
        result |= Set_Image_Pixel(image, x - q, y - p, color) ? 1u : 0u;
    } else {
        result |= Fill_Image_Row_Span(image, x - p, x + p, y + q, color) ? 1u : 0u;
        result |= Fill_Image_Row_Span(image, x - p, x + p, y - q, color) ? 1u : 0u;
        result |= Fill_Image_Row_Span(image, x - q, x + q, y + p, color) ? 1u : 0u;
        result |= Fill_Image_Row_Span(image, x - q, x + q, y - p, color) ? 1u : 0u;
    }
    // 0x1401f9440 (the colour object's release) is an empty routine, so nothing is called.
    return result;
}
REIMPL_REPLACE(0x1407d60d0, Plot_Octant_Points);

}  // namespace

namespace leaf {

bool Flip_Image_Vertically_KE(void* image) {
    return ::Flip_Image_Vertically(static_cast<ByteImage*>(image));
}

void Neighbour_Difference_Mask_KE(void* image, std::int32_t threshold) {
    ::Neighbour_Difference_Mask(static_cast<ByteImage*>(image), threshold);
}

void Image_Bytes_Or_KE(void* first, void* second, void* output) {
    ::Image_Bytes_Or(static_cast<ByteImage*>(first), static_cast<ByteImage*>(second),
                     static_cast<ByteImage*>(output));
}

bool Fill_Image_Row_Span_KE(void* image, std::int32_t x_begin, std::int32_t x_end,
                            std::int32_t y, const float* value) {
    return ::Fill_Image_Row_Span(static_cast<ByteImage*>(image), x_begin, x_end, y, value);
}

bool Set_Image_Pixel_KE(void* image, std::int32_t x, std::int32_t y, const float* color) {
    return ::Set_Image_Pixel(static_cast<ByteImage*>(image), x, y, color);
}

// ---- 0x1407d6400: constructor of a parameter-pointer vector (DynamicVectorRefClass) ----
// Sets the vector, its element pointer and its count/capacity word to zero (the original
// writes the count and capacity as one qword), then stores the vtable.
struct ParameterRefVector {
    void* Vtable_00;
    void* Vector_08;
    std::uint64_t Count_Capacity_10;  // ActiveCount at +0x10, VectorMax at +0x14
};
static_assert(offsetof(ParameterRefVector, Vector_08) == 0x08);
static_assert(offsetof(ParameterRefVector, Count_Capacity_10) == 0x10);

void* Construct_Parameter_Ref_Vector(void* self) {
    auto* object = static_cast<ParameterRefVector*>(self);
    object->Vector_08 = nullptr;
    object->Count_Capacity_10 = 0;
    *static_cast<void***>(self)=engine::camera::Parameter_Vector_Table(true);
    return self;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407d6400, leaf::Construct_Parameter_Ref_Vector);
