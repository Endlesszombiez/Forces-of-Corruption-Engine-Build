#pragma once
#include <cstddef>
#include <cstdio>
#include <cstdint>
namespace game {
void* Construct_Signal_Generator(void* self); // 0x140240610
void Destroy_Signal_Generator(void* self); // 0x140240640
void* Construct_Perceptual_Evaluator(void* self); // 0x14064c900
void Destroy_Perceptual_Evaluator_Contents(void* self); // Internal lifetime completion.
void Destroy_Perceptual_Evaluator(void* self); // 0x14064c9a0
void Run_Perceptual_Evaluator_Selftest(FILE* output);
}
