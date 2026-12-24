#include "game/net/float_quantizer.hpp"
#include <cmath>
#include <cstring>
#include <immintrin.h>

namespace net {
void Initialize_Float_Range(void* record, float minimum, float maximum, float requested_step) {
    FloatQuantizer result{};
    result.Minimum = minimum;
    result.Maximum = maximum;
    const float ratio = (maximum - minimum) / requested_step - 1.1920928955078125e-07f;
    const float bound = static_cast<float>(std::ceil(static_cast<double>(ratio))) + 1.0f;
    const auto limit = static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(bound)));
    std::uint32_t sum = 0;
    std::int32_t width = 0;
    // At most 32 iterations, including exceptional conversions. This preserves
    // the original unsigned comparison and zero-limit denominator wrap.
    while (sum < limit) { sum = (sum << 1) | 1; ++width; }
    result.Bits = width;
    result.Step = (maximum - minimum) / static_cast<float>(static_cast<std::uint64_t>(sum - 1));
    std::memcpy(record, &result, sizeof(result));
}

std::int64_t Encode_Float_Range(const void* record, float value) {
    float range[3];
    std::memcpy(range, record, sizeof(range));
    const float capped = range[1] < value ? range[1] : value;
    const float clamped = range[0] > capped ? range[0] : capped;
    const float position = (clamped - range[0]) / range[2];
    return _mm_cvttsd_si64(_mm_set_sd(static_cast<double>(position) + 0.5));
}

float Decode_Float_Range(const void* record, std::uint32_t index) {
    float range[3];
    std::memcpy(range, record, sizeof(range));
    const float value = static_cast<float>(static_cast<std::uint64_t>(index)) * range[2] + range[0];
    return std::fabs(value) < range[2] ? 0.0f : value;
}

float Quantize_Range(void* table, float value, std::int32_t index) {
    const auto* range = static_cast<const std::byte*>(table) + static_cast<std::ptrdiff_t>(index) * 16;
    return Decode_Float_Range(range, static_cast<std::uint32_t>(Encode_Float_Range(range, value)));
}

namespace {
std::array<FloatQuantizer, 12> Make_Event_Quantizers() {
    std::array<FloatQuantizer, 12> table{};
    table[0] = {0.0f, 1.0f, 1.0f, 32};
    for (int axis = 1; axis <= 3; ++axis)
        Initialize_Float_Range(&table[axis], -10000.0f, 10000.0f, 0.1f);
    Initialize_Float_Range(&table[4], -1000000.0f, 1000000.0f, 0.1f);
    Initialize_Float_Range(&table[5], 0.0f, 60.0f * 60.0f * 24.0f, 0.01f);
    Initialize_Float_Range(&table[6], -360.0f, 360.0f, 0.1f);
    Initialize_Float_Range(&table[7], 0.0f, 2.0f, 0.1f);
    Initialize_Float_Range(&table[8], 0.0f, 1000000.0f, 0.1f);
    for (int axis = 9; axis <= 11; ++axis)
        Initialize_Float_Range(&table[axis], -360.0f, 360.0f, 0.1f);
    return table;
}
}  // namespace

std::array<FloatQuantizer, 12>& Event_Quantizers() {
    static auto table = Make_Event_Quantizers();
    return table;
}
void Reset_Event_Quantizers() { Event_Quantizers() = Make_Event_Quantizers(); }
}  // namespace net
