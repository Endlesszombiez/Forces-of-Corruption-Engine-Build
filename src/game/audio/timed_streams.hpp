#pragma once
#include <cstddef>
#include <cstdint>
namespace audio {
// Two independent crossfade streams. Offsets follow the recovered manager;
// unassigned bytes must survive initialization and teardown.
struct TimedStreamPair {
    std::uintptr_t Owner;
    std::uint8_t Enabled, Padding09[3];
    std::uint32_t Flags;
    std::int32_t Time;
    std::uint8_t Padding14[4];
    void* First;
    std::uint8_t Padding20[8];
    std::int32_t FirstState;
    std::uint8_t FirstFlag, Padding2d[3];
    std::int32_t FirstId;
    std::uint8_t Padding34[4];
    void* Second;
    std::uint8_t Padding40[8];
    std::int32_t SecondState;
    std::uint8_t SecondFlag, Padding4d[3];
    std::int32_t SecondId;
};
static_assert(offsetof(TimedStreamPair, First)==0x18);
static_assert(offsetof(TimedStreamPair, FirstState)==0x28);
static_assert(offsetof(TimedStreamPair, FirstId)==0x30);
static_assert(offsetof(TimedStreamPair, Second)==0x38);
static_assert(offsetof(TimedStreamPair, SecondState)==0x48);
static_assert(offsetof(TimedStreamPair, SecondId)==0x50);
bool Start_Timed_Entry(void* self, std::uintptr_t owner);
// Used by the separate stream-list manager at audio-owner +0xf40.
bool Start_Timed_Entry_Clear_28(void* self, std::uintptr_t owner);
void Close_Stream_Pair(void* self);
bool Stream_Id_Is_Playing(const void* self, std::int32_t id);
struct MilesStreamAPI {
    void* (*Open)(void*, const char*, std::int32_t);
    void (*Start)(void*);
    void (*SetLoops)(void*, std::int32_t);
    void* (*Sample)(void*);
    void (*Pause)(void*, std::int32_t);
    void (*Close)(void*);
    std::int32_t (*Status)(void*);
};
const MilesStreamAPI& Miles_Streams();
} // namespace audio
