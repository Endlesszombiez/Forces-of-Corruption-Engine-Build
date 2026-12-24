#pragma once
#include "game/audio/sound_manager_storage.hpp"
#include <cstddef>
namespace audio {
struct SFXDefinition;
struct AudioFrameState;
// Shared heap record used by admission, scheduling and all stop paths.
struct ActiveSFX {
 SFXDefinition* Definition;
 std::uint32_t Kind,Padding0c;
 void* Attached;
 float Position[3];
 std::uint32_t StartTime,Language;
 float Fade;
 std::uint32_t State,LastTime;
 std::int32_t Sample,Stream;
 std::uint32_t Playback;
 std::int32_t Repetitions,PreDelay,PostDelay,Volume,Pitch,InitialPreDelay,InitialPostDelay,Pan;
 std::uint8_t Fading,Padding65[3];
 float Remaining,FadeStep;
 std::int32_t EventId;
 std::uint32_t Padding74;
 SFXDefinition* NextEvent;
 void* CallbackOwner;
};
static_assert(sizeof(ActiveSFX)==0x88);
static_assert(offsetof(ActiveSFX,Attached)==0x10 && offsetof(ActiveSFX,Position)==0x18);
static_assert(offsetof(ActiveSFX,State)==0x30 && offsetof(ActiveSFX,Sample)==0x38);
static_assert(offsetof(ActiveSFX,Playback)==0x40 && offsetof(ActiveSFX,Fading)==0x64);
static_assert(offsetof(ActiveSFX,Remaining)==0x68 && offsetof(ActiveSFX,NextEvent)==0x78 && offsetof(ActiveSFX,CallbackOwner)==0x80);
// Clears only the recorded physical slot with the same generation. A stale
// event never owns a different slot merely because its generation occurs there.
bool Stop_SFX_Playback(ActiveSFX&,AudioFrameState&);
std::uint32_t Stop_SFX_Definition(SoundManagerStorage&,const void* definition,float duration,std::int32_t frameRate,AudioFrameState&);
std::uint32_t Stop_Attached_SFX(SoundManagerStorage&,const void* definition,const void* object,float duration,std::int32_t frameRate,AudioFrameState&);
using SFXRemovalDiagnostic=void(*)(const ActiveSFX&,std::int32_t,void* object);
void Remove_Object_SFX(SoundManagerStorage&,void* object,AudioFrameState&,SFXRemovalDiagnostic diagnostic=nullptr);
// Whole-owner teardown also drains disabled managers. Ordinary clear keeps its enable gate.
void Drain_Active_SFX(SoundManagerStorage&,AudioFrameState&);
void Clear_Active_SFX(SoundManagerStorage&,AudioFrameState&);
}
