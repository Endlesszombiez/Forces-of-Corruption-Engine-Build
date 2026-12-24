#include "sfx_runtime.hpp"
#include "event_controls.hpp"
#include "frame_update.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/io/logging.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "miles_samples.hpp"
#include "sample_playback.hpp"
#include "sfx_definition.hpp"
#include <algorithm>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
namespace audio
{
namespace
{
template <class F> F Required(F fn, const char *message)
{
    if (!fn)
        throw std::logic_error(message);
    return fn;
}
ActiveSFX *At(SoundManagerStorage &m, int i)
{
    return static_cast<ActiveSFX *>(m.Active.Vector[i]);
}
bool Spatial(const ActiveSFX &a) { return a.Kind - 2u <= 1u; }
std::uint8_t Flag(const SFXDefinition &d, unsigned index)
{
    return static_cast<std::uint8_t>(d.Flags >> (index * 8));
}
SFXSequence *Sequence(SoundManagerStorage &m, const SFXDefinition &d)
{
    if (d.Id < 0 || static_cast<std::size_t>(d.Id) >= m.Definitions.size())
        return nullptr;
    const auto bytes =
        m.Pending.First ? static_cast<std::size_t>(m.Pending.Last - m.Pending.First) : 0;
    const auto offset = static_cast<std::size_t>(d.Id) * 12;
    if (offset + 12 > bytes)
        return nullptr;
    return reinterpret_cast<SFXSequence *>(m.Pending.First + offset);
}
struct Free
{
    void operator()(ActiveSFX *p) const noexcept
    {
        foundation::Deallocate_Sized(p, sizeof(ActiveSFX));
    }
};
struct Selection
{
    std::uint32_t &Random;
    std::uint32_t Saved;
    std::int32_t *Counter = nullptr;
    std::int32_t Old = 0;
    bool Committed = false;
    explicit Selection(std::uint32_t &random) : Random(random), Saved(random) {}
    ~Selection()
    {
        if (!Committed)
        {
            Random = Saved;
            if (Counter)
                *Counter = Old;
        }
    }
    void Remember(std::int32_t &counter)
    {
        Counter = &counter;
        Old = counter;
    }
};
struct Filename
{
    game_stl::String Text{};
    Filename() { Text.Capacity = 15; }
    ~Filename() { game_stl::Tidy(&Text); }
};
void Position(SFXRuntime &c, const ActiveSFX &a, float *out)
{
    if (a.Attached)
        Required(c.ObjectPosition, "SFX attached position service missing")(c.Context, a.Attached,
                                                                            out);
    else
    {
        if (a.Kind == 3)
            throw std::logic_error("Attached 3D SFX has no object");
        std::memcpy(out, a.Position, 12);
    }
}
float Visibility(SFXRuntime &c, const ActiveSFX &a)
{
    if (a.Kind == 3 && a.Attached)
        return Required(c.Visibility, "SFX visibility service missing")(c.Context, a);
    return 1.0f;
}
bool Owns(SFXRuntime &c, const ActiveSFX &a)
{
    if (!a.Playback)
        return false;
    const auto id = std::bit_cast<std::int32_t>(a.Playback);
    if (a.Kind <= 1)
        return a.Sample >= 0 && a.Sample < 16 && c.Audio.Fixed.Slots[a.Sample].Id == id;
    return Spatial(a) && a.Stream >= 0 && a.Stream < c.Audio.Dynamic.Count && a.Stream < 32 &&
           c.Audio.Dynamic.Slots[a.Stream].Id == id;
}
bool Playing(SFXRuntime &c, const ActiveSFX &a)
{
    if (!Owns(c, a))
        return false;
    if (a.Kind <= 1)
    {
        const auto &s = c.Audio.Fixed.Slots[a.Sample];
        return s.Active == 1 && s.Handle && Sample_Status(s.Handle) != 2;
    }
    const auto &s = c.Audio.Dynamic.Slots[a.Stream];
    return s.Active == 1 && s.Handle && Sample_Status(s.Handle) != 2;
}
void ClearSlot(SFXRuntime &c, ActiveSFX &a)
{
    if (Owns(c, a))
    {
        if (a.Kind <= 1)
            Clear_Sample_Slot(&c.Audio.Fixed, a.Sample);
        else
            Clear_Stream_Sample(&c.Audio.Dynamic, a.Stream);
    }
    if (a.Kind <= 1)
        a.Sample = -1;
    else if (Spatial(a))
        a.Stream = -1;
    a.Playback = 0;
}
float Duck(SFXRuntime &c, float gain)
{
    if (Has_Listed_Streams(&c.Audio.Ambient) && !c.Dialogs)
        return gain < .3f ? gain : .3f;
    return gain;
}
bool Limit(SoundManagerStorage &m, ActiveSFX &candidate, const float *position, SFXRuntime &c)
{
    const auto limit = candidate.Definition->FlagC4;
    if (!limit)
        return false;
    int matched = 0;
    ActiveSFX *farthest = nullptr;
    float distance = 0;
    auto squared = [&](const float *p)
    {
        float x = p[0] - c.Audio.Position[0], y = p[1] - c.Audio.Position[1],
              z = p[2] - c.Audio.Position[2];
        return (x * x + y * y) + z * z;
    };
    for (int i = 0; i < m.Active.ActiveCount; ++i)
    {
        auto *a = At(m, i);
        if (!a || a == &candidate || a->Definition != candidate.Definition || !Spatial(*a) ||
            a->Stream == -1)
            continue;
        ++matched;
        float p[3];
        Position(c, *a, p);
        const auto d = squared(p);
        if (!farthest || d > distance)
        {
            farthest = a;
            distance = d;
        }
    }
    if (!matched || matched < limit)
        return true;
    if (squared(position) > distance)
        return false;
    // Eviction does not retire the record until the same scheduler observes the
    // cleared/reused generation. A failed incoming start cannot own its old slot.
    if (Owns(c, *farthest))
        Clear_Stream_Sample(&c.Audio.Dynamic, farthest->Stream);
    return true;
}
struct PassEntry
{
    ActiveSFX *Record;
    std::int32_t Id;
};
bool Present(SoundManagerStorage &m, const PassEntry &item)
{
    for (int i = 0; i < m.Active.ActiveCount; ++i)
        if (At(m, i) == item.Record)
            return item.Record && item.Record->EventId == item.Id;
    return false;
}
std::vector<PassEntry> Pass(SoundManagerStorage &m)
{
    std::vector<PassEntry> pass;
    pass.reserve(static_cast<std::size_t>(m.Active.ActiveCount));
    for (int i = 0; i < m.Active.ActiveCount; ++i)
    {
        auto *a = At(m, i);
        pass.push_back({a, a ? a->EventId : 0});
    }
    return pass;
}
void AdvancePass(SoundManagerStorage &m, std::uint32_t time, std::uint32_t frame, SFXRuntime &c,
                 const std::vector<PassEntry> &pass, bool stamp = false)
{
    for (const auto &item : pass)
    {
        if (!Present(m, item))
            continue;
        auto *a = item.Record;
        if (!a || !a->Definition)
            continue;
        auto &d = *a->Definition;
        auto state = a->State;
        const auto elapsed = time - a->LastTime;
        auto random = [&](int lo, int hi) { return foundation::random_integer(&c.Random, lo, hi); };
        switch (state)
        {
        case 1:
            a->Volume = random(d.MinVolume, d.MaxVolume);
            a->Pan = random(d.MinPan, d.MaxPan);
            a->Pitch = random(d.MinPitch, d.MaxPitch);
            a->InitialPreDelay =
                random(std::bit_cast<std::int32_t>(d.MinA), std::bit_cast<std::int32_t>(d.MaxA));
            a->InitialPostDelay =
                random(std::bit_cast<std::int32_t>(d.MinB), std::bit_cast<std::int32_t>(d.MaxB));
            if (a->InitialPreDelay > 0)
            {
                a->PreDelay = a->InitialPreDelay;
                state = 2;
            }
            else
                state = d.Strings[1].size() ? 3 : 5;
            break;
        case 2:
            a->PreDelay =
                std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a->PreDelay) - elapsed);
            if (a->PreDelay <= 0)
            {
                a->PreDelay = 0;
                state = d.Strings[1].size() ? 3 : 5;
            }
            break;
        case 3:
        case 5:
        case 7:
        {
            const unsigned which = state == 3 ? 1 : state == 5 ? 0 : 2;
            auto &samples = d.Strings[which];
            const auto count = samples.size();
            if (!count)
            {
                if (state == 5)
                {
                    const auto message = std::string("Error: SFXEvent '") + d.Name.c_str() +
                                         "' has no primary samples defined for it.\n";
                    engine::logging::Write_Debug(message.c_str());
                }
                state += 2;
                break;
            }
            if (count > static_cast<std::size_t>(INT_MAX))
                throw std::length_error("Too many SFX samples");
            Selection selection(c.Random);
            int index;
            if (!d.Flag50)
                index = random(0, static_cast<int>(count) - 1);
            else if (auto *sequence = Sequence(m, d))
            {
                auto &counter = which == 0   ? sequence->Main
                                : which == 1 ? sequence->Intro
                                             : sequence->Outro;
                selection.Remember(counter);
                // Reload may shorten an array or preserve a corrupt negative counter. Start
                // at a valid first element rather than indexing outside the owned array.
                index = counter >= 0 && static_cast<std::size_t>(counter) < count ? counter : 0;
                counter = static_cast<std::size_t>(index) + 1 < count ? index + 1 : 0;
            }
            else
                index = 0;
            Filename filename;
            leaf::Assign_String_TA(&filename.Text, samples.First[index].c_str(),
                                   samples.First[index].Size);
            if (Flag(d, 7) == 1 && a->Language)
                Required(c.Localize, "SFX localization service missing")(c.Context, filename.Text,
                                                                         a->Language);
            const bool spatial = Spatial(*a);
            float position[3];
            if (spatial)
            {
                Position(c, *a, position);
                if (!Limit(m, *a, position, c))
                {
                    a->Stream = -1;
                    a->Playback = 0;
                    a->State = 11;
                    selection.Committed = true;
                    if (stamp)
                        a->LastTime = time;
                    continue;
                }
            }
            if (a->Kind <= 1 || spatial)
            {
                const auto volume =
                    Duck(c, (static_cast<float>(a->Volume) / 100.0f) * Visibility(c, *a));
                auto playback = m.Ids.Playback + 1;
                if (!playback)
                    playback = 1;
                m.Ids.Playback = playback;
                const int loops = state == 5 ? (d.Priority != -1) : 1;
                int slot;
                if (spatial)
                {
                    slot = leaf::Start_3D_Sample_TX(
                        &c.Audio.Dynamic, &filename.Text, std::bit_cast<std::int32_t>(playback),
                        frame, position, d.Radius, volume, Flag(d, 7), d.Mode, loops,
                        static_cast<float>(a->Pitch) / 100.0f, a->Fade);
                    a->Stream = slot;
                }
                else
                {
                    slot = leaf::Start_2D_Sample_UK(&c.Audio.Fixed, &filename.Text, playback, frame,
                                                    volume, Flag(d, 7), d.Mode,
                                                    static_cast<float>(a->Pan) / 100.0f, loops,
                                                    static_cast<float>(a->Pitch) / 100.0f, a->Fade);
                    a->Sample = slot;
                }
                if (slot == -1)
                {
                    a->Playback = 0;
                    state = 11;
                }
                else
                {
                    a->Playback = playback;
                    for (int j = 0; j < m.Active.ActiveCount; ++j)
                    {
                        auto *other = At(m, j);
                        if (!other || other == a)
                            continue;
                        if (spatial ? Spatial(*other) : other->Kind <= 1)
                        {
                            auto &cached = spatial ? other->Stream : other->Sample;
                            if (cached == slot)
                            {
                                other->State = 11;
                                cached = -1;
                                other->Playback = 0;
                            }
                        }
                    }
                    ++state;
                }
            }
            else
                ++state;
            selection.Committed = true;
            break;
        }
        case 9:
            if (a->InitialPostDelay > 0)
            {
                a->PostDelay = a->InitialPostDelay;
                state = 10;
            }
            else
                state = 11;
            break;
        case 10:
            a->PostDelay =
                std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a->PostDelay) - elapsed);
            if (a->PostDelay <= 0)
            {
                a->PostDelay = 0;
                state = 11;
            }
            break;
        case 11:
        {
            const auto repetitions =
                std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a->Repetitions) + 1);
            if (d.Priority == -1 || repetitions < d.Priority)
            {
                a->Repetitions = repetitions;
                state = 1;
            }
            else
            {
                SFXDefinition *next = nullptr;
                if (a->Kind <= 1)
                {
                    if (a->NextEvent && Flag(*a->NextEvent, 2) == 1)
                        next = a->NextEvent;
                    else if (d.Event.Event &&
                             Flag(*static_cast<SFXDefinition *>(d.Event.Event), 2) == 1)
                        next = static_cast<SFXDefinition *>(d.Event.Event);
                }
                // The attached admission path may delete this record and its siblings.
                // Complete before the callback, then never dereference a removed record.
                const auto previous = a->Repetitions;
                auto *attached = a->Attached;
                // Destructive object admission may stop/free the parent before a later
                // allocation fails. Keep an owned retry record before any such side effect.
                std::unique_ptr<ActiveSFX, Free> recovery;
                if (next && attached && next->FlagE0 == 1)
                {
                    recovery.reset(
                        static_cast<ActiveSFX *>(foundation::Allocate(sizeof(ActiveSFX))));
                    *recovery = *a;
                    recovery->Sample = recovery->Stream = -1;
                    recovery->Playback = 0;
                }
                a->Repetitions = repetitions;
                a->State = 0;
                try
                {
                    if (next)
                        Required(c.StartChain, "SFX chain admission service missing")(
                            c.Context, m, *next, attached);
                }
                catch (...)
                {
                    if (Present(m, item))
                    {
                        a->Repetitions = previous;
                        a->State = 11;
                    }
                    else if (recovery)
                    {
                        // Admission callbacks may erase events and publish one successor, but
                        // must not destroy/reset manager storage or throw after publication.
                        // Failed destructive admission necessarily leaves the parent's slot free.
                        if (m.Active.ActiveCount >= m.Active.VectorMax)
                            throw std::logic_error(
                                "SFX admission callback violated failure contract");
                        if (m.Active.ActiveCount)
                            std::memmove(m.Active.Vector + 1, m.Active.Vector,
                                         static_cast<std::size_t>(m.Active.ActiveCount) *
                                             sizeof(void *));
                        m.Active.Vector[0] = recovery.release();
                        ++m.Active.ActiveCount;
                    }
                    throw;
                }
                if (stamp && Present(m, item))
                    a->LastTime = time;
                continue;
            }
            break;
        }
        default:
            break;
        }
        a->State = state;
        if (stamp)
            a->LastTime = time;
    }
}
} // namespace
std::int32_t Publish_Active_SFX(SoundManagerStorage &m, SFXDefinition &d, std::uint32_t kind,
                                const float *position, void *attached, float fade,
                                std::uint32_t time, std::uint32_t language)
{
    if (kind == 2 && !position)
        throw std::invalid_argument("Positional SFX requires coordinates");
    if (kind == 3 && !attached)
        throw std::invalid_argument("Attached 3D SFX requires an object");
    auto id = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(m.Ids.Event) + 1);
    if (id == -1)
        id = 0;
    std::unique_ptr<ActiveSFX, Free> a(
        static_cast<ActiveSFX *>(foundation::Allocate(sizeof(ActiveSFX))));
    std::memset(a.get(), 0, sizeof(ActiveSFX));
    a->Definition = &d;
    a->Kind = kind;
    a->Attached = attached;
    if (kind == 2)
        std::memcpy(a->Position, position, 12);
    a->StartTime = a->LastTime = time;
    a->Language = language;
    a->Fade = fade;
    a->State = 1;
    a->Sample = a->Stream = -1;
    a->Remaining = a->FadeStep = -1;
    a->EventId = id;
    if (m.Active.ActiveCount >= m.Active.VectorMax)
    {
        const auto capacity = static_cast<std::uint32_t>(m.Active.VectorMax);
        foundation::resize_trivial_vector(&m.Active, capacity + std::max(capacity / 10, 10u), false,
                                          true);
    }
    if (d.Flag50 == 1)
        if (auto *seq = Sequence(m, d))
        {
            if (d.Strings[0].size() == d.Strings[1].size())
                seq->Intro = seq->Main;
            if (d.Strings[0].size() == d.Strings[2].size())
                seq->Outro = seq->Main;
        }
    if (kind <= 1)
    {
        if (m.Active.ActiveCount)
            std::memmove(m.Active.Vector + 1, m.Active.Vector,
                         static_cast<std::size_t>(m.Active.ActiveCount) * sizeof(void *));
        m.Active.Vector[0] = a.get();
    }
    else
        m.Active.Vector[m.Active.ActiveCount] = a.get();
    ++m.Active.ActiveCount;
    m.Ids.Event = id;
    a.release();
    return id;
}
void Service_SFX_Instances(SoundManagerStorage &m, SFXRuntime &c)
{
    for (int i = 0; i < m.Active.ActiveCount; ++i)
    {
        auto *a = At(m, i);
        if (!a || !a->Definition)
            continue;
        auto state = a->State;
        float factor = 1;
        if (state == 4 || state == 6 || state == 8)
        {
            if (a->Kind <= 1 || Spatial(*a))
            {
                if (!Playing(c, *a))
                {
                    ClearSlot(c, *a);
                    ++state;
                    a->Fade = 0;
                }
                else if (Spatial(*a))
                {
                    float position[3];
                    Position(c, *a, position);
                    if (a->Attached)
                        factor = Visibility(c, *a);
                    Set_3D_Playback_Position(&c.Audio.Dynamic,
                                             std::bit_cast<std::int32_t>(a->Playback), position);
                }
            }
        }
        if (a->Fading == 1)
        {
            a->Remaining -= a->FadeStep;
            if (a->Remaining <= 0)
            {
                ClearSlot(c, *a);
                a->Fading = 0;
                a->State = 0;
                continue;
            }
        }
        else if (a->Fading)
        {
            a->State = state;
            continue;
        }
        float volume = static_cast<float>(a->Volume) / 100.0f;
        if (a->Fading == 1)
            volume *= a->Remaining;
        volume *= factor;
        volume *= Spatial(*a) && c.SuppressSpatial ? 0.0f : 1.0f;
        if (Spatial(*a))
            volume *= m.Gain;
        volume = Duck(c, volume);
        if (Playing(c, *a))
        {
            if (a->Kind <= 1)
                Set_Fixed_Sample_Volume(&c.Audio.Fixed, a->Sample, volume);
            else if ((a->Fading == 1 && a->Sample == -1) ||
                     (a->Fading != 1 && a->Attached && a->Kind == 3))
                Set_3D_Sample_Volume(&c.Audio.Dynamic, a->Stream, volume);
        }
        a->State = state;
    }
}
void Advance_SFX_States(SoundManagerStorage &m, std::uint32_t time, std::uint32_t frame,
                        SFXRuntime &c)
{
    auto pass = Pass(m);
    AdvancePass(m, time, frame, c, pass);
}
void Update_SFX_Events(SoundManagerStorage &m, std::uint32_t time, std::uint32_t frame,
                       std::uint32_t iterations, SFXRuntime &c)
{
    if (std::bit_cast<std::int32_t>(m.Counter) > 0 || !m.Active.ActiveCount)
        return;
    if (m.Active.ActiveCount > 1)
    {
        bool spatial = false;
        for (int i = 0; i < m.Active.ActiveCount; ++i)
            if (auto *a = At(m, i); a && a->Kind > 1)
            {
                spatial = true;
                break;
            }
        if (spatial)
            Required(c.SortSpatial, "SFX mixed/spatial comparator service missing")(
                c.Context, m.Active.Vector, static_cast<std::size_t>(m.Active.ActiveCount));
        else
            std::qsort(m.Active.Vector, static_cast<std::size_t>(m.Active.ActiveCount),
                       sizeof(void *), [](const void *, const void *) { return 0; });
    }
    if (std::bit_cast<std::int32_t>(iterations) <= 0)
        return;
    for (std::uint32_t n = 0; n < iterations; ++n)
    {
        // Allocate the pass before playback side effects; newly inserted front chains
        // become eligible in the next pass, never revisit a parent or skip a sibling.
        auto pass = Pass(m);
        Service_SFX_Instances(m, c);
        AdvancePass(m, time, frame, c, pass, true);
        for (int i = 0; i < m.Active.ActiveCount; ++i)
            if (auto *a = At(m, i))
                a->LastTime = time;
        for (int i = m.Active.ActiveCount; i-- > 0;)
        {
            auto *a = At(m, i);
            if (!a || !a->State)
            {
                if (a)
                    Stop_SFX_Playback(*a, c.Audio);
                const auto trailing = m.Active.ActiveCount - i - 1;
                if (trailing)
                    std::memmove(m.Active.Vector + i, m.Active.Vector + i + 1,
                                 static_cast<std::size_t>(trailing) * sizeof(void *));
                --m.Active.ActiveCount;
                if (a)
                    foundation::Deallocate_Sized(a, sizeof(ActiveSFX));
            }
        }
    }
}
} // namespace audio
