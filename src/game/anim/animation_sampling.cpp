#include <bit>
#include <cstdint>

#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/anim/animation_clip.hpp"
#include "game/anim/animation_math.hpp"

namespace {

// Rotation words are signed 16-bit values scaled by this float (1 / 32767).
const float kRotationWordScale = std::bit_cast<float>(std::uint32_t{0x38000100});

// Two-key selection used by the sampling routines. A is floor(wrap(t)) and B is
// floor(wrap(t + 1)) over [0, last]; Frac is t - (float)(int)t. With one frame or
// fewer both keys are 0 and Frac is 0.
struct FrameKeys {
    std::int32_t A;
    std::int32_t B;
    float Frac;
};

FrameKeys frame_keys(float t, std::int32_t frame_count) {
    if (frame_count <= 1) return FrameKeys{0, 0, 0.0f};
    const float last = static_cast<float>(frame_count - 1);
    const float frac = t - static_cast<float>(static_cast<std::int32_t>(t));
    const auto a = static_cast<std::int32_t>(wrap_animation_frame(t, 0.0f, last));
    const auto b = static_cast<std::int32_t>(wrap_animation_frame(t + 1.0f, 0.0f, last));
    return FrameKeys{a, b, frac};
}

// Single key used by the auxiliary flag checks.
std::int32_t frame_key(float t, std::int32_t frame_count) {
    if (frame_count <= 1) return 0;
    return static_cast<std::int32_t>(wrap_animation_frame(t, 0.0f, static_cast<float>(frame_count - 1)));
}

// Loads the rotation quaternion of one key from the rotation words (or the track's
// default quaternion when the track has no rotation words).
void load_rotation(const QuantizedAnimation* clip, const QuantizedAnimationRecord* track,
                   std::int32_t key, float* quaternion) {
    const std::uint16_t* words;
    if (track->RotationIndex == 0xffff) {
        words = track->DefaultRotation;
    } else {
        const auto offset = static_cast<std::int32_t>(static_cast<std::uint32_t>(key) *
                                                      static_cast<std::uint32_t>(clip->RotationStride));
        words = clip->RotationWords.data() + (static_cast<std::int64_t>(offset) + track->RotationIndex);
    }
    for (int i = 0; i < 4; ++i) {
        quaternion[i] = static_cast<float>(static_cast<std::int16_t>(words[i])) * kRotationWordScale;
    }
}

// Lerp of a vector3 table between two keys; falls back to element 0 when the
// table length does not match the frame count.
void lerp_vector3(const float* table, std::int32_t count, std::int32_t frame_count,
                  const FrameKeys& keys, float* out) {
    if (count == frame_count) {
        const float* a = table + keys.A * 3;
        const float* b = table + keys.B * 3;
        for (int c = 0; c < 3; ++c) out[c] = (b[c] - a[c]) * keys.Frac + a[c];
    } else {
        for (int c = 0; c < 3; ++c) out[c] = table[c];
    }
}

// Writes the matrix from a quaternion, applies a per-column scale and sets the translation.
void compose_matrix(const float* quaternion, const float* scale, const float* translation, float* out) {
    quaternion_animation_matrix(quaternion, out);
    out[0] = scale[0] * out[0];
    out[1] = scale[1] * out[1];
    out[2] = scale[2] * out[2];
    out[4] = scale[0] * out[4];
    out[5] = scale[1] * out[5];
    out[6] = scale[2] * out[6];
    out[8] = scale[0] * out[8];
    out[9] = scale[1] * out[9];
    out[10] = scale[2] * out[10];
    out[3] = translation[0];
    out[7] = translation[1];
    out[11] = translation[2];
}

}  // namespace

// ---- Quantized clip members. ----

void QuantizedAnimation::Sample_Track(std::int32_t index, float t, float* out_quaternion,
                                      float* out_translation) const {
    const QuantizedAnimationRecord* track = RecordBegin + index;
    FrameKeys keys = frame_keys(t, FrameCount);
    // The original maps the first key to 0 when it equals the last frame.
    if (FrameCount > 1 && keys.A == FrameCount - 1) keys.A = 0;

    float quaternion_a[4];
    float quaternion_b[4];
    load_rotation(this, track, keys.A, quaternion_a);
    load_rotation(this, track, keys.B, quaternion_b);
    interpolate_animation_quaternion(quaternion_a, quaternion_b, keys.Frac, out_quaternion);

    float translation_a[3];
    float translation_b[3];
    decode_quantized_translation(this, track, keys.A, translation_a);
    decode_quantized_translation(this, track, keys.B, translation_b);
    for (int c = 0; c < 3; ++c) {
        out_translation[c] = (translation_b[c] - translation_a[c]) * keys.Frac + translation_a[c];
    }
}
REIMPL_METHOD(0x1401a02d0, QuantizedAnimation, Sample_Track);

// Does nothing when `index` is past the track count (vector length in records).
void QuantizedAnimation::Sample_Matrix(std::int32_t index, float t, float* out_matrix) const {
    const auto count = static_cast<std::int32_t>(RecordBegin?RecordEnd-RecordBegin:0);
    if (index >= count) return;
    float quaternion[4];
    float translation[3];
    Sample_Track(index, t, quaternion, translation);  // virtual, slot 13
    quaternion_animation_matrix(quaternion, out_matrix);
    out_matrix[3] = translation[0];
    out_matrix[7] = translation[1];
    out_matrix[11] = translation[2];
}
REIMPL_METHOD(0x1401a0240, QuantizedAnimation, Sample_Matrix);

// Writes every track's matrix consecutively (12 floats each); the count is
// re-read after each track, through the virtual count (slot 8).
void QuantizedAnimation::Sample_Matrices(float t, float* out) const {
    int count = static_cast<int>(Track_Count());
    if (0 < count) {
        int index = 0;
        do {
            Sample_Matrix(index, t, out + index * 12);  // virtual, slot 12
            ++index;
            count = static_cast<int>(Track_Count());
        } while (index < count);
    }
}
REIMPL_METHOD(0x1401a01c0, QuantizedAnimation, Sample_Matrices);

bool QuantizedAnimation::Auxiliary_Enabled(std::int32_t index, float t) const {
    const std::int32_t key = frame_key(t, FrameCount);
    const QuantizedAnimationRecord* track = RecordBegin + index;
    if (track->Aux68.BitCount == 0) return true;
    const std::uint8_t* bits = track->Aux68.Data;
    return (bits[key >> 3] & (1u << (key & 7))) != 0;
}
REIMPL_METHOD(0x1401a0570, QuantizedAnimation, Auxiliary_Enabled);

// ---- Raw clip members. ----

void RawAnimation::Sample_Track(std::int32_t index, float t, float* out_quaternion,
                                float* out_translation) const {
    const RawAnimationRecord* track = Tracks.Data + index;
    const FrameKeys keys = frame_keys(t, FrameCount);

    const auto* quaternions = static_cast<const float*>(track->Samples[2].Backing);
    if(static_cast<std::int32_t>(track->Samples[2].Count)==FrameCount)
        interpolate_animation_quaternion(quaternions+keys.A*4,quaternions+keys.B*4,keys.Frac,out_quaternion);
    else for(int i=0;i<4;++i)out_quaternion[i]=quaternions[i];
    // Raw channels with a single value remain constant in blend sampling,
    // matching Sample_Matrix rather than indexing beyond their storage.
    lerp_vector3(static_cast<const float*>(track->Samples[0].Backing),
        static_cast<std::int32_t>(track->Samples[0].Count),FrameCount,keys,out_translation);
}
REIMPL_METHOD(0x14019ea50, RawAnimation, Sample_Track);

void RawAnimation::Sample_Matrix(std::int32_t index, float t, float* out_matrix) const {
    if (index >= Tracks.Count) return;
    const RawAnimationRecord* track = Tracks.Data + index;
    const std::int32_t frame_count = FrameCount;
    const FrameKeys keys = frame_keys(t, frame_count);

    const auto* translations = static_cast<const float*>(track->Samples[0].Backing);
    const auto* scales = static_cast<const float*>(track->Samples[1].Backing);
    const auto* quaternions = static_cast<const float*>(track->Samples[2].Backing);

    float translation[3];
    lerp_vector3(translations, static_cast<std::int32_t>(track->Samples[0].Count), frame_count, keys,
                 translation);
    float scale[3];
    lerp_vector3(scales, static_cast<std::int32_t>(track->Samples[1].Count), frame_count, keys, scale);

    float quaternion[4];
    if (static_cast<std::int32_t>(track->Samples[2].Count) == frame_count) {
        interpolate_animation_quaternion(quaternions + keys.A * 4, quaternions + keys.B * 4, keys.Frac,
                                         quaternion);
    } else {
        for (int i = 0; i < 4; ++i) quaternion[i] = quaternions[i];
    }
    compose_matrix(quaternion, scale, translation, out_matrix);
}
REIMPL_METHOD(0x14019e780, RawAnimation, Sample_Matrix);

void RawAnimation::Sample_Matrices(float t, float* out) const {
    int count = static_cast<int>(Track_Count());
    if (0 < count) {
        int index = 0;
        do {
            Sample_Matrix(index, t, out + index * 12);  // virtual, slot 12
            ++index;
            count = static_cast<int>(Track_Count());
        } while (index < count);
    }
}
REIMPL_METHOD(0x14019e700, RawAnimation, Sample_Matrices);

bool RawAnimation::Auxiliary_Enabled(std::int32_t index, float t) const {
    const std::int32_t key = frame_key(t, FrameCount);
    const RawAnimationRecord* track = Tracks.Data + index;
    if (track->Aux70.BitCount == 0) return true;
    const std::uint8_t* bits = track->Aux70.Data;
    return (bits[key >> 3] & (1u << (key & 7))) != 0;
}
REIMPL_METHOD(0x14019eba0, RawAnimation, Auxiliary_Enabled);
