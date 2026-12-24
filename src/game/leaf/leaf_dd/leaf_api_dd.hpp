#pragma once
// LocomotorCommonClass virtual methods in leaf_dd that other recovered code calls directly.
#include <cstdint>

namespace leaf_dd {
void LocomotorCommonClass_Pop_Queued_If_Marker_Matches(void* self, std::int32_t marker);  // 0x14042ce30
void LocomotorCommonClass_Clear_Queued_If_Marker_Matches(void* self, std::int32_t force);  // 0x14042cfc0
}  // namespace leaf_dd
