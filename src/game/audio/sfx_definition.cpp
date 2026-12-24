#include "game/audio/sfx_definition.hpp"
#include "core/hook.hpp"
#include "game/foundation/string_records.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include <algorithm>
#include <cstring>
#include <utility>
void audio::Initialize_SFX_Definition(void *self, std::int32_t id)
{
    auto *s = static_cast<audio::SFXDefinition *>(self);

    auto empty = [](game_stl::String &t) {
        t.Pointer = nullptr;
        t.Size = 0;
        t.Capacity = 15;
    };

    empty(s->Name);
    s->Id = id;
    for (auto &v : s->Strings)
        v = {nullptr, nullptr, nullptr};
    empty(s->Text);

    s->Mode = 3;
    s->Volume = 100;
    s->Priority = 1;
    s->Delay = 0;
    s->Interval = 0;
    s->FlagC4 = 1;
    s->MinVolume = 100;
    s->MaxVolume = 100;
    s->MinPitch = 100;
    s->MaxPitch = 100;
    s->MinPan = 50;
    s->MaxPan = 50;
    s->MinA = 0;
    s->MaxA = 0;
    s->MinB = 0;
    s->MaxB = 0;
    s->Radius = 300;
    empty(s->EventName);
    s->EventHash = 0;
    s->NameHash = 0;
    s->Flags = 0x100;
    s->Flag50 = 0;
    s->FlagE0 = 0;

    ::new (static_cast<void *>(&s->Event)) SFXEventReferenceClass;

    s->Text.Size = 0;
    (s->Text.Capacity >= 16 ? s->Text.Pointer : s->Text.Buffer)[0] = 0;

    for (auto &v : s->Strings)
    {
        for (auto *t = v.First; t != v.Last; ++t)
            game_stl::Tidy(t);
        v.Last = v.First;
    }

    s->EventName.Size = 0;
    (s->EventName.Capacity >= 16 ? s->EventName.Pointer : s->EventName.Buffer)[0] = 0;
}
void audio::Normalize_SFX_Definition(void *self)
{
    auto *s = static_cast<SFXDefinition *>(self);
    s->Mode = std::clamp<std::uint8_t>(s->Mode, 1, 5);

    // MAXSS selects the second operand (zero) for NaN as well as a nonpositive input.

    s->Delay = s->Delay > 0 ? s->Delay : 0;
    s->Volume = std::min<std::uint8_t>(s->Volume, 100);
    s->Interval = s->Interval > 0 ? s->Interval : 0;
    s->Priority = std::max<std::int8_t>(s->Priority, -1);
    s->FlagC4 = std::max<std::int8_t>(s->FlagC4, 0);

    const auto minVolume = std::min<std::uint8_t>(s->MinVolume, 100);
    const auto maxVolume = std::min<std::uint8_t>(s->MaxVolume, 100);
    s->MinVolume = std::min(minVolume, maxVolume);
    s->MaxVolume = maxVolume;

    const auto minPitch = std::clamp<std::uint8_t>(s->MinPitch, 50, 200);
    const auto maxPitch = std::min<std::uint8_t>(s->MaxPitch, 200);
    s->MinPitch = std::min(minPitch, maxPitch);
    s->MaxPitch = maxPitch;

    const auto minPan = std::min<std::uint8_t>(s->MinPan, 100);
    const auto maxPan = std::min<std::uint8_t>(s->MaxPan, 100);
    s->MinPan = std::min(minPan, maxPan);
    s->MaxPan = maxPan;

    s->MinA = std::min(s->MinA, s->MaxA);
    s->MinB = std::min(s->MinB, s->MaxB);
    s->Radius = s->Radius > 0 ? s->Radius : 0;

    if (s->EventName.Size)
        s->EventHash = leaf::crc32_bytes_Entry(s->EventName.c_str(), static_cast<std::uint32_t>(s->EventName.Size), 0);
}
void leaf::Destroy_Named_Sound_Owner_KS(void *object)
{
    auto *self = static_cast<audio::SFXDefinition *>(object);
    audio::Destroy_SFX_Reference(&self->Event);
    game_stl::Tidy(&self->EventName);
    for (int i = 3; i >= 0; --i)
        foundation::Destroy_String_Records(&self->Strings[i]);
    game_stl::Tidy(&self->Text);
    game_stl::Tidy(&self->Name);
}
REIMPL_REPLACE(0x140522570, leaf::Destroy_Named_Sound_Owner_KS);
namespace
{
using Definition = audio::SFXDefinition;
using String = game_stl::String;
void Scalars(Definition &d, const Definition &s) noexcept
{
    d.NameHash = s.NameHash;
    d.Id = s.Id;
    d.Flags = s.Flags;
    d.Flag50 = s.Flag50;
    d.Mode = s.Mode;
    d.Volume = s.Volume;
    d.Priority = s.Priority;
    d.Delay = s.Delay;
    d.Interval = s.Interval;
    d.FlagC4 = s.FlagC4;
    d.MinVolume = s.MinVolume;
    d.MaxVolume = s.MaxVolume;
    d.MinPitch = s.MinPitch;
    d.MaxPitch = s.MaxPitch;
    d.MinPan = s.MinPan;
    d.MaxPan = s.MaxPan;
    d.MinA = s.MinA;
    d.MaxA = s.MaxA;
    d.MinB = s.MinB;
    d.MaxB = s.MaxB;
    d.Radius = s.Radius;
    d.FlagE0 = s.FlagE0;
    d.EventHash = s.EventHash;
}
void Clone_Retained(String &d, const String &s)
{
    if (s.Capacity < 16)
    {
        std::memcpy(&d, &s, sizeof(d));
        return;
    }
    auto *p = static_cast<char *>(game_stl::Allocate_Bytes(s.Capacity + 1));
    std::memcpy(p, s.c_str(), static_cast<std::size_t>(s.Size + 1));
    d.Pointer = p;
    d.Size = s.Size;
    d.Capacity = s.Capacity;
}
struct Stage
{
    alignas(Definition) unsigned char Storage[sizeof(Definition)];
    Definition *Value()
    {
        return reinterpret_cast<Definition *>(Storage);
    }
    explicit Stage(const Definition &target)
    {
        auto *d = Value();
        audio::Initialize_SFX_Definition(d, target.Id);
        try
        {
            Clone_Retained(d->Name, target.Name);
            Clone_Retained(d->Text, target.Text);
            Clone_Retained(d->EventName, target.EventName);
            for (unsigned i = 0; i < 4; ++i)
            {
                auto &v = d->Strings[i];
                const auto &input = target.Strings[i];
                if (!input.First)
                    continue;
                const auto cap = input.capacity();
                v.First = static_cast<String *>(game_stl::Allocate_Bytes(cap * sizeof(String)));
                v.Last = v.First;
                v.End = v.First + cap;
                for (auto *p = input.First; p != input.Last; ++p)
                {
                    game_stl::Construct_Empty(v.Last);
                    Clone_Retained(*v.Last, *p);
                    ++v.Last;
                }
            }
            audio::Assign_SFX_Reference(&d->Event, &target.Event);
        }
        catch (...)
        {
            leaf::Destroy_Named_Sound_Owner_KS(d);
            throw;
        }
    }
    ~Stage()
    {
        leaf::Destroy_Named_Sound_Owner_KS(Value());
    }
};
} // namespace
void audio::Assign_SFX_Definition(void *output, const void *input)
{
    auto *d = static_cast<Definition *>(output);
    const auto *s = static_cast<const Definition *>(input);
    if (d == s)
        return;
    Stage owned(*d);
    auto &stage = *owned.Value();
    leaf::Assign_String_TA(&stage.Name, s->Name.c_str(), s->Name.Size);
    leaf::Assign_String_TA(&stage.Text, s->Text.c_str(), s->Text.Size);
    for (unsigned i = 0; i < 4; ++i)
        leaf::Assign_String_Range_TZ(&stage.Strings[i], s->Strings[i].First, s->Strings[i].Last);
    leaf::Assign_String_TA(&stage.EventName, s->EventName.c_str(), s->EventName.Size);
    audio::Assign_SFX_Reference(&stage.Event, &s->Event);
    Scalars(stage, *s);
    // Keep both registry addresses fixed while exchanging their owned fields.
    using std::swap;
    swap(d->Name, stage.Name);
    swap(d->Text, stage.Text);
    swap(d->EventName, stage.EventName);
    for (unsigned i = 0; i < 4; ++i)
        swap(d->Strings[i], stage.Strings[i]);
    swap(d->Event.Event, stage.Event.Event);
    swap(d->Event.Name, stage.Event.Name);
    Scalars(*d, stage);
}

void audio::Exchange_SFX_Definitions(SFXDefinition& a,SFXDefinition& b) noexcept{
 if(&a==&b)return;
 using std::swap;
 swap(a.NameHash,b.NameHash);
 swap(a.Id,b.Id);
 swap(a.Flags,b.Flags);
 swap(a.Flag50,b.Flag50);
 swap(a.Mode,b.Mode);
 swap(a.Volume,b.Volume);
 swap(a.Priority,b.Priority);
 swap(a.Delay,b.Delay);
 swap(a.Interval,b.Interval);
 swap(a.FlagC4,b.FlagC4);
 swap(a.MinVolume,b.MinVolume);
 swap(a.MaxVolume,b.MaxVolume);
 swap(a.MinPitch,b.MinPitch);
 swap(a.MaxPitch,b.MaxPitch);
 swap(a.MinPan,b.MinPan);
 swap(a.MaxPan,b.MaxPan);
 swap(a.MinA,b.MinA);
 swap(a.MaxA,b.MaxA);
 swap(a.MinB,b.MinB);
 swap(a.MaxB,b.MaxB);
 swap(a.Radius,b.Radius);
 swap(a.FlagE0,b.FlagE0);
 swap(a.EventHash,b.EventHash);
 swap(a.Name,b.Name);swap(a.Text,b.Text);swap(a.EventName,b.EventName);
 for(unsigned i=0;i<4;++i)swap(a.Strings[i],b.Strings[i]);
 swap(a.Event.Event,b.Event.Event);swap(a.Event.Name,b.Event.Name);
}
