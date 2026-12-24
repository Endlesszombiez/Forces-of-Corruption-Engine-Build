#pragma once
#include "game/audio/sfx_event_reference.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/xml/document.hpp"
#include <cstdint>
#include <string_view>
#include <type_traits>
namespace audio
{
class AudioProviderNames
{
  public:
    virtual ~AudioProviderNames();
    DynamicVectorClass<std::string> *Storage() noexcept
    {
        return reinterpret_cast<DynamicVectorClass<std::string> *>(this);
    }
    std::string *Vector = nullptr;
    std::int32_t ActiveCount = 0;
    std::int32_t VectorMax : 31 = 0;
    std::int32_t IsAllocated : 1 = 0;
};
static_assert(sizeof(AudioProviderNames) == 0x18);
struct AudioConstants
{
    AudioConstants();
    ~AudioConstants();
    AudioConstants(const AudioConstants &) = delete;
    AudioConstants &operator=(const AudioConstants &) = delete;
    std::uint8_t Enabled;
    std::uint8_t Padding01[7];
    std::uint64_t Timestamp;
    std::string Filename;
    float Distance[9];
    std::uint8_t Padding54[4];
    SFXEventReferenceClass Sfx[4];
    float MusicTransitions[2];
    MusicEventReference Music[3];
    SFXEventReferenceClass MoreSfx[9];
    AudioProviderNames Providers;
    // The recovered constructor/reset leave these fields untouched.
    float AnnouncementDelays[2];
    std::int32_t ServicePreferences[4];
    std::uint8_t DisableWeaponFireSfx;
};
static_assert(sizeof(AudioConstants) == 0x1e0);
static_assert(offsetof(AudioConstants, Timestamp) == 8);
static_assert(offsetof(AudioConstants, Filename) == 0x10);
static_assert(offsetof(AudioConstants, Distance) == 0x30);
static_assert(offsetof(AudioConstants, Sfx) == 0x58);
static_assert(offsetof(AudioConstants, MusicTransitions) == 0x98);
static_assert(offsetof(AudioConstants, Music) == 0xa0);
static_assert(offsetof(AudioConstants, MoreSfx) == 0x118);
static_assert(offsetof(AudioConstants, Providers) == 0x1a8);
static_assert(offsetof(AudioConstants, AnnouncementDelays) == 0x1c0);
static_assert(offsetof(AudioConstants, ServicePreferences) == 0x1c8);
static_assert(offsetof(AudioConstants, DisableWeaponFireSfx) == 0x1d8);
struct AudioConstantProperty
{
    const char *Name;
    std::uint32_t Kind, Reserved;
    std::uintptr_t Offset, Auxiliary;
};
struct AudioConstantPropertyIndex
{
    std::uint32_t Hash, Index;
};
inline constexpr unsigned Audio_Constant_Property_Count = 35;
const AudioConstantProperty *Audio_Constant_Properties() noexcept;
AudioConstantPropertyIndex *Build_Audio_Constant_Property_Index();
bool Assign_Audio_Constant(AudioConstants &, std::string_view key, std::string_view value);
void Parse_Audio_Constants(AudioConstants &, engine_xml::Document &);
void Reset_Audio_Constants(AudioConstants &);
bool Load_Audio_Constants(AudioConstants &, const std::string &filename);
void Reload_Audio_Constants(AudioConstants &);
AudioConstants &Primary_Audio_Constants();
void Initialize_Audio_Constants();
std::string &Audio_Constants_Filename();
void Initialize_Audio_Constants_Filename();
void Destroy_Audio_Constants_Filename();
void Destroy_Primary_Audio_Constants();
float Audio_Listener_Pullback(const AudioConstants &, unsigned mode, std::uint8_t paused);
template <class T = void, std::size_t Offset = 0> T *Audio_Constants_Field()
{
    static_assert(Offset < sizeof(AudioConstants));
    if constexpr (!std::is_void_v<T>)
        static_assert(sizeof(T) <= sizeof(AudioConstants) - Offset);
    return reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(&Primary_Audio_Constants()) +
                                 Offset);
}
} // namespace audio
