#pragma once
#include "game/audio/sample_pool.hpp"
#include <string>
namespace audio {
struct FixedSampleBank {
    void* Owner=nullptr;
    std::uint8_t Enabled=0,Padding09[3]{};
    std::int32_t PauseDepth=0;
    std::uint32_t Time=0;
    std::int32_t Common=-1,Localized=-1,CommonFile=-1,LocalizedFile=-1;
    std::uint8_t Padding24[4]{};
    SampleSlot Slots[16]{};
};
static_assert(sizeof(FixedSampleBank)==0x428 && offsetof(FixedSampleBank,Slots)==0x28);
static_assert(offsetof(FixedSampleBank,Common)==0x14 && offsetof(FixedSampleBank,LocalizedFile)==0x20);
const char* Fixed_Common_Archive() noexcept;
std::string Fixed_Localized_Archive(std::int32_t language);
// Stops voices, retains handles/common archives and replaces localized mounts.
void Reset_Fixed_Sample_Language(void* self,std::int32_t language);
void Close_Fixed_Sample_Bank(void* self);
}
