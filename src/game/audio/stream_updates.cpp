#include "game/audio/stream_playback.hpp"
#include "game/audio/stream_updates.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstring>
namespace {
using audio::MusicStream;using audio::MusicStreams;
std::int32_t Increment(std::int32_t value) { return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(value)+1); }
void Close(void* handle) { const auto& api=audio::Miles_Streams();api.Pause(handle,1);api.Close(handle); }
void Reset_Stream(MusicStream& stream) {
    stream.Handle=nullptr;stream.Volume=0;stream.TargetVolume=0;stream.FadeRate=0;
    stream.Held=0;stream.Restart=0;stream.State=0;
}
// MINSS/MAXSS choose the target on unordered comparisons.
void Fade(MusicStreams* owner,MusicStream* fade,std::uint32_t ticks) {
    if(fade->FadeRate==0)return;
    const float change=static_cast<float>(static_cast<std::uint64_t>(ticks))*fade->FadeRate+fade->Volume;
    if(fade->FadeRate>0)fade->Volume=change<fade->TargetVolume ? change : fade->TargetVolume;
    else if(fade->FadeRate<0)fade->Volume=change>fade->TargetVolume ? change : fade->TargetVolume;
    if(fade->Volume==fade->TargetVolume)fade->FadeRate=0;
    const float volume=leaf::Get_Table_Value_Scaled_Entry(owner->Owner,3)*fade->Volume;
    leaf::Set_Stream_Sample_Volume_Pan(fade->Handle,volume>0 ? volume : 0,.5f);
}
}
void* leaf::Initialize_Music_Streams(void* self) {
    Reset_Music_Streams(self);
    return self;
}
REIMPL_REPLACE(0x14022bb60, leaf::Initialize_Music_Streams);
void leaf::Reset_Music_Streams(void* self) {
    auto* music = static_cast<MusicStreams*>(self);
    music->Owner = nullptr;
    music->Active = 0;
    music->PauseDepth = 0;
    music->LastTime = 0;
    Reset_Stream(music->Current);
    Reset_Stream(music->Next);
}
REIMPL_REPLACE(0x14022bba0, leaf::Reset_Music_Streams);
void leaf::Pause_Music_Streams(void* self) {
    auto* music = static_cast<MusicStreams*>(self);
    auto depth = music->PauseDepth;
    if (depth > 0) {
        music->PauseDepth = Increment(depth);
        return;
    }
    if (depth == 0) {
        if (music->Current.Handle)
            audio::Miles_Streams().Pause(music->Current.Handle, 1);
        if (music->Next.Handle)
            audio::Miles_Streams().Pause(music->Next.Handle, 1);
        depth = Increment(music->PauseDepth);
    }
    music->PauseDepth = depth > 0 ? depth : 0;
}
REIMPL_REPLACE(0x14022be40, leaf::Pause_Music_Streams);
void leaf::Resume_Music_Streams(void* self) {
    auto* music = static_cast<MusicStreams*>(self);
    if (music->PauseDepth <= 0) {
        music->PauseDepth = 0;
        return;
    }
    --music->PauseDepth;
    if (music->PauseDepth <= 0) {
        if (music->Current.Handle && music->Current.Held == 0)
            audio::Miles_Streams().Pause(music->Current.Handle, 0);
        if (music->Next.Handle)
            audio::Miles_Streams().Pause(music->Next.Handle, 0);
        music->PauseDepth = music->PauseDepth > 0 ? music->PauseDepth : 0;
    }
}
REIMPL_REPLACE(0x14022bea0, leaf::Resume_Music_Streams);
void leaf::Update_Music_Stream_Volumes(void* self, float category, float master) {
    auto* music = static_cast<MusicStreams*>(self);
    if (music->Active) {
        if (music->Current.Handle) {
            const float volume = (category * music->Current.Volume) * master;
            // comiss/ja maps nonpositive values AND NaN to positive zero.
            Set_Stream_Sample_Volume_Pan(music->Current.Handle, volume > 0.0f ? volume : 0.0f, 0.5f);
        }
        if (music->Next.Handle) {
            const float volume = (category * music->Next.Volume) * master;
            Set_Stream_Sample_Volume_Pan(music->Next.Handle, volume > 0.0f ? volume : 0.0f, 0.5f);
        }
    }
}
REIMPL_REPLACE(0x14022bf90, leaf::Update_Music_Stream_Volumes);

void leaf::Update_Stream_Fades_ND(void* self,std::uint32_t tick) {
    auto* owner=static_cast<MusicStreams*>(self); if(!owner->Active) return;
    if(!owner->PauseDepth) {
        if(owner->Current.Handle) {
            const auto elapsed=tick-owner->LastTime; Fade(owner,&owner->Current,elapsed>1 ? elapsed : 1);
            // Miles imports AIL_stream_status / AIL_start_stream, exact IAT slots.
            if(owner->Current.Restart==1 && audio::Miles_Streams().Status(owner->Current.Handle)==2)
                audio::Miles_Streams().Start(owner->Current.Handle);
        }
        if(owner->Next.Handle) Fade(owner,&owner->Next,tick-owner->LastTime);
    }
    owner->LastTime=tick;
}
REIMPL_REPLACE(0x14022bc20,leaf::Update_Stream_Fades_ND);
void leaf::Retarget_Stream_Fade(void* self, float seconds) {
    auto* slot = static_cast<MusicStreams*>(self);
    if (slot->Active == 0) {
        return;
    }
    void* driver=nullptr;
    std::memcpy(&driver,static_cast<std::uint8_t*>(slot->Owner)+0xff0,sizeof driver);
    if (driver == nullptr) {
        return;
    }
    if (slot->Current.Handle != nullptr) {
        if (slot->Next.Handle != nullptr) {
            Close(slot->Next.Handle);
            slot->Next.Held = 0;
        }
        const float start = slot->Current.Volume;
        const float negated_seconds = -seconds;  // xorps with the sign mask
        slot->Next.Volume = start;
        slot->Next.Handle = slot->Current.Handle;
        slot->Next.State = static_cast<std::int32_t>(slot->Current.State);
        slot->Next.TargetVolume = 0;
        slot->Current.Handle = nullptr;
        slot->Current.Volume = 0.0f;  // the original stores a zero qword over +0x20
        slot->Current.TargetVolume = 0;
        slot->Current.FadeRate = 0;
        slot->Current.State = 0;
        slot->Next.FadeRate = (start / 1000.0f) / negated_seconds;  // 1000.0f at 0x1408007f8
    }
    slot->Current.Held = 0; slot->Current.Restart = 0;
}


REIMPL_REPLACE(0x14022c200, leaf::Retarget_Stream_Fade);

void audio::Pause_Current_Music(void* self) {
    auto& p=*static_cast<MusicStreams*>(self);
    if(!p.Active || !p.Current.Handle || p.Current.Held)return;
    if(!p.PauseDepth)Miles_Streams().Pause(p.Current.Handle,1);
    p.Current.Held=1;
}
void audio::Resume_Current_Music(void* self) {
    auto& p=*static_cast<MusicStreams*>(self);
    if(!p.Active || !p.Current.Handle || p.Current.Held!=1)return;
    if(!p.PauseDepth)Miles_Streams().Pause(p.Current.Handle,0);
    p.Current.Held=0;
}
REIMPL_REPLACE(0x14022c2b0,audio::Pause_Current_Music);
REIMPL_REPLACE(0x14022c2f0,audio::Resume_Current_Music);
