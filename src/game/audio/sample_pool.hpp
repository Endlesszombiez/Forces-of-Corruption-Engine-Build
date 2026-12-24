#pragma once
#include <cstddef>
#include <cstdint>
namespace audio
{
// Actual fixed sample storage: all packed fields and padding are retained.
struct SampleSlot
{
    void *Handle;
    std::uint8_t Active, Held, Flag;
    std::uint8_t Padding0b;
    std::uint8_t Parameters[0x20];
    std::uint8_t Paused;
    std::uint8_t Padding2d[3];
    std::int32_t Id;
    std::uint8_t Padding34[4];
    void *FileData;
};
static_assert(sizeof(SampleSlot) == 0x40);
static_assert(offsetof(SampleSlot, Paused) == 0x2c && offsetof(SampleSlot, Id) == 0x30 &&
              offsetof(SampleSlot, FileData) == 0x38);
struct SamplePool
{
    std::uint8_t Padding00[0xc];
    std::int32_t PauseDepth;
    std::uint8_t Padding10[0x18];
    SampleSlot Slots[16];
};
static_assert(sizeof(SamplePool) == 0x428 && offsetof(SamplePool, Slots) == 0x28);
// The slot keeps its Miles handle; file-data ownership is released on clear.
bool Clear_Sample_Slot(void *pool, std::int32_t index);
void Hold_Samples(void *pool);
void Resume_Held_Samples(void *pool);
bool Hold_Sample_Slot(void *pool, std::int32_t index);
} // namespace audio
