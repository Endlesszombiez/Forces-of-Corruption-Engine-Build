#pragma once
#include <cstddef>
#include <cstdint>
namespace audio {
// Pointer-slot callback for normal event kinds 0..3. Distance ties return -1;
// unordered distances return +1, matching the recovered COMISS/JB sequence.
// Unknown kinds and missing spatial attachments retain an explicit boundary:
// the original distance branches can consume unwritten caller stack bytes.
std::int32_t Compare_SFX_Distance(const void* left, const void* right);
// Validate the entire domain before qsort can reorder pointer slots. Records,
// attachments and their types remain borrowed and live throughout the call.
// No stable ordering or exact qsort permutation is promised for distance ties.
void Sort_Spatial_SFX(void** items, std::size_t count);
}
