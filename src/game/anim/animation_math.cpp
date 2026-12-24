#include "game/anim/animation_math.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

#include "core/hook.hpp"

float normalize_constraint_vector(float* vector) {
    const float length = std::sqrt(vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2]);
    if (0.0f < length) {
        const float inverse = 1.0f / length;
        vector[0] = vector[0] * inverse;
        vector[1] = vector[1] * inverse;
        vector[2] = vector[2] * inverse;
    }
    return length;
}
REIMPL_REPLACE(0x140139800, normalize_constraint_vector);

float wrap_animation_frame(float frame, float start, float end) {
    if (end < frame) return std::fmod(frame - end, end - start) + start;
    if (frame < start) frame = end - std::fmod(start - frame, end - start);
    return frame;
}
REIMPL_REPLACE(0x14019f920, wrap_animation_frame);

void quaternion_animation_matrix(const float* q, float* m) {
    // Products and sums are float; the *2.0 and 1.0 - steps are double, as in
    // the original, and each result is rounded back to float on store.
    m[0] = static_cast<float>(1.0 - (q[1] * q[1] + q[2] * q[2]) * 2.0);
    m[1] = static_cast<float>((q[0] * q[1] - q[2] * q[3]) * 2.0);
    m[2] = static_cast<float>((q[3] * q[1] + q[2] * q[0]) * 2.0);
    m[3] = 0.0f;
    m[4] = static_cast<float>((q[2] * q[3] + q[0] * q[1]) * 2.0);
    m[5] = static_cast<float>(1.0 - (q[2] * q[2] + q[0] * q[0]) * 2.0);
    m[6] = static_cast<float>((q[2] * q[1] - q[0] * q[3]) * 2.0);
    m[7] = 0.0f;
    m[8] = static_cast<float>((q[2] * q[0] - q[3] * q[1]) * 2.0);
    m[9] = static_cast<float>((q[2] * q[1] + q[0] * q[3]) * 2.0);
    m[10] = static_cast<float>(1.0 - (q[1] * q[1] + q[0] * q[0]) * 2.0);
    m[11] = 0.0f;
}
REIMPL_REPLACE(0x1402350a0, quaternion_animation_matrix);

void decode_quantized_translation(const QuantizedAnimation* clip,
                                  const QuantizedAnimationRecord* track, std::int32_t frame,
                                  float* out) {
    if (track->TranslationIndex == 0xffff) {
        out[0] = track->Offset28[0];
        out[1] = track->Offset28[1];
        out[2] = track->Offset28[2];
        return;
    }
    // The frame * stride product is a 32-bit multiply, sign-extended, as in the original.
    const std::int32_t stride_product = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(frame) * static_cast<std::uint32_t>(clip->TranslationStride));
    const std::uint64_t index =
        static_cast<std::uint64_t>(track->TranslationIndex) +
        static_cast<std::uint64_t>(static_cast<std::int64_t>(stride_product));
    const std::uint16_t* words = clip->TranslationWords.data() + index;
    const float x = static_cast<float>(words[0]) * track->Scale34[0];
    const float y = static_cast<float>(words[1]) * track->Scale34[1];
    const float z = static_cast<float>(words[2]) * track->Scale34[2];
    out[0] = x + track->Offset28[0];
    out[1] = y + track->Offset28[1];
    out[2] = z + track->Offset28[2];
}
REIMPL_REPLACE(0x1401a1230, decode_quantized_translation);

void interpolate_animation_quaternion(const float* from, const float* to, float t, float* out) {
    float x = to[0];
    float y = to[1];
    float z = to[2];
    float w = to[3];
    if (x * from[0] + y * from[1] + z * from[2] + w * from[3] < 0.0f) {
        x = -x;
        y = -y;
        z = -z;
        w = -w;
    }
    const float ox = (x - from[0]) * t + from[0];
    const float oy = (y - from[1]) * t + from[1];
    const float oz = (z - from[2]) * t + from[2];
    const float ow = (w - from[3]) * t + from[3];

    // Reciprocal square root: Quake-style bit estimate, then two Newton steps.
    const float sum = ((ox * ox + oy * oy) + oz * oz) + ow * ow;
    const float half = sum * 0.5f;
    const std::int32_t estimate_bits =
        static_cast<std::int32_t>(0x5f375a86u - static_cast<std::uint32_t>(std::bit_cast<std::int32_t>(sum) >> 1));
    const float y0 = std::bit_cast<float>(estimate_bits);
    const float y1 = y0 * (1.5f - half * y0 * y0);
    const float y2 = (1.5f - half * y1 * y1) * y1;

    out[0] = y2 * ox;
    out[1] = y2 * oy;
    out[2] = y2 * oz;
    out[3] = y2 * ow;
}
REIMPL_REPLACE(0x140235750, interpolate_animation_quaternion);

void multiply_resource_transforms(const float* input, const float* matrix, float* output) {
    // Three rows of four floats each; x, y, z, w are the row elements.
    for (int row = 0; row < 3; ++row) {
        const float* in = input + row * 4;
        float* out = output + row * 4;
        // Native 140140054/07f/0aa stores each component before reloading
        // the next one's inputs. Preserve that behavior for overlapping buffers.
        out[0] = (matrix[4] * in[1] + matrix[0] * in[0]) + in[2] * matrix[8];
        out[1] = (matrix[5] * in[1] + matrix[1] * in[0]) + in[2] * matrix[9];
        out[2] = (matrix[6] * in[1] + matrix[2] * in[0]) + matrix[10] * in[2];
        // Native 1401400d0/0d5/0d9 adds the two rounded pairs, not four
        // terms left-to-right; this also matters with non-overlapping buffers.
        out[3] = (in[1] * matrix[7] + in[0] * matrix[3]) + (matrix[11] * in[2] + in[3]);
    }
}
REIMPL_REPLACE(0x140140010, multiply_resource_transforms);
