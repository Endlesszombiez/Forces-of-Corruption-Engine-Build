#pragma once
#include "game/audio/sfx_event_reference.hpp"
#include "game/statics/msvc_stl.hpp"
namespace audio
{
struct SFXDefinition
{
    game_stl::String Name;
    union {
        std::int32_t NameHash;
        std::uint32_t CRC;
    };
    union {
        std::int32_t Id;
        std::uint32_t Index;
    };
    std::uint64_t Flags;
    game_stl::String Text;
    std::uint8_t Flag50;
    std::uint8_t pad51[7];
    game_stl::Vector<game_stl::String> Strings[4];
    std::uint8_t Mode, Volume;
    std::int8_t Priority;
    std::uint8_t padbb;
    float Delay, Interval;
    std::int8_t FlagC4;
    std::uint8_t MinVolume, MaxVolume, MinPitch, MaxPitch, MinPan, MaxPan;
    std::uint8_t padcb;
    std::uint32_t MinA, MaxA, MinB, MaxB;
    float Radius;
    std::uint8_t FlagE0;
    std::uint8_t pade1[7];
    game_stl::String EventName;
    std::uint32_t EventHash;
    std::uint8_t pad10c[4];
    SFXEventReferenceClass Event;
};
static_assert(sizeof(SFXDefinition) == 0x120);
static_assert(offsetof(SFXDefinition, Name) == 0);
static_assert(offsetof(SFXDefinition, NameHash) == 0x20);
static_assert(offsetof(SFXDefinition, Id) == 0x24);
static_assert(offsetof(SFXDefinition, Flags) == 0x28);
static_assert(offsetof(SFXDefinition, Text) == 0x30);
static_assert(offsetof(SFXDefinition, Flag50) == 0x50);
static_assert(offsetof(SFXDefinition, Strings) == 0x58);
static_assert(offsetof(SFXDefinition, Mode) == 0xb8);
static_assert(offsetof(SFXDefinition, Volume) == 0xb9);
static_assert(offsetof(SFXDefinition, Priority) == 0xba);
static_assert(offsetof(SFXDefinition, Delay) == 0xbc);
static_assert(offsetof(SFXDefinition, Interval) == 0xc0);
static_assert(offsetof(SFXDefinition, FlagC4) == 0xc4);
static_assert(offsetof(SFXDefinition, MinVolume) == 0xc5);
static_assert(offsetof(SFXDefinition, MaxVolume) == 0xc6);
static_assert(offsetof(SFXDefinition, MinPitch) == 0xc7);
static_assert(offsetof(SFXDefinition, MaxPitch) == 0xc8);
static_assert(offsetof(SFXDefinition, MinPan) == 0xc9);
static_assert(offsetof(SFXDefinition, MaxPan) == 0xca);
static_assert(offsetof(SFXDefinition, MinA) == 0xcc);
static_assert(offsetof(SFXDefinition, MaxA) == 0xd0);
static_assert(offsetof(SFXDefinition, MinB) == 0xd4);
static_assert(offsetof(SFXDefinition, MaxB) == 0xd8);
static_assert(offsetof(SFXDefinition, Radius) == 0xdc);
static_assert(offsetof(SFXDefinition, FlagE0) == 0xe0);
static_assert(offsetof(SFXDefinition, EventName) == 0xe8);
static_assert(offsetof(SFXDefinition, EventHash) == 0x108);
static_assert(offsetof(SFXDefinition, Event) == 0x110);
void Initialize_SFX_Definition(void *definition, std::int32_t id);
void Normalize_SFX_Definition(void *definition);
// Exchanges owned fields while keeping both reference-registry addresses fixed.
void Exchange_SFX_Definitions(SFXDefinition&,SFXDefinition&) noexcept;
void Assign_SFX_Definition(void *destination, const void *source);
} // namespace audio
