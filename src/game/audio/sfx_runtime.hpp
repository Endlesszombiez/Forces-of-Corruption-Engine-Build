#pragma once
#include "sfx_active.hpp"
namespace audio
{
struct SFXSequence
{
    std::int32_t Main, Intro, Outro;
};
static_assert(sizeof(SFXSequence) == 12);
// Owned core inputs. Adapters are required only when their corresponding branch
// is taken; missing gameplay/localization/spatial services throw, never succeed.
struct SFXRuntime
{
    AudioFrameState &Audio;
    std::uint32_t &Random;
    bool Dialogs = false, SuppressSpatial = false;
    void *Context = nullptr;
    void (*ObjectPosition)(void *, void *object, float *output) = nullptr;
    float (*Visibility)(void *, const ActiveSFX &) = nullptr;
    void (*Localize)(void *, game_stl::String &, std::uint32_t language) = nullptr;
    void (*StartChain)(void *, SoundManagerStorage &, SFXDefinition &, void *attached) = nullptr;
    void (*SortSpatial)(void *, void **items, std::size_t count) = nullptr;
};
// The production admission adapter applies gameplay/category/probability gates
// before publication. This storage operation owns all allocations until commit.
// Only kind2 consumes position; kinds0/1 have none, kind3 uses its attachment.
std::int32_t Publish_Active_SFX(SoundManagerStorage &, SFXDefinition &, std::uint32_t kind,
                                const float *position, void *attached, float fade,
                                std::uint32_t time, std::uint32_t language);
void Advance_SFX_States(SoundManagerStorage &, std::uint32_t time, std::uint32_t frame,
                        SFXRuntime &);
void Service_SFX_Instances(SoundManagerStorage &, SFXRuntime &);
void Update_SFX_Events(SoundManagerStorage &, std::uint32_t time, std::uint32_t frame,
                       std::uint32_t iterations, SFXRuntime &);
SFXRuntime Production_SFX_Runtime();
} // namespace audio
