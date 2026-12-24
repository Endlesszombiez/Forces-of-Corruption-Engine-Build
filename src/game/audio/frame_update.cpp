#include "game/audio/frame_update.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/audio/sample_playback.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "core/hook.hpp"
#include <xmmintrin.h>
namespace {
struct FixedBankView {
    void* Mixer;std::uint8_t Padding08[4];std::int32_t Paused;
    std::uint32_t LastTime;std::uint8_t Padding14[0x14];audio::FixedChannel Channels[16];
};
static_assert(sizeof(FixedBankView)==sizeof(audio::FixedSampleBank) && offsetof(FixedBankView,Channels)==0x28);
}
std::uint32_t& audio::Last_Miles_Service_Tick() noexcept {static std::uint32_t last=0;return last;}
bool audio::Advance_Volume_Ramp(void* base, std::uint32_t index, std::int32_t new_last) {
    if (index > 3) {
        return false;
    }
    auto& entry=static_cast<AudioFrameState*>(base)->Volumes[index];
    // Unsigned difference of two 32-bit values, converted as an unsigned count.
    const std::uint32_t delta = static_cast<std::uint32_t>(new_last) - static_cast<std::uint32_t>(entry.Last);
    entry.Last = static_cast<std::uint32_t>(new_last);
    if (entry.Rate == 0.0f) {
        return false;
    }
    bool moved = false;
    const float rate = entry.Rate;
    if (rate > 0.0f) {
        const float value = static_cast<float>(delta) * rate + entry.Value;
        entry.Value = (value < entry.Limit) ? value : entry.Limit;
        moved = true;
    } else if (0.0f > rate) {
        const float value = static_cast<float>(delta) * rate + entry.Value;
        entry.Value = (value > entry.Limit) ? value : entry.Limit;
        moved = true;
    }
    if (entry.Value == entry.Limit) {
        entry.Rate = 0.0f;
    }
    return moved;
}
void leaf::Update_Sample_Channels_NJ(void* self,std::uint32_t time) {
    auto* owner=static_cast<FixedBankView*>(self);
    if(!owner->Paused) {
        for(auto& channel:owner->Channels) {
            if(!channel.Sample || channel.Active!=1) continue;
            if(channel.FadeSeconds>0.0f && 1.0f>channel.Fade) {
                const std::uint32_t delta=time-owner->LastTime;
                const auto ticks=delta>1?delta:1;
                const float fade=static_cast<float>(ticks)/(channel.FadeSeconds*1000.0f)+channel.Fade;
                channel.Fade=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fade),_mm_set_ss(1.0f)));
            }
            const float volume=Get_Table_Value_Scaled_Entry(owner->Mixer,channel.Category2?2:1);
            audio::Set_Sample_Volume_Pan(channel.Sample,(volume*channel.Volume)*channel.Fade,channel.Pan);
            if(channel.Id) {
                audio::FixedChannel* other=nullptr;
                for(auto& candidate:owner->Channels) if(candidate.Active==1 && candidate.Id==channel.Id) {other=&candidate;break;}
                if(other && other->Active && other->Sample && audio::Sample_Status(other->Sample)!=2) continue;
            }
            if(channel.StartsLeft) {
                channel.StartsLeft=static_cast<std::int32_t>(static_cast<std::uint32_t>(channel.StartsLeft)-1);
                if(channel.StartsLeft<=0) {channel.Active=0;continue;}
            }
            audio::Start_Sample(channel.Sample);
        }
    }
    owner->LastTime=time;
}
void leaf::Update_Fixed_Sample_Volumes(void* self, float category, float master) {
    auto* group = static_cast<FixedBankView*>(self);
    for (auto& sample : group->Channels) {
        if (sample.Active == 1)
            audio::Set_Sample_Volume_Pan(
                sample.Sample, ((category * sample.Volume) * master) * sample.Fade, sample.Pan);
    }
}
void leaf::Update_Dynamic_Sample_Volumes(void* self, float category, float master) {
    auto* group = static_cast<audio::SamplePool3D*>(self);
    for (std::int32_t i = 0; i < group->Count; ++i) {
        auto& sample = group->Voices[i];
        if (sample.Active == 1)
            audio::Set_Sample_Volume_Pan(sample.Handle,
                ((category * sample.Volume) * master) * sample.Multiplier,.5f);
    }
}
void leaf::Update_Audio_Listener_VX(void* self,std::uint32_t tick,const float* position,const float* front,const float* up) {
    auto* audio=static_cast<audio::AudioFrameState*>(self);
    if(!audio->Enabled || !audio->Driver || !audio->Active) return;
    if(audio->Pause<=0) {
        for(std::int32_t i=0;i<3;++i) audio->Position[i]=position[i];
        for(std::int32_t i=0;i<3;++i) audio->Front[i]=front[i];
        for(std::int32_t i=0;i<3;++i) audio->Up[i]=up[i];
        // IAT verified: 1407fdbf0 AIL_set_listener_3D_position, 1407fdbf8 orientation.
        audio::Miles_Drivers().ListenerPosition(audio->Listener,position[0],position[1],position[2]);
        audio::Miles_Drivers().ListenerOrientation(audio->Listener,front[0],front[1],front[2],up[0],up[1],up[2]);
        Update_Sample_Channels_NJ(&audio->Fixed,tick);
        audio::Update_3D_Samples(&audio->Dynamic,static_cast<std::int32_t>(tick));
        Update_Stream_Fades_ND(&audio->Music,tick);Update_Stream_Fades_NI(&audio->Ambient,tick);
        auto advance=[&](std::uint32_t index) {return audio::Advance_Volume_Ramp(self,index,static_cast<std::int32_t>(tick));};
        advance(0); const float master=audio->Volumes[0].Value;
        if(advance(1)) {Update_Fixed_Sample_Volumes(&audio->Fixed,audio->Volumes[1].Value,master);Update_Dynamic_Sample_Volumes(&audio->Dynamic,audio->Volumes[1].Value,master);}
        if(advance(2)) Update_Ambient_Stream_Volumes(&audio->Ambient,audio->Volumes[2].Value,master);
        if(advance(3)) Update_Music_Stream_Volumes(&audio->Music,audio->Volumes[3].Value,master);
        if(tick-audio::Last_Miles_Service_Tick()>125) {
            // IAT 1407fdb18 = AIL_serve, no arguments.
            audio::Miles_Drivers().Serve();audio::Last_Miles_Service_Tick()=tick;
        }
    }
    audio->Last=tick;
}
REIMPL_REPLACE(0x14021d2f0,audio::Advance_Volume_Ramp);
REIMPL_REPLACE(0x140227f20,leaf::Update_Sample_Channels_NJ);
REIMPL_REPLACE(0x1402286e0,leaf::Update_Fixed_Sample_Volumes);
REIMPL_REPLACE(0x14022a140,leaf::Update_Dynamic_Sample_Volumes);
REIMPL_REPLACE(0x14021caf0,leaf::Update_Audio_Listener_VX);
