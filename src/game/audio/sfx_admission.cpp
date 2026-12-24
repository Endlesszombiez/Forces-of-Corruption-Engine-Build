#include "sfx_admission.hpp"
#include "sfx_definition.hpp"
#include "event_controls.hpp"
#include "frame_update.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "core/hook.hpp"
#include <stdexcept>
namespace audio
{
namespace
{
bool Matches(const ActiveSFX *event, const void *definition, std::uint8_t filter) noexcept
{
    return event && event->Definition == definition &&
           (filter == 1 || (filter == 0 && event->Fading == 0));
}
template <class F> F Required(F f, const char *message)
{
    if (!f)
        throw std::logic_error(message);
    return f;
}
std::uint8_t Flag(const SFXDefinition &d, unsigned byte)
{
    return static_cast<std::uint8_t>(d.Flags >> (byte * 8));
}
struct StagedArray
{
    DynamicVectorClass<void *> Array{};
    ~StagedArray() { foundation::resize_trivial_vector(&Array, 0, false, false); }
};
} // namespace
SFXActiveMatches Count_Active_SFX(const SoundManagerStorage &m, const void *definition,
                                  const void *attached, std::uint8_t filter) noexcept
{
    SFXActiveMatches result;
    for (int i = 0; i < m.Active.ActiveCount; ++i)
    {
        auto *event = static_cast<const ActiveSFX *>(m.Active.Vector[i]);
        if (!Matches(event, definition, filter))
            continue;
        if (!result.First)
            result.First = event;
        ++result.Count;
        if (attached && event->Attached == attached)
            ++result.Attached;
    }
    return result;
}
std::int32_t Collect_Active_SFX(const SoundManagerStorage &m, const void *definition,
                                DynamicVectorClass<void *> &output, const void *attached,
                                std::uint8_t filter, std::int32_t &attachedCount)
{
    if (&output == &m.Active)
        throw std::invalid_argument("SFX collection output aliases the active owner");
    StagedArray stage;
    stage.Array.VTable = output.VTable;
    stage.Array.IsAllocated = output.IsAllocated;
    std::int32_t count = 0;
    for (int i = 0; i < m.Active.ActiveCount; ++i)
    {
        auto *event = static_cast<ActiveSFX *>(m.Active.Vector[i]);
        if (!Matches(event, definition, filter))
            continue;
        foundation::append_trivial_vector(&stage.Array, static_cast<void *>(event));
        if (attached && event->Attached == attached)
            ++count;
    }
    // All allocation and reads precede replacement. Failed collection leaves the
    // prior array, allocation flag/vtable and caller's attached count intact.
    foundation::resize_trivial_vector(&output, 0, false, false);
    output = stage.Array;
    stage.Array.Vector = nullptr;
    attachedCount = count;
    return output.ActiveCount;
}
std::int32_t Start_SFX_Event(SoundManagerStorage &m, SFXDefinition *definition, std::uint32_t kind,
                             const float *position, void *attached, void *checkPosition, float fade,
                             std::uint8_t force, SFXAdmission &c)
{
    if (!definition)
        return -1;
    auto &d = *definition;
    if (Flag(d, 0) == 1)
    {
        Debug_Printf("ERROR: SFXEventManagerClass::Start_SFX_Event_Internally() with '%s', which "
                     "is a preset!\n",
                     d.Name.c_str());
        return -1;
    }
    if (d.Priority == 0)
        return -1;
    if (definition == c.SpecialEvent && Required(c.Mode, "SFX mode query missing")(c.Context) == 1)
        return -1;
    // Recovered category gates intentionally use bytes2f,2d,2c,2e respectively.
    const auto enabled = m.Flags;
    if ((!(enabled & 0x000000ff) && Flag(d, 7) == 1) ||
        (!(enabled & 0x0000ff00) && Flag(d, 5) == 1) ||
        (!(enabled & 0x00ff0000) && Flag(d, 4) == 1) ||
        (!(enabled & 0xff000000) && Flag(d, 6) == 1))
        return -1;
    if (!force)
    {
        if (m.Flag == 1 && c.HasGUICapture && (!Flag(d, 3) || definition == c.SpecialEvent))
            return -1;
        if (Flag(d, 4) == 1)
        {
            auto game = Required(c.GameMode, "SFX game-mode query missing");
            auto *mode = game(c.Context);
            if (mode)
            {
                if (Required(c.PlayerRestricted, "SFX player speech policy missing")(c.Context))
                {
                    mode = game(c.Context);
                    if (mode)
                    {
                        auto speech = Required(c.SpeechControl, "SFX mode speech policy missing");
                        if (speech(c.Context, mode, false) == 1)
                            return -1;
                        mode = game(c.Context);
                        if (mode && speech(c.Context, mode, true) == 1 &&
                            Has_Listed_Streams(&c.Audio.Ambient))
                            return -1;
                    }
                }
                if (Has_Listed_Streams(&c.Audio.Ambient))
                    return -1;
            }
        }
        if (!d.FlagC4)
            return -1;
        if (d.FlagC4 > 0)
        {
            const auto matches = Count_Active_SFX(m, definition, attached, 0);
            if (attached && matches.Attached > 0 && d.Priority < 0)
            {
                Debug_Printf("Skipping attached duplicate SFXEvent loop '%s'\n", d.Name.c_str());
                return -1;
            }
            if (matches.Count > 0 && matches.Count >= d.FlagC4 && matches.First->Kind <= 1)
                return -1;
        }
        if (d.EventHash)
            for (int i = 0; i < m.Active.ActiveCount; ++i)
            {
                auto *event = static_cast<const ActiveSFX *>(m.Active.Vector[i]);
                if (event && event->Definition && event->Definition->EventHash == d.EventHash)
                    return -1;
            }
        if (d.Volume < 100 && foundation::random_integer(&c.Random, 1, 100) > d.Volume)
            return -1;
    }
    // Force does not bypass object destruction or visibility-grid policy. These
    // queries follow probability, so a hidden/deleting object still consumes it.
    if (attached && (Required(c.ObjectFlags, "SFX object flags missing")(c.Context, attached) & 2))
        return -1;
    if (checkPosition)
    {
        auto *mode = Required(c.GameMode, "SFX game-mode query missing")(c.Context);
        if (mode)
        {
            auto query = Required(c.Mode, "SFX mode query missing");
            if (query(c.Context) == 0 ||
                (query(c.Context) == 1 &&
                 Required(c.Phase, "SFX phase query missing")(c.Context) != 4))
                if (Required(c.GridHidden, "SFX visibility-grid policy missing")(c.Context, mode,
                                                                                 checkPosition))
                    return -1;
        }
    }
    const auto time = Required(c.Time, "SFX clock service missing")(c.Context);
    const auto language = Required(c.Language, "SFX language service missing")(c.Context);
    return Publish_Active_SFX(m, d, kind, position, attached, fade, time, language);
}
} // namespace audio
namespace leaf
{
std::int32_t Collect_Active_SFX_XA(void *self, void *event, void *output, void *attached,
                                   std::uint8_t filter, std::int32_t *attachedCount)
{
    return audio::Collect_Active_SFX(*static_cast<audio::SoundManagerStorage *>(self), event,
                                     *static_cast<DynamicVectorClass<void *> *>(output), attached,
                                     filter, *attachedCount);
}
} // namespace leaf
REIMPL_REPLACE(0x1402d4470, leaf::Collect_Active_SFX_XA);
