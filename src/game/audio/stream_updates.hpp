#pragma once
#include <cstddef>
#include <cstdint>
namespace audio {
// Two streams at sound-owner +10. Byte flags and padding follow the recovered layout.
struct MusicStream {
    void* Handle;
    float Volume, TargetVolume, FadeRate;
    std::uint8_t Held, Restart, Padding16[2];
    std::uint32_t State;
    std::uint8_t Padding1c[4];
};
struct MusicStreams {
    void* Owner;
    std::uint8_t Active, Padding09[3];
    std::int32_t PauseDepth;
    std::uint32_t LastTime;
    std::uint8_t Padding14[4];
    MusicStream Current, Next;
};
static_assert(sizeof(MusicStream)==0x20 && offsetof(MusicStream,Held)==0x14 && offsetof(MusicStream,Restart)==0x15);
static_assert(sizeof(MusicStreams)==0x58 && offsetof(MusicStreams,Current)==0x18 && offsetof(MusicStreams,Next)==0x38);
}
