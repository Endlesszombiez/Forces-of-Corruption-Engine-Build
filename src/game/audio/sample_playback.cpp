#include "game/audio/sample_playback.hpp"
#include "core/hook.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/timing/clock.hpp"
#include <bit>
#include <cstring>
#include <memory>
#include <xmmintrin.h>
namespace leaf
{
float Get_Table_Value_Scaled_Entry(void *self, std::uint32_t index)
{
    if (index > 3)
        return 1.0f;
    float value, master;
    auto *bytes = static_cast<const std::uint8_t *>(self);
    std::memcpy(&value, bytes + 0xfa0 + index * 0x14, 4);
    if (index)
    {
        std::memcpy(&master, bytes + 0xfa0, 4);
        value *= master;
    }
    return value;
}
REIMPL_REPLACE(0x14021cf20, leaf::Get_Table_Value_Scaled_Entry);
void *Choose_Voice_TU(void *self, std::int32_t priority, const float *position, std::uintptr_t, std::int32_t *index)
{
    auto *pool = static_cast<audio::SamplePool3D *>(self);
    *index = -1;
    auto distance = [&](const audio::SamplePosition3D &p) {
        auto &listener = pool->Driver->Position;
        float x = p.X - listener.X, y = p.Y - listener.Y, z = p.Z - listener.Z;
        return (x * x + y * y) + z * z;
    };
    const float incoming = distance({position[0], position[1], position[2]});
    std::int32_t best = -1;
    float farthest = 0;
    for (std::int32_t i = 0; i < pool->Count; ++i)
    {
        auto &voice = pool->Voices[i];
        if (!voice.Active)
        {
            *index = i;
            return voice.Handle;
        }
        const float d = distance(voice.Position);
        if (best == -1)
        {
            best = i;
            farthest = d;
        }
        else if (voice.Priority > pool->Voices[best].Priority)
            best = i;
        else if (voice.Priority == pool->Voices[best].Priority && d > farthest)
        {
            best = i;
            farthest = d;
        }
    }
    if (best != -1 && priority <= pool->Voices[best].Priority && farthest > incoming)
    {
        Reset_Connection_SZ(self, best);
        *index = best;
        return pool->Voices[best].Handle;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14022afb0, leaf::Choose_Voice_TU);
std::int32_t Start_3D_Sample_TX(void *self, const void *name, std::int32_t id, std::uintptr_t pass_r9,
                                const float *position, float distance, float volume, std::uint8_t category,
                                std::int32_t priority, std::int32_t loop, float pitch, float fade)
{
    auto *s = static_cast<audio::SamplePool3D *>(self);
    auto *text = static_cast<const game_stl::String *>(name);
    if (!s->Driver || !s->Enabled)
        return -1;
    std::int32_t index = -1;
    void *handle = nullptr;
    for (std::int32_t i = 0; i < s->Count; ++i)
        if (!s->Voices[i].Active)
        {
            index = i;
            handle = s->Voices[i].Handle;
            break;
        }
    if (!handle)
    {
        handle = Choose_Voice_TU(self, priority, position, pass_r9, &index);
        if (!handle)
            return -1;
    }
    // Natural completion can leave an inactive slot owning a cache reference.
    // Release that ownership before reinitializing/reusing its retained handle.
    if (!s->Voices[index].Active && s->Voices[index].Data)
    {
        Reset_Connection_SZ(self, index);
        // Ending a retained sample may dispatch an EOS callback. Use the current
        // slot handle rather than the one captured before that callback.
        if (index >= s->Count || index >= 32)
            return -1;
        handle = s->Voices[index].Handle;
        if (!handle)
            return -1;
    }
    auto *node = audio::Find_Cached_Name(&s->Cache, *text);
    void *data = nullptr;
    if (node)
    {
        node->Value->Stamp = Advance_Sample_Cache_Stamp(&s->Cache);
        data = node->Value->Data;
    }
    if (!data)
    {
        FileClass file(*static_cast<const std::string *>(name));
        if (!file.FileClass::Open(0, false))
        {
            Debug_Printf("SFX3DManagerClass::SFX_Start ERROR: File %s not in megafile.\012", text->c_str());
            return -1;
        }
        auto bytes = static_cast<std::int32_t>(file.FileClass::Size());
        data = foundation::Allocate(static_cast<std::size_t>(static_cast<std::int64_t>(bytes)));
        std::unique_ptr<void, void (*)(void *)> input(data, foundation::Deallocate);
        file.FileClass::Read(data, static_cast<std::uint32_t>(bytes));
        file.FileClass::Close();
        auto *entry = audio::Insert_Cached_Sample(&s->Cache, *text, data, bytes);
        if (entry->Data == data)
            input.release();
        data = entry->Data;
    }
    Call_AIL_Init_Sample_3(handle);
    if (!audio::Miles_Samples().SetFile(handle, data, 0))
    {
        auto *error = audio::Miles_Samples().LastError();
        Debug_Printf("Error: Unable to AIL_set_3D_sample_file() on %s - MSS error '%s'\012", text->c_str(), error);
        return -1;
    }
    if (auto *data_node = audio::Find_Cached_Data(&s->Cache, reinterpret_cast<std::uintptr_t>(data)))
        data_node->Value->References = std::bit_cast<std::int32_t>(std::uint32_t(data_node->Value->References) + 1u);
    else
        Debug_Printf("FX3DManagerClass::SFX_Start ERROR: Couldn't lock sound buffer?! sound = %s\012", text->c_str());
    auto &voice = s->Voices[index];
    voice.Category = category;
    voice.Active = 1;
    voice.Flag9 = 0;
    voice.Loop = loop;
    voice.Paused = s->Paused > 0;
    voice.Priority = priority;
    voice.Time = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
    voice.Volume = fade > 0 ? 0 : volume;
    voice.Fade = fade;
    voice.Multiplier = fade > 0 ? 0.0f : 1.0f;
    voice.Distance = distance;
    voice.Rate = audio::Sample_Rate(handle);
    voice.Id = id;
    voice.Position = {position[0], position[1], position[2]};
    voice.Data = data;
    auto scaled = Get_Table_Value_Scaled_Entry(s->Driver, voice.Category ? 2 : 1);
    Set_Sample_Volume_Pan_Center(handle, (scaled * voice.Volume) * voice.Multiplier);
    audio::Set_Sample_Position(handle, position[0], position[1], position[2]);
    distance = distance * s->Driver->DistanceScale;
    distance = distance > 1.0f ? distance : 1.0f;
    audio::Set_Sample_Distances(handle, 15000.0f, distance); // 0x140805be0
    if (pitch != 1.0f)
        audio::Set_Sample_Rate(handle, _mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(voice.Rate) * pitch)));
    if (!loop)
        audio::Set_Sample_Loops(handle, 0);
    if (!s->Paused)
        audio::Start_Sample(handle);
    return index;
}
REIMPL_REPLACE(0x14022a500, leaf::Start_3D_Sample_TX);
} // namespace leaf

void audio::Update_3D_Samples(void *self, std::int32_t now)
{
    auto *pool = static_cast<SamplePool3D *>(self);
    if (!pool->Paused)
    {
        for (std::int32_t i = 0; i < pool->Count; ++i)
        {
            auto &voice = pool->Voices[i];
            if (!voice.Handle || voice.Active != 1)
                continue;
            if (voice.Fade > 0 && voice.Multiplier < 1)
            {
                auto elapsed = std::uint32_t(now) - pool->LastTime;
                if (elapsed <= 1)
                    elapsed = 1;
                float step = static_cast<float>(elapsed) / (voice.Fade * 1000.0f);
                voice.Multiplier = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(step + voice.Multiplier), _mm_set_ss(1.0f)));
            }
            auto factor = leaf::Get_Table_Value_Scaled_Entry(pool->Driver, voice.Category ? 2 : 1);
            Set_Sample_Volume_Pan(voice.Handle, (factor * voice.Volume) * voice.Multiplier, 0.5f);
            Set_Sample_Position(voice.Handle, voice.Position.X, voice.Position.Y, voice.Position.Z);
            if (Sample_Status(voice.Handle) == 2)
            {
                if (voice.Loop)
                {
                    voice.Loop = std::bit_cast<std::int32_t>(std::uint32_t(voice.Loop) - 1u);
                    if (voice.Loop <= 0)
                    {
                        voice.Active = 0;
                        continue;
                    }
                }
                Start_Sample(voice.Handle);
            }
        }
    }
    pool->LastTime = std::uint32_t(now);
}
REIMPL_REPLACE(0x140229da0, audio::Update_3D_Samples);
