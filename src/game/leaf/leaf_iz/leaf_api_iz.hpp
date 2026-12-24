#pragma once
#include <cstdint>

namespace leaf {
void Quit_Button_Event_IZ(void* event); // 0x140093fc0
// leaf_fu/leaf_fu_render.cpp (0x140177aa0): sets one render state and returns its result.
std::int32_t Set_Render_State_Cached(std::int32_t state, float value);
// leaf_a/float4.cpp (0x1401f9320): copies four floats and returns dst.
float* Copy_Float4(float* dst, const float* src);
}  // namespace leaf
