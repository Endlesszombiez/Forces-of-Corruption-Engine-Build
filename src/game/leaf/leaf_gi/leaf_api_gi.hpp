#pragma once
// Leaf routines in group leaf_gi that other recovered code calls directly.
// The object parameters are untyped; the definition casts them to the layout
// it reads (see leaf_gi_misc.cpp). The original name is unknown.
#include <cstdint>

namespace leaf {

// Fraction of overlap of two objects along `direction` (x, y floats), in
// [0, 1]; 0 when the projection lies outside the summed radii. Uses
// leaf::Abs_Weighted_Pair_Sum for the radii.
float Overlap_Fraction_Along_Axis(const void* first, const void* second, const float* direction);  // 0x14020d980

}  // namespace leaf
