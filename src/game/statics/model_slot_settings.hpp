#pragma once
#include <cstdint>

namespace statics {
// Borrowed slot records: any negative index selects current index at +0xa0.
// Callers provide valid storage and indices. Name objects remain borrowed.
// Angles use the original radians-to-degrees factor, float bits 0x42652ee0.
void* Model_Slot_Skybox_Name(void* self, std::int32_t index); // 0x140273190
float Model_Slot_Skybox_Angle_X(void* self, std::int32_t index); // 0x1402731c0
float Model_Slot_Skybox_Angle_Z(void* self, std::int32_t index); // 0x1402731f0
void* Model_Slot_Background_Name(void* self, std::int32_t index); // 0x140273220
float Model_Slot_Background_Angle_X(void* self, std::int32_t index); // 0x140273250
float Model_Slot_Background_Angle_Z(void* self, std::int32_t index); // 0x140273280
} // namespace statics
