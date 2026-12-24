#pragma once
#include <cstdint>
namespace audio
{
// These are direct Miles exports, independent of StarWarsG.exe's import table.
struct MilesSampleAPI
{
    using Control = void (*)(void *);
    std::uint32_t (*Status)(void *);
    Control End, Stop, Resume;
    void *(*Allocate)(void *driver);
    Control Release;
    void (*Init)(void *sample, std::int32_t flags);
    std::int32_t (*SetFile)(void *, const void *, std::int32_t);
    const char *(*LastError)();
    Control Start;
    std::int32_t (*Rate)(void *);
    void (*SetRate)(void *, std::int32_t);
    void (*SetLoops)(void *, std::int32_t);
    void (*VolumePan)(void *, float, float);
    void (*Position)(void *, float, float, float);
    void (*Distances)(void *, float, float, std::int32_t);
};
// Explicit configuration must happen before the first sample operation. Failed
// initialization publishes nothing and can be retried. The module stays pinned
// for the process lifetime, as it does when linked through a normal import table.
void Initialize_Miles_Samples(const wchar_t *path = nullptr);
const MilesSampleAPI &Miles_Samples();
std::uint32_t Sample_Status(void *sample);
void End_Sample(void *sample);
void *Allocate_Sample(void *driver);
void Release_Sample(void *sample);
void Initialize_Sample(void *sample, std::int32_t flags = 3);
void Start_Sample(void *sample);
void Stop_Sample(void *sample);
void Resume_Sample(void *sample);
std::int32_t Sample_Rate(void *sample);
void Set_Sample_Rate(void *sample, std::int32_t rate);
void Set_Sample_Loops(void *sample, std::int32_t loops);
void Set_Sample_Volume_Pan(void *sample, float volume, float pan);
void Set_Sample_Position(void *sample, float x, float y, float z);
void Set_Sample_Distances(void *sample, float maximum, float minimum);
} // namespace audio
