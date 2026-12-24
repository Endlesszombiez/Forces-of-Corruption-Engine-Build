#include "game/audio/sample_pool.hpp"
#include "core/hook.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include <bit>
#include <cstring>
bool audio::Clear_Sample_Slot(void *pool, std::int32_t index)
{
    auto &slot = static_cast<SamplePool *>(pool)->Slots[index];
    Miles_Samples().End(slot.Handle);
    foundation::Deallocate(slot.FileData);
    // Original reset clears only these fields, preserving +b,+2d..2f,+34..37.
    slot.FileData = nullptr;
    slot.Active = 0;
    slot.Held = 0;
    slot.Flag = 0;
    std::memset(slot.Parameters, 0, sizeof(slot.Parameters));
    slot.Paused = 0;
    slot.Id = 0;
    return true;
}
REIMPL_REPLACE(0x140228ac0, audio::Clear_Sample_Slot);
void leaf::Suspend_Active_Samples(void *pool)
{
    auto *group = static_cast<audio::SamplePool *>(pool);
    if (group->PauseDepth > 0)
        group->PauseDepth = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(group->PauseDepth) + 1u);
    else if (group->PauseDepth == 0)
    {
        for (auto &slot : group->Slots)
            if (slot.Active == 1)
            {
                audio::Miles_Samples().Stop(slot.Handle);
                slot.Paused = 1;
            }
        group->PauseDepth = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(group->PauseDepth) + 1u);
    }
}
REIMPL_REPLACE(0x140228410, leaf::Suspend_Active_Samples);
void leaf::Resume_Fixed_Samples(void *pool)
{
    auto *group = static_cast<audio::SamplePool *>(pool);
    auto depth = group->PauseDepth;
    if (depth > 1)
    {
        group->PauseDepth = depth - 1;
        return;
    }
    if (depth == 1)
    {
        for (auto &slot : group->Slots)
            if (slot.Active == 1)
            {
                if (slot.Held == 0)
                    audio::Miles_Samples().Resume(slot.Handle);
                slot.Paused = 0;
            }
        depth = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(group->PauseDepth) - 1u);
    }
    group->PauseDepth = depth > 0 ? depth : 0;
}
REIMPL_REPLACE(0x140228480, leaf::Resume_Fixed_Samples);
void audio::Hold_Samples(void *pool)
{
    for (auto &slot : static_cast<SamplePool *>(pool)->Slots)
        if (slot.Active == 1 && slot.Held != 1)
        {
            Miles_Samples().Stop(slot.Handle);
            slot.Held = 1;
        }
}
void audio::Resume_Held_Samples(void *pool)
{
    for (auto &slot : static_cast<SamplePool *>(pool)->Slots)
        if (slot.Active == 1 && slot.Held != 0)
        {
            if (slot.Paused == 0)
                Miles_Samples().Resume(slot.Handle);
            slot.Held = 0;
        }
}
bool audio::Hold_Sample_Slot(void *pool, std::int32_t index)
{
    auto &slot = static_cast<SamplePool *>(pool)->Slots[index];
    if (slot.Held == 1)
        return false;
    Miles_Samples().Stop(slot.Handle);
    slot.Held = 1;
    return true;
}
void leaf::Stop_Finished_Voice_Slots(void *pool)
{
    for (auto &slot : static_cast<audio::SamplePool *>(pool)->Slots)
    {
        std::int32_t counter;
        std::memcpy(&counter, slot.Parameters, sizeof(counter));
        if (counter == 0 && slot.Active == 1 && slot.Held != 1)
        {
            audio::Miles_Samples().Stop(slot.Handle);
            slot.Held = 1;
        }
    }
}
REIMPL_REPLACE(0x140228630, leaf::Stop_Finished_Voice_Slots);
void leaf::Resume_Ready_Samples(void *pool)
{
    for (auto &slot : static_cast<audio::SamplePool *>(pool)->Slots)
    {
        std::int32_t counter;
        std::memcpy(&counter, slot.Parameters, sizeof(counter));
        if (counter == 0 && slot.Active == 1 && slot.Held != 0)
        {
            if (slot.Paused == 0)
                audio::Miles_Samples().Resume(slot.Handle);
            slot.Held = 0;
        }
    }
}
REIMPL_REPLACE(0x140228680, leaf::Resume_Ready_Samples);
bool leaf::Is_Sample_Active_BZ(void *pool, std::int32_t id)
{
    if (!id)
        return false;
    for (auto &slot : static_cast<audio::SamplePool *>(pool)->Slots)
        if (slot.Active == 1 && slot.Id == id)
            return slot.Handle && audio::Sample_Status(slot.Handle) != 2;
    return false;
}
REIMPL_REPLACE(0x140228bf0, leaf::Is_Sample_Active_BZ);
