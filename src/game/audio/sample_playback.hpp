#pragma once
#include "game/audio/sample_cache.hpp"
#include <cstddef>
#include <cstdint>
namespace audio
{
struct SamplePosition3D
{
    float X, Y, Z;
};
struct SampleVoice3D
{
    void *Handle;
    std::uint8_t Active, Flag9, Category, PadB;
    std::int32_t Loop;
    SamplePosition3D Position;
    std::int32_t Priority;
    std::uint32_t Time;
    float Volume, Fade, Multiplier;
    std::uint32_t Pad30;
    float Distance;
    std::int32_t Rate;
    std::uint8_t Paused;
    std::uint8_t Pad3d[3];
    std::int32_t Id;
    std::uint32_t Pad44;
    void *Data;
};
struct SampleDriver3D
{
    std::uint8_t Pad[0x1000];
    SamplePosition3D Position;
    std::uint8_t LastTime0c[0x18];
    float DistanceScale;
};
struct SamplePool3D
{
    SampleDriver3D *Driver;
    std::uint8_t Enabled, Pad9[3];
    std::int32_t Paused;
    std::uint32_t LastTime;
    std::int32_t Count;
    std::uint64_t Pad18;
    SampleVoice3D Voices[32];
    StreamSampleCache Cache;
};
static_assert(sizeof(SampleVoice3D) == 0x50 && offsetof(SampleVoice3D, Position) == 0x10 &&
              offsetof(SampleVoice3D, Priority) == 0x1c && offsetof(SampleVoice3D, Time) == 0x20 &&
              offsetof(SampleVoice3D, Volume) == 0x24 && offsetof(SampleVoice3D, Distance) == 0x34 &&
              offsetof(SampleVoice3D, Rate) == 0x38 && offsetof(SampleVoice3D, Paused) == 0x3c &&
              offsetof(SampleVoice3D, Id) == 0x40 && offsetof(SampleVoice3D, Data) == 0x48);
static_assert(offsetof(SampleDriver3D, Position) == 0x1000 && offsetof(SampleDriver3D, DistanceScale) == 0x1024);
static_assert(offsetof(SamplePool3D, Voices) == 0x20 && offsetof(SamplePool3D, Cache) == 0xa20 &&
              sizeof(SamplePool3D) == 0xab0);
} // namespace audio

namespace audio
{
void Update_3D_Samples(void *pool, std::int32_t now);
}
