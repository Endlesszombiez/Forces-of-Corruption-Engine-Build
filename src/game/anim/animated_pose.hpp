#pragma once
#include <cstdint>
namespace engine::animation {
// Full single-clip evaluator, including alternate animation, visibility,
// adjustments and inverse-bind skin palette. Inputs use recovered ABI layouts.
// Scratch storage belongs to each invocation; no original image state is read.
void Evaluate_Animated_Skeleton(void*,std::uintptr_t,const void*,void*,float);
float Evaluate_Static_Skeleton(void*,std::uintptr_t,const float*);
void* Evaluate_Blended_Skeleton(void*,std::uintptr_t,const float*,void*,float,void*,float,float);
}
