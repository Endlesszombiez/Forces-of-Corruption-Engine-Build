#pragma once
#include "sfx_runtime.hpp"
namespace audio
{
struct SFXActiveMatches
{
    std::int32_t Count = 0, Attached = 0;
    const ActiveSFX *First = nullptr;
};
SFXActiveMatches Count_Active_SFX(const SoundManagerStorage &, const void *definition,
                                  const void *attached, std::uint8_t filter) noexcept;
// Output owns its backing array and borrows event records. It must not alias
// the manager active array. Allocation failures preserve all previous output.
std::int32_t Collect_Active_SFX(const SoundManagerStorage &, const void *definition,
                                DynamicVectorClass<void *> &output, const void *attached,
                                std::uint8_t filter, std::int32_t &attachedCount);
// Explicit native inputs and lazy gameplay queries. A missing service is an
// error only when that policy branch needs it; it is never a successful default.
struct SFXAdmission
{
    AudioFrameState &Audio;
    std::uint32_t &Random;
    const SFXDefinition *SpecialEvent = nullptr;
    bool HasGUICapture = false;
    void *Context = nullptr;
    std::uint8_t (*Mode)(void *) = nullptr;
    std::int32_t (*Phase)(void *) = nullptr;
    void *(*GameMode)(void *) = nullptr;
    bool (*PlayerRestricted)(void *) = nullptr;
    std::uint8_t (*SpeechControl)(void *, void *mode, bool secondary) = nullptr;
    std::uint32_t (*ObjectFlags)(void *, void *object) = nullptr;
    bool (*GridHidden)(void *, void *mode, void *object) = nullptr;
    std::uint32_t (*Time)(void *) = nullptr;
    std::uint32_t (*Language)(void *) = nullptr;
};
std::int32_t Start_SFX_Event(SoundManagerStorage &, SFXDefinition *, std::uint32_t kind,
                             const float *position, void *attached, void *checkPosition, float fade,
                             std::uint8_t force, SFXAdmission &);
SFXAdmission Production_SFX_Admission();
} // namespace audio
