#pragma once
#include <cstdint>
namespace audio {
// Pool/bank storage must be initialized and index within physical capacity.
// These mutate the owned channel parameters; the audio frame applies them to
// Miles with category/master gain, fades and spatial processing.
bool Set_Fixed_Sample_Volume(void* bank,std::int32_t index,float volume) noexcept;
bool Set_3D_Sample_Volume(void* pool,std::int32_t index,float volume) noexcept;
bool Set_3D_Playback_Position(void* pool,std::int32_t playback,const float* position) noexcept;
// This is list membership, independent of pause depth and the queued slot.
bool Has_Listed_Streams(const void* list) noexcept;
}
