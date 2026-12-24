#include "game/audio/stream_pool.hpp"
#include "core/hook.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include <bit>
#include <cstring>
namespace {
using Pool = audio::StreamSamplePool;
void Clear_Fields(audio::StreamSampleSlot &slot) {
  slot.Active = 0;
  slot.Held = 0;
  slot.Flag = 0;
  std::memset(slot.Parameters, 0, sizeof(slot.Parameters));
  slot.Paused = 0;
  slot.Id = 0;
  slot.DataKey = 0;
}
void Release_Reference(Pool *pool, audio::StreamSampleSlot &slot) {
  // End may run an EOS callback; the current key and handle must be reread.
  if (slot.DataKey &&
      !leaf::Decrement_Hashed_Count_CU(&pool->Cache, slot.DataKey)) {
    auto *head = pool->Cache.Names.Head;
    for (auto *node = head->Next; node != head; node = node->Next)
      Debug_Printf("\tKey = %s; RefCount = %d\n", node->Name.c_str(),
                   node->Value->References);
  }
}
std::int32_t Increment(std::int32_t n) {
  return std::bit_cast<std::int32_t>(std::uint32_t(n) + 1u);
}
} // namespace
bool leaf::Decrement_Hashed_Count_CU(void *self, std::uint64_t key) {
  auto &map = static_cast<audio::StreamSampleCache *>(self)->Identities;
  const auto seed = (std::uint32_t(key) ^ 0xdeadbeefu) & 0x7fffffffu;
  const auto reduced = std::bit_cast<std::int32_t>((seed % 127773u) * 16807u -
                                                   (seed / 127773u) * 2836u);
  const auto hash = reduced < 0 ? std::int64_t(reduced) + 0x7fffffffLL
                                : std::int64_t(reduced);
  auto &bucket = map.Buckets[std::uint64_t(hash) & map.Mask];
  auto *node = bucket.Last;
  if (node == map.Head)
    return false;
  while (key < node->Key) {
    if (node == bucket.First)
      return false;
    node = node->Prev;
  }
  if (key > node->Key)
    return false;
  if (!node)
    node = map.Head;
  if (node == map.Head || node->Value->References <= 0)
    return false;
  --node->Value->References;
  return true;
}
REIMPL_REPLACE(0x14022bab0, leaf::Decrement_Hashed_Count_CU);
bool audio::Clear_Stream_Sample(void *self, std::int32_t index) {
  auto *pool = static_cast<Pool *>(self);
  auto &slot = pool->Slots[index];
  End_Sample(slot.Handle);
  Release_Reference(pool, slot);
  Clear_Fields(slot);
  return true;
}
bool leaf::Reset_Connection_SZ(void *self, std::int32_t index) {
  return audio::Clear_Stream_Sample(self, index);
}
REIMPL_REPLACE(0x14022a9d0, leaf::Reset_Connection_SZ);
void leaf::Reset_Resource_Records_TD(void *self) {
  auto *pool = static_cast<Pool *>(self);
  for (std::int32_t i = 0; i < pool->Count; ++i) {
    auto &slot = pool->Slots[i];
    if (slot.Active == 1) {
      audio::End_Sample(slot.Handle);
      Release_Reference(pool, slot);
      Clear_Fields(slot);
    }
  }
}
REIMPL_REPLACE(0x14022a030, leaf::Reset_Resource_Records_TD);
bool leaf::Is_Stream_Active_BZ(void *self, std::int32_t id) {
  if (!id)
    return false;
  auto *pool = static_cast<Pool *>(self);
  for (std::int32_t i = 0; i < pool->Count; ++i) {
    auto &slot = pool->Slots[i];
    if (slot.Active == 1 && slot.Id == id)
      return slot.Handle && audio::Sample_Status(slot.Handle) != 2;
  }
  return false;
}
REIMPL_REPLACE(0x14022ac10, leaf::Is_Stream_Active_BZ);
void leaf::Pause_Dynamic_Samples(void *self) {
  auto *pool = static_cast<Pool *>(self);
  if (pool->PauseDepth > 0) {
    pool->PauseDepth = Increment(pool->PauseDepth);
    return;
  }
  if (pool->PauseDepth == 0) {
    for (std::int32_t i = 0; i < pool->Count; ++i) {
      auto &slot = pool->Slots[i];
      if (slot.Active == 1) {
        if (slot.Handle)
          audio::Miles_Samples().Stop(slot.Handle);
        slot.Paused = 1;
      }
    }
    pool->PauseDepth = Increment(pool->PauseDepth);
  }
}
REIMPL_REPLACE(0x140229f30, leaf::Pause_Dynamic_Samples);
void leaf::Release_Update_Lock_CU(void *self) {
  auto *pool = static_cast<Pool *>(self);
  auto depth = pool->PauseDepth;
  if (depth > 1) {
    pool->PauseDepth = depth - 1;
    return;
  }
  if (depth == 1) {
    for (std::int32_t i = 0; i < pool->Count; ++i) {
      auto &slot = pool->Slots[i];
      if (slot.Active == 1) {
        slot.Paused = 0;
        if (slot.Held == 0 && slot.Handle)
          audio::Miles_Samples().Resume(slot.Handle);
      }
    }
    depth = std::bit_cast<std::int32_t>(std::uint32_t(pool->PauseDepth) - 1u);
  }
  pool->PauseDepth = depth > 0 ? depth : 0;
}
REIMPL_REPLACE(0x140229fa0, leaf::Release_Update_Lock_CU);
void audio::Hold_Stream_Samples(void *self) {
  auto *pool = static_cast<Pool *>(self);
  for (std::int32_t i = 0; i < pool->Count; ++i) {
    auto &slot = pool->Slots[i];
    if (slot.Active == 1 && slot.Held != 1) {
      if (slot.Handle)
        Miles_Samples().Stop(slot.Handle);
      slot.Held = 1;
    }
  }
}
void audio::Resume_Held_Stream_Samples(void *self) {
  auto *pool = static_cast<Pool *>(self);
  for (std::int32_t i = 0; i < pool->Count; ++i) {
    auto &slot = pool->Slots[i];
    if (slot.Active == 1 && slot.Held != 0) {
      slot.Held = 0;
      if (slot.Paused == 0 && slot.Handle)
        Miles_Samples().Resume(slot.Handle);
    }
  }
}
std::uint64_t leaf::Reset_Record_Blocks_KW(void *self) {
  auto *pool = static_cast<Pool *>(self);
  pool->Index = -1;
  pool->Owner = nullptr;
  pool->Enabled = 0;
  pool->PauseDepth = 0;
  pool->LastTime = 0;
  pool->Count = 0;
  // Storage initialization only; live shutdown uses the clear operations above.
  for (auto &slot : pool->Slots) {
    slot.Handle = nullptr;
    Clear_Fields(slot);
  }
  return 0;
}
REIMPL_REPLACE(0x14022acc0, leaf::Reset_Record_Blocks_KW);
