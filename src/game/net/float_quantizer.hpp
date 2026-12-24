#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace net {
// The recovered 16-byte range record, now stored and initialized by the engine.
struct FloatQuantizer {
    float Minimum;
    float Maximum;
    float Step;
    std::int32_t Bits;
};
static_assert(sizeof(FloatQuantizer) == 16);
static_assert(offsetof(FloatQuantizer, Bits) == 12);

// Generic adapters accept the existing range layouts. Encode/decode read only
// the first three floats, so 12-byte range callers remain valid.
void Initialize_Float_Range(void* record, float minimum, float maximum, float requested_step);
std::int64_t Encode_Float_Range(const void* record, float value);
float Decode_Float_Range(const void* record, std::uint32_t index);
float Quantize_Range(void* table, float value, std::int32_t index);

// Fully initialized before first use, including outside the original startup.
// Indices are protocol field IDs (0..11). Configuration occurs before playback.
std::array<FloatQuantizer, 12>& Event_Quantizers();
void Reset_Event_Quantizers();
}  // namespace net
