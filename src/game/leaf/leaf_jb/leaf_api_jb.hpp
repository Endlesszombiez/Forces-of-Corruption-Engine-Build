#pragma once

// Entry points of routines recovered in leaf_jb that other leaf groups call
// through reimpl::call. Each is defined in leaf_jb.cpp with the same ABI.

#include <cstdint>

namespace leaf {

// 0x14025b880 (leaf_jb/leaf_jb.cpp): float ratio of the object's int at +0xc
// (plus a rounded probe when a flag is set) over a second probe; null object gives 0.0f.
float Field_Over_Probe_Ratio(void* self, std::uint8_t adjust_flag, std::uint8_t adjust_flag2);  // 0x14025b880

}  // namespace leaf
