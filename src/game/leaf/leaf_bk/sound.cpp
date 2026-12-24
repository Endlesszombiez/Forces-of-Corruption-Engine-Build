// Original names unknown. Partial sound-system layouts recovered from callers
// in the global sound manager and the original Miles import operations.
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include <cstddef>
#include <cstdint>
#include <list>
#include <string>
#include <unordered_map>
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"

namespace {
struct SoundOwner {
    std::uint8_t Unknown[0xff0];
    void* Driver;
};
static_assert(offsetof(SoundOwner, Driver) == 0xff0);
struct FixedSample {
    void* Handle;
    std::uint8_t Active;
    std::uint8_t Held;
    std::uint8_t UnknownA[0xe];
    float Volume;
    float Unknown1c;
    float Attenuation;
    float Pan;
    std::uint8_t Unknown28[4];
    std::uint8_t Paused;
    std::uint8_t Unknown2d[0x13];
};
static_assert(sizeof(FixedSample) == 0x40);
static_assert(offsetof(FixedSample, Volume) == 0x18);
static_assert(offsetof(FixedSample, Attenuation) == 0x20);
static_assert(offsetof(FixedSample, Pan) == 0x24);
static_assert(offsetof(FixedSample, Paused) == 0x2c);
struct FixedSampleGroup {
    std::uint8_t Unknown[0xc];
    std::int32_t PauseDepth;
    std::uint8_t Unknown10[0x18];
    FixedSample Samples[16];
};
static_assert(offsetof(FixedSampleGroup, PauseDepth) == 0xc);
static_assert(offsetof(FixedSampleGroup, Samples) == 0x28);
static_assert(sizeof(FixedSampleGroup) == 0x428);
struct DynamicSample {
    void* Handle;
    std::uint8_t Active;
    std::uint8_t Unknown9[0x1b];
    float Volume;
    float Unknown28;
    float Attenuation;
    std::uint8_t Unknown30[0xc];
    std::uint8_t Paused;
    std::uint8_t Unknown3d[0x13];
};
static_assert(sizeof(DynamicSample) == 0x50);
static_assert(offsetof(DynamicSample, Volume) == 0x24);
static_assert(offsetof(DynamicSample, Attenuation) == 0x2c);
static_assert(offsetof(DynamicSample, Paused) == 0x3c);
struct DynamicSampleGroup {
    std::uint8_t Unknown[0xc];
    std::int32_t PauseDepth;
    std::uint32_t LastTime;
    std::int32_t SampleCount;
    std::uint8_t Unknown18[8];
    DynamicSample Samples[32];
};
static_assert(offsetof(DynamicSampleGroup, PauseDepth) == 0xc);
static_assert(offsetof(DynamicSampleGroup, SampleCount) == 0x14);
static_assert(offsetof(DynamicSampleGroup, Samples) == 0x20);
static_assert(sizeof(DynamicSampleGroup) == 0xa20);
struct SampleCacheEntry {
    void* Data;
    std::int32_t Bytes;
    std::int32_t Stamp;
};
static_assert(offsetof(SampleCacheEntry, Stamp) == 0xc);
using SampleCacheMap = std::unordered_map<std::string, SampleCacheEntry*>;
static_assert(sizeof(SampleCacheMap) == 0x40);
struct SampleCache {
    std::uint8_t Unknown[8];
    SampleCacheMap Entries;
    std::uint8_t Unknown48[0x40];
    std::int32_t Stamp;
};
static_assert(offsetof(SampleCache, Entries) == 8);
static_assert(offsetof(SampleCache, Stamp) == 0x88);
struct MusicStream {
    void* Handle;
    float Volume;
    float TargetVolume;
    float FadeRate;
    std::uint8_t Held;
    std::uint8_t Restart;
    std::uint8_t Unknown16[2];
    std::uint32_t State;
    std::uint8_t Unknown1c[4];
};
static_assert(sizeof(MusicStream) == 0x20);
static_assert(offsetof(MusicStream, Held) == 0x14);
static_assert(offsetof(MusicStream, State) == 0x18);
struct MusicStreams {
    SoundOwner* Owner;
    std::uint8_t Active;
    std::uint8_t Unknown9[3];
    std::int32_t PauseDepth;
    std::uint32_t LastTime;
    std::uint8_t Unknown14[4];
    MusicStream Current;
    MusicStream Next;
};
static_assert(offsetof(MusicStreams, Active) == 8);
static_assert(offsetof(MusicStreams, PauseDepth) == 0xc);
static_assert(offsetof(MusicStreams, LastTime) == 0x10);
static_assert(offsetof(MusicStreams, Current) == 0x18);
static_assert(offsetof(MusicStreams, Next) == 0x38);
static_assert(sizeof(MusicStreams) == 0x58);
struct AmbientStream {
    std::int32_t Id;
    std::uint8_t Unknown4[4];
    void* Handle;
    float Volume;
    float TargetVolume;
    float FadeRate;
    float Pan;
};
static_assert(offsetof(AmbientStream, Handle) == 8);
static_assert(offsetof(AmbientStream, Volume) == 0x10);
static_assert(offsetof(AmbientStream, Pan) == 0x1c);
using AmbientList = std::list<AmbientStream*>;
static_assert(sizeof(AmbientList) == 0x10);
struct AmbientStreams {
    SoundOwner* Owner;
    std::uint8_t Active;
    std::uint8_t Unknown9[0xf];
    AmbientList Streams;
    std::uint8_t Unknown28[8];
    std::int32_t QueueIndex;
    std::uint8_t Unknown34[4];
    void* QueuedHandle;
    float QueuedVolume;
    float QueuedTargetVolume;
    float QueuedFadeRate;
    float QueuedPan;
    std::uint32_t QueuedState;
    std::uint32_t QueuedMode;
    std::uint16_t QueuedFlags;
};
static_assert(offsetof(AmbientStreams, Streams) == 0x18);
static_assert(offsetof(AmbientStreams, QueueIndex) == 0x30);
static_assert(offsetof(AmbientStreams, QueuedHandle) == 0x38);
static_assert(offsetof(AmbientStreams, QueuedVolume) == 0x40);
static_assert(offsetof(AmbientStreams, QueuedTargetVolume) == 0x44);
static_assert(offsetof(AmbientStreams, QueuedFadeRate) == 0x48);
static_assert(offsetof(AmbientStreams, QueuedPan) == 0x4c);
static_assert(offsetof(AmbientStreams, QueuedState) == 0x50);
static_assert(offsetof(AmbientStreams, QueuedMode) == 0x54);
static_assert(offsetof(AmbientStreams, QueuedFlags) == 0x58);
using SampleControl = void (*)(void*);
using StreamPause = void (*)(void*, std::int32_t);
using SampleVolumePan = void (*)(void*, float, float);
using StreamStatus = std::int32_t (*)(void*);

std::int32_t Increment(std::int32_t value) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 1u);
}
void Reset_Stream(MusicStream& stream) {
    stream.Handle = nullptr;
    stream.Volume = 0.0f;
    stream.TargetVolume = 0.0f;
    stream.FadeRate = 0.0f;
    stream.Held = 0;
    stream.Restart = 0;
    stream.State = 0;
}
}

namespace leaf {



























}