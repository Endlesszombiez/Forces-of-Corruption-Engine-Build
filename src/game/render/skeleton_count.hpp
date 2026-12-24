#pragma once
#include <cstdint>
namespace engine::graphics {
// Original 145fa0: unsigned dword at skeleton+8; no null policy.
std::uint32_t Skeleton_Count(const void*);
// Original 12d410: forward through model+e8 to the same getter.
std::uint32_t Model_Skeleton_Count(const void*);
}
