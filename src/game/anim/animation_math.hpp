#pragma once
// Float math used by animation sampling and skeleton transforms. Operand
// order and float/double promotion follow the original disassembly: products
// and sums stay float; a double is introduced only where the original used a
// double literal (quaternion to matrix).
#include "game/anim/animation_clip.hpp"

// 140139800. Normalizes a 3-vector in place when its length is positive and
// returns the length before normalization.
float normalize_constraint_vector(float* vector);

// 14019f920. Wraps `frame` into [start, end) with period (end - start), using
// the C fmod (exact for finite inputs).
float wrap_animation_frame(float frame, float start, float end);

// 1402350a0. Expands a unit quaternion (x, y, z, w) into the 3x3 rotation
// matrix in elements 0,1,2 | 4,5,6 | 8,9,10, with elements 3, 7 and 11 set to 0.
void quaternion_animation_matrix(const float* quaternion, float* matrix);

// 1401a1230. Decodes one track's translation at a frame: unquantized base
// (Offset28) when the translation index is 0xffff, otherwise three u16 words
// at TranslationIndex + frame * stride, scaled by Scale34 and offset by Offset28.
void decode_quantized_translation(const QuantizedAnimation* clip,
                                  const QuantizedAnimationRecord* track, std::int32_t frame,
                                  float* out);

// 140235750. Normalized lerp between two quaternions: `to` is negated when its
// dot with `from` is negative, the blend is renormalized with one reciprocal
// square root refined by two Newton steps (all single precision).
void interpolate_animation_quaternion(const float* from, const float* to, float t, float* out);

// 140140010. Applies a 3x4 transform to three 4-float rows (the rows at `input`
// stride 16 bytes) and writes three 4-float rows to `output`.
void multiply_resource_transforms(const float* input, const float* matrix, float* output);
