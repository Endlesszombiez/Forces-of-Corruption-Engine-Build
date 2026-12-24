#pragma once
// Leaf routines of group ij that other recovered code calls by address.

#include <cstdint>

namespace leaf {

// 0x140298280: leaf_fe::Is_Third_Farther_From_Origin (anonymous namespace in
// leaf_fe_objects.cpp). The entry point is appended at the end of that file.
bool Is_Third_Farther_From_Origin_Entry(void* origin_ref, void* second_ref, void* third_ref);

}  // namespace leaf
