#include "event_controls.hpp"
#include "fixed_bank.hpp"
#include "frame_update.hpp"
#include "sample_playback.hpp"
#include "stream_list.hpp"
#include "core/hook.hpp"
namespace audio {
bool Set_Fixed_Sample_Volume(void* raw,std::int32_t index,float volume) noexcept {
 auto& bank=*static_cast<FixedSampleBank*>(raw);
 auto& channel=reinterpret_cast<FixedChannel*>(bank.Slots)[index];
 if(!channel.Active)return false;
 channel.Volume=volume;return true;
}
bool Set_3D_Sample_Volume(void* raw,std::int32_t index,float volume) noexcept {
 auto& voice=static_cast<SamplePool3D*>(raw)->Voices[index];
 if(!voice.Active)return false;
 voice.Volume=volume;return true;
}
bool Set_3D_Playback_Position(void* raw,std::int32_t playback,const float* position) noexcept {
 if(!playback)return false;
 auto& pool=*static_cast<SamplePool3D*>(raw);
 for(std::int32_t index=0;index<pool.Count;++index){
  auto& voice=pool.Voices[index];
  // The keyed lookup requires exactly1, unlike both direct volume setters.
  // A matching slot without a handle terminates the search, including duplicates.
  if(voice.Active==1 && voice.Id==playback){
   if(!voice.Handle)return false;
   voice.Position.X=position[0];voice.Position.Y=position[1];voice.Position.Z=position[2];return true;
  }
 }
 return false;
}
bool Has_Listed_Streams(const void* raw) noexcept {return static_cast<const StreamList*>(raw)->Size!=0;}
}
REIMPL_REPLACE(0x140228bd0,audio::Set_Fixed_Sample_Volume);
REIMPL_REPLACE(0x14022ab60,audio::Set_3D_Sample_Volume);
REIMPL_REPLACE(0x14022ab90,audio::Set_3D_Playback_Position);
REIMPL_REPLACE(0x14022cf20,audio::Has_Listed_Streams);
