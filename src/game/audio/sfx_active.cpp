#include "sfx_active.hpp"
#include "frame_update.hpp"
#include "lifecycle.hpp"
#include "sample_playback.hpp"
#include "game/statics/msvc_stl.hpp"
#include <bit>
#include <cstring>
namespace audio {
namespace {
ActiveSFX& Record(SoundManagerStorage& manager,std::int32_t index) {
 return *static_cast<ActiveSFX*>(manager.Active.Vector[index]);
}
void Erase(SoundManagerStorage& manager,std::int32_t index) {
 auto& array=manager.Active;
 auto* record=array.Vector[index];
 const auto trailing=array.ActiveCount-index-1;
 if(trailing)std::memmove(array.Vector+index,array.Vector+index+1,static_cast<std::size_t>(trailing)*sizeof(void*));
 --array.ActiveCount;
 game_stl::Game_Delete(record,sizeof(ActiveSFX));
}
void FadeOrErase(SoundManagerStorage& manager,std::int32_t index,float duration,std::int32_t frameRate,AudioFrameState& frame) {
 auto& record=Record(manager,index);
 // Unordered duration enters the fade branch, matching recovered comparisons.
 if(!(0.0f>=duration)) {
  if(!record.Fading){record.Fading=1;record.Remaining=1.0f;record.FadeStep=(1.0f/static_cast<float>(frameRate))/duration;}
 } else {Stop_SFX_Playback(record,frame);Erase(manager,index);}
}
}
bool Stop_SFX_Playback(ActiveSFX& record,AudioFrameState& frame) {
 if(!record.Playback)return false;
 const auto generation=std::bit_cast<std::int32_t>(record.Playback);
 bool stopped=false;
 if(record.Kind<2 && record.Sample>=0 && record.Sample<16) {
  const auto& slot=frame.Fixed.Slots[record.Sample];
  // Completion may clear Active while retaining this generation and its data.
  if(slot.Id==generation){Clear_Sample_Slot(&frame.Fixed,record.Sample);record.Sample=-1;stopped=true;}
 } else if(record.Kind>=2 && record.Kind<=3 && record.Stream>=0 && record.Stream<frame.Dynamic.Count && record.Stream<32) {
  const auto& slot=frame.Dynamic.Slots[record.Stream];
  // Completion may clear Active while retaining this generation and its data.
  if(slot.Id==generation){Clear_Stream_Sample(&frame.Dynamic,record.Stream);record.Stream=-1;stopped=true;}
 }
 if(stopped){record.State=0;record.Playback=0;}
 return stopped;
}
std::uint32_t Stop_SFX_Definition(SoundManagerStorage& manager,const void* definition,float duration,std::int32_t frameRate,AudioFrameState& frame) {
 if(!definition)return 0;
 std::uint32_t found=0;
 for(auto index=manager.Active.ActiveCount;index-->0;){auto& record=Record(manager,index);if(record.Definition==definition && (record.Kind==0 || record.Kind==2)){FadeOrErase(manager,index,duration,frameRate,frame);found=1;}}
 return found;
}
std::uint32_t Stop_Attached_SFX(SoundManagerStorage& manager,const void* definition,const void* object,float duration,std::int32_t frameRate,AudioFrameState& frame) {
 if(!definition || !object)return 0;
 std::uint32_t found=0;
 for(auto index=manager.Active.ActiveCount;index-->0;){auto& record=Record(manager,index);if(record.Definition==definition && record.Attached==object && (record.Kind==1 || record.Kind==3)){FadeOrErase(manager,index,duration,frameRate,frame);found=1;}}
 return found;
}
void Remove_Object_SFX(SoundManagerStorage& manager,void* object,AudioFrameState& frame,SFXRemovalDiagnostic diagnostic) {
 for(auto index=manager.Active.ActiveCount;index-->0;){auto& record=Record(manager,index);
  if(record.CallbackOwner==object){record.CallbackOwner=nullptr;record.NextEvent=nullptr;}
  if(!record.Attached || record.Attached!=object)continue;
  if(diagnostic)diagnostic(record,index,object);
  if(record.Kind==1 || record.Kind==3)Stop_SFX_Playback(record,frame);
  Erase(manager,index);
 }
}
void Drain_Active_SFX(SoundManagerStorage& manager,AudioFrameState& frame) {
 for(auto index=manager.Active.ActiveCount;index-->0;){Stop_SFX_Playback(Record(manager,index),frame);Erase(manager,index);}
}
void Clear_Active_SFX(SoundManagerStorage& manager,AudioFrameState& frame) {
 if(manager.Enabled)Drain_Active_SFX(manager,frame);
}
}

#include "core/hook.hpp"
namespace leaf {
void Clear_Active_Sfx_UA(void* self) {
 audio::Clear_Active_SFX(*static_cast<audio::SoundManagerStorage*>(self),audio::Primary_Audio());
}
}
REIMPL_REPLACE(0x1402d6f20,leaf::Clear_Active_Sfx_UA);
