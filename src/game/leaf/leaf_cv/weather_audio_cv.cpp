#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace {
struct AudioDefinition {
    std::uint8_t Unknown00[0x58];
    std::vector<std::string> FirstFiles;
    std::vector<std::string> SecondFiles;
    std::vector<std::string> ThirdFiles;
};
static_assert(offsetof(AudioDefinition,FirstFiles)==0x58);
static_assert(offsetof(AudioDefinition,SecondFiles)==0x70);
static_assert(offsetof(AudioDefinition,ThirdFiles)==0x88);
struct WeatherAudio {
    std::uint64_t Unknown00; AudioDefinition* Audio; float Threshold;
    std::uint32_t First; std::uint32_t Second; std::uint32_t Unknown1c;
};
static_assert(sizeof(WeatherAudio)==0x20);
static_assert(offsetof(WeatherAudio,Audio)==8);
static_assert(offsetof(WeatherAudio,Threshold)==0x10);
static_assert(offsetof(WeatherAudio,First)==0x14);
static_assert(offsetof(WeatherAudio,Second)==0x18);
struct WeatherAudioOwner {
    std::uint8_t Unknown00[0xa8];
    DynamicVectorClass<WeatherAudio> Loops[5];
    DynamicVectorClass<WeatherAudio> Events[5];
};
static_assert(offsetof(WeatherAudioOwner,Loops)==0xa8);
static_assert(offsetof(WeatherAudioOwner,Events)==0x120);
bool HasFiles(AudioDefinition* audio) {
    const auto count=std::uint32_t(audio->FirstFiles.size())+std::uint32_t(audio->SecondFiles.size())+std::uint32_t(audio->ThirdFiles.size());
    return std::int32_t(count)>0;
}
}
namespace leaf {
// Original names unknown. Native range guards admit NaN, but the ordered
// threshold comparison rejects it. Loops test the threshold before the sound.
void* Find_Weather_Audio_Loop_CV(void* self,std::uint32_t weather,float intensity) {
    if(weather>4 || intensity<0.0f || intensity>1.0f) return nullptr;
    auto* group=&static_cast<WeatherAudioOwner*>(self)->Loops[weather];
    if(!group || group->ActiveCount<1) return nullptr;
    const auto count=group->ActiveCount;
    auto* entry=group->Vector;
    for(std::int64_t i=0;i<count;++i,++entry)
        if(entry->Threshold<=intensity && entry->Audio && HasFiles(entry->Audio)) return entry->Audio;
    return nullptr;
}
REIMPL_REPLACE(0x140323940,Find_Weather_Audio_Loop_CV);
void* Find_Weather_Audio_Event_CV(void* self,std::uint32_t weather,float intensity,std::uint32_t* first,std::uint32_t* second) {
    *first=0; *second=0;
    if(weather>4 || intensity<0.0f || intensity>1.0f) return nullptr;
    auto* group=&static_cast<WeatherAudioOwner*>(self)->Events[weather];
    if(!group || group->ActiveCount<1) return nullptr;
    const auto count=group->ActiveCount;
    auto* entry=group->Vector;
    for(std::int64_t i=0;i<count;++i,++entry) {
        if(entry->Audio && HasFiles(entry->Audio) && entry->Threshold<=intensity) {
            *first=entry->First;
            *second=entry->Second;
            return entry->Audio;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140323880,Find_Weather_Audio_Event_CV);
}
