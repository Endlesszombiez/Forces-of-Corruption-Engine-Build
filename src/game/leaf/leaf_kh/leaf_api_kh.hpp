#pragma once

// Entry points of leaf group kh. Each one is registered in leaf_kh.cpp at the
// address given in the trailing comment; `self` is the untyped object pointer.

#include <cstdint>

namespace leaf {

bool Ensure_Texture_And_Buffer_Size(void* self, std::int32_t width, std::int32_t height);  // 0x1407dc330
void Get_Corner_Center_Radius(void* self, float* out);                                     // 0x1407dcbc0
bool Clear_Flag_And_Forward_Release(void* self, void* other);                              // 0x1407dccc0
bool Release_Children_Or_Forward_To_Owner(void* self);                                     // 0x1407dd2f0
void Set_Block_Pair_100(void* self, const void* first, const void* second);                // 0x1407dd410
void Set_Corners_And_Notify_Children(void* self, const float* first, const float* second); // 0x1407dd470
std::int64_t Call_Children_Slot8_With_Arg(void* self, std::uintptr_t arg);                 // 0x1407dd620
void Reset_Sentinel_Bounds(std::uintptr_t unused, float* out);                             // 0x1407de490
void Set_Transform_C8_12(void* self, const std::uint32_t* values);                         // 0x1407de700
void Min_Max_Record_XY(void* self, std::uintptr_t arg, float* min_out, float* max_out);    // 0x1407de790

}  // namespace leaf
