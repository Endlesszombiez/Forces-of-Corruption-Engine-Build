#pragma once
#include <cstdint>
namespace foundation {
// The fixed thirteen engine hardpoint kinds, in the original index order.
// Case-insensitive exact match; null/unknown names return -1. No trimming.
std::int32_t Find_Hardpoint_Type(const char* name);
}
