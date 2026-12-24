#pragma once
// Skeleton pose binding: the animation attached to a skeleton instance and its rate.
#include <cstddef>
#include <cstdint>

// Only the two fields used by the attach routine are named.
struct SkeletonAttachment {
    std::uint8_t Unrecovered00[0x70];  // +0x00 .. +0x6f not recovered
    void* Animation;                   // +0x70 reference-counted animation, or null
    float Rate;                        // +0x78
};
static_assert(offsetof(SkeletonAttachment, Animation) == 0x70);
static_assert(offsetof(SkeletonAttachment, Rate) == 0x78);

// 140147330. Replaces the attached animation: the old one is released (vtable
// slot 1) and the new one is added (vtable slot 0) when the pointers differ.
// The rate is stored in every case.
void attach_skeleton_animation(SkeletonAttachment* self, void* animation, float rate);
