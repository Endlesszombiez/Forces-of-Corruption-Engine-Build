#pragma once
#include "game/audio/fixed_bank.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/audio/stream_list.hpp"
#include "game/audio/stream_updates.hpp"
#include <cstddef>
#include <cstdint>
namespace audio {
struct VolumeRamp {float Value,Limit,Rate;std::uint32_t Padding0c,Last;};
static_assert(sizeof(VolumeRamp)==0x14 && offsetof(VolumeRamp,Last)==0x10);
struct FixedChannel {
    void* Sample;std::uint8_t Active,Held,Category2,Padding0b;
    std::int32_t StartsLeft,Priority;std::uint32_t Started;
    float Volume,FadeSeconds,Fade,Pan;
    std::int32_t Rate;std::uint8_t Paused,Padding2d[3];std::int32_t Id,Padding34;void* Buffer;
};
static_assert(sizeof(FixedChannel)==0x40 && offsetof(FixedChannel,Volume)==0x18 && offsetof(FixedChannel,Id)==0x30);
struct AudioFrameState {
    std::uint8_t Enabled,Padding01[3];std::int32_t Pause;
    std::uint8_t Active,Padding09[3];std::uint32_t Last;
    MusicStreams Music;
    FixedSampleBank Fixed;
    StreamSamplePool Dynamic;
    StreamList Ambient;
    VolumeRamp Volumes[4];
    void* Driver;void* Listener;
    float Position[3],Front[3],Up[3],DistanceScale,Scale;
};
static_assert(offsetof(AudioFrameState,Music)==0x10 && offsetof(AudioFrameState,Fixed)==0x68 && offsetof(AudioFrameState,Dynamic)==0x490);
static_assert(offsetof(AudioFrameState,Ambient)==0xf40 && offsetof(AudioFrameState,Volumes)==0xfa0);
static_assert(offsetof(AudioFrameState,Driver)==0xff0 && offsetof(AudioFrameState,Listener)==0xff8 && offsetof(AudioFrameState,Position)==0x1000);
static_assert(offsetof(AudioFrameState,Front)==0x100c && offsetof(AudioFrameState,Up)==0x1018 && offsetof(AudioFrameState,DistanceScale)==0x1024 && sizeof(AudioFrameState)==0x1030);
bool Advance_Volume_Ramp(void* owner,std::uint32_t index,std::int32_t tick);
// Shared process-wide service timestamp, matching the original manager policy.
std::uint32_t& Last_Miles_Service_Tick() noexcept;
}
