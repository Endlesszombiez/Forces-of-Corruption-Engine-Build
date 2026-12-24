#include "core/hook.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include <bit>
namespace
{
struct DriverView
{
    std::uint8_t Unknown[0xff8];
    void *DigitalDriver;
};
static_assert(offsetof(DriverView, DigitalDriver) == 0xff8);
} // namespace
bool leaf::Allocate_Sample_Pool_MB(void *self)
{
    auto *pool = static_cast<audio::StreamSamplePool *>(self);
    // Caller owns the fresh/released lifecycle: the original clears all handles
    // here without releasing them. Partial allocation is a successful pool.
    for (auto &slot : pool->Slots)
        slot.Handle = nullptr;
    pool->Count = 0;
    for (auto &slot : pool->Slots)
    {
        if (!slot.Handle)
        {
            slot.Handle = audio::Allocate_Sample(static_cast<DriverView *>(pool->Owner)->DigitalDriver);
            if (!slot.Handle)
                break;
            ++pool->Count;
        }
    }
    return pool->Count > 0;
}
void leaf::Release_All_Samples_KP(void *self)
{
    auto *pool = static_cast<audio::StreamSamplePool *>(self);
    for (auto &slot : pool->Slots)
    {
        if (!slot.Handle)
            continue;
        audio::End_Sample(slot.Handle);
        // EOS callbacks may change both the handle and key. Reread after End,
        // then again after release, matching the original ownership sequence.
        audio::Release_Sample(slot.Handle);
        const auto key = slot.DataKey;
        slot.Handle = nullptr;
        if (key)
        {
            leaf::Decrement_Hashed_Count_CU(&pool->Cache, key);
            slot.DataKey = 0;
        }
        pool->Count = std::bit_cast<std::int32_t>(std::uint32_t(pool->Count) - 1u);
    }
    pool->Count = 0;
}
REIMPL_REPLACE(0x14022a280, leaf::Allocate_Sample_Pool_MB);
REIMPL_REPLACE(0x14022a3d0, leaf::Release_All_Samples_KP);
