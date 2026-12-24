#pragma once
#include "game/audio/sample_cache.hpp"
#include <cstddef>
#include <cstdint>
namespace audio {
struct StreamSampleSlot {
  void *Handle;
  std::uint8_t Active, Held, Flag, Padding0b;
  std::uint8_t Parameters[0x30];
  std::uint8_t Paused, Padding3d[3];
  std::int32_t Id;
  std::uint8_t Padding44[4];
  std::uint64_t DataKey;
};
struct StreamSamplePool {
  void *Owner;
  std::uint8_t Enabled, Padding09[3];
  std::int32_t PauseDepth;
  std::uint32_t LastTime;
  std::int32_t Count;
  std::int64_t Index;
  StreamSampleSlot Slots[32];
  StreamSampleCache Cache;
};
static_assert(sizeof(CachedSample) == 0x18 &&
              offsetof(CachedSample, References) == 0x10);
static_assert(sizeof(CachedName) == 0x38 &&
              offsetof(CachedName, Value) == 0x30);
static_assert(sizeof(CachedIdentity) == 0x20 &&
              offsetof(CachedIdentity, Value) == 0x18);
static_assert(sizeof(SampleCacheMap<CachedIdentity>) == 0x40);
static_assert(offsetof(StreamSampleCache, Identities) == 0x48 &&
              offsetof(StreamSampleCache, Stamp) == 0x88);
static_assert(sizeof(StreamSampleSlot) == 0x50 &&
              offsetof(StreamSampleSlot, Paused) == 0x3c &&
              offsetof(StreamSampleSlot, DataKey) == 0x48);
static_assert(offsetof(StreamSamplePool, Count) == 0x14 &&
              offsetof(StreamSamplePool, Slots) == 0x20 &&
              offsetof(StreamSamplePool, Cache) == 0xa20 &&
              sizeof(StreamSamplePool) == 0xab0);
// Requires a constructed cache. Close retains cached bytes for a later restart.
const char* Sample_Pool_Archive() noexcept;
void Close_Sample_Pool(void* pool);
bool Clear_Stream_Sample(void *pool, std::int32_t index);
void Hold_Stream_Samples(void *pool);
void Resume_Held_Stream_Samples(void *pool);
} // namespace audio
