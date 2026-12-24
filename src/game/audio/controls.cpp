#include "game/audio/controls.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/audio/frame_update.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "core/hook.hpp"
#include <bit>
namespace audio {
void Pause_All(void* self) {
    auto& p=*static_cast<AudioFrameState*>(self);
    if(!p.Enabled || p.Pause<0)return;
    leaf::Suspend_Active_Samples(&p.Fixed);
    leaf::Pause_Dynamic_Samples(&p.Dynamic);
    leaf::Pause_Music_Streams(&p.Music);
    leaf::Pause_Streams_Nested_CB(&p.Ambient);
    // INC DWORD wraps even at INT_MAX. Avoid C++ signed overflow.
    p.Pause=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(p.Pause)+1u);
}
void Resume_All(void* self) {
    auto& p=*static_cast<AudioFrameState*>(self);
    if(!p.Enabled || p.Pause<=0)return;
    leaf::Resume_Fixed_Samples(&p.Fixed);
    leaf::Release_Update_Lock_CU(&p.Dynamic);
    leaf::Resume_Music_Streams(&p.Music);
    leaf::Resume_Streams_After_Pause_BW(&p.Ambient);
    --p.Pause;
}
void Pause_For_Focus(void* self) {
    auto& p=*static_cast<AudioFrameState*>(self);
    if(!p.Enabled || !p.Active)return;
    Pause_All(self);
    p.Active=0;
}
void Resume_From_Focus(void* self) {
    auto& p=*static_cast<AudioFrameState*>(self);
    if(!p.Enabled || p.Active==1)return;
    Resume_All(self);
    p.Active=1;
}
void Service_With_Preferences(std::int32_t first,std::int32_t second) {
    Set_Service_Preferences(0,std::bit_cast<std::uint32_t>(first),std::bit_cast<std::uint32_t>(second));
    Miles_Drivers().Serve();
}
std::int32_t Set_Service_Preferences(std::uintptr_t,std::uint32_t first,std::uint32_t second) {
    const auto set=Miles_Drivers().SetPreference;
    set(0x23,std::bit_cast<std::int32_t>(first));
    return set(0x2a,std::bit_cast<std::int32_t>(second));
}
}
REIMPL_REPLACE(0x14021ca20,audio::Pause_For_Focus);
REIMPL_REPLACE(0x14021ca80,audio::Resume_From_Focus);
REIMPL_REPLACE(0x14021cd30,audio::Pause_All);
REIMPL_REPLACE(0x14021cd80,audio::Resume_All);
REIMPL_REPLACE(0x14021d130,audio::Set_Service_Preferences);
namespace leaf {
// Original 14021d0f0 consumes only R9D and stack argument five, then tail-jumps
// to void AIL_serve. Its sole direct caller ignores RAX.
void Audio_Set_Service_Preferences_OZ(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::int32_t first,std::int32_t second) {
    audio::Service_With_Preferences(first,second);
}
}
REIMPL_REPLACE(0x14021d0f0,leaf::Audio_Set_Service_Preferences_OZ);
