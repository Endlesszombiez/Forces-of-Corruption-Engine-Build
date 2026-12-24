#include "game/audio/stream_playback.hpp"
#include "game/audio/stream_updates.hpp"
#include "game/audio/stream_list.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/localization/language.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/timing/clock.hpp"
#include <cstring>
namespace {
void* Driver(void* owner) {
    void* handle=nullptr;
    if(owner)std::memcpy(&handle,static_cast<std::uint8_t*>(owner)+0xff0,sizeof handle);
    return handle;
}
struct PendingStream {
    void* Handle;
    ~PendingStream(){if(Handle){const auto& api=audio::Miles_Streams();api.Pause(Handle,1);api.Close(Handle);}}
};
}
const char* audio::Speech_Directory() noexcept { return "./Data/Audio/Speech/"; }
std::string audio::Speech_Path(std::string_view sample,int language) {
    if(language<0 || language>=localization::Language_Count)return {};
    std::string path=Speech_Directory();
    path+=localization::Language_Names()[language];path+='\\';path+=sample;
    return path;
}
void leaf::Start_Speech_Stream_TK(void* self,const void* text,float volume) {
    auto& p=*static_cast<audio::StreamList*>(self);
    const auto& filename=*static_cast<const game_stl::String*>(text);
    const auto language=localization::Current_Language();
    if(!filename.Size || volume<0 || volume>1 || static_cast<std::uint32_t>(language)>=localization::Language_Count || p.QueuedHandle || !p.Enabled)return;
    auto* driver=Driver(p.Owner);if(!driver)return;
    auto path=audio::Speech_Path(std::string_view(filename.c_str(),filename.Size),language);
    PendingStream staged{audio::Miles_Streams().Open(driver,path.c_str(),0)};
    if(!staged.Handle){audio::Close_Owned_Queued_Stream(self);return;}
    const float scaled=Get_Table_Value_Scaled_Entry(p.Owner,2)*volume;
    Set_Stream_Sample_Volume_Pan(staged.Handle,scaled>0 ? scaled : 0,.5f);
    audio::Miles_Streams().Start(staged.Handle);
    p.QueuedHandle=staged.Handle;staged.Handle=nullptr;
    p.QueuedVolume=volume;p.QueuedTarget=volume;p.QueuedRate=0;p.QueuedPan=.5f;
    p.QueuedFlags&=0xff00;
    p.QueuedTime=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();p.QueuedPriority=3;
}
bool leaf::Open_Music_Stream_NU(void* self,const void* name,float volume,float fade_in,float fade_out,std::uint8_t loop,std::uint32_t id) {
    auto& p=*static_cast<audio::MusicStreams*>(self);
    auto* driver=Driver(p.Owner);if(!driver || !p.Active || !name)return false;
    const auto& text=*static_cast<const game_stl::String*>(name);
    const auto& api=audio::Miles_Streams();
    PendingStream staged{api.Open(driver,text.c_str(),0)};if(!staged.Handle)return false;
    float level=0,rate=0,current=0;
    if(fade_in>0)rate=(volume/1000.0f)/fade_in;
    else {level=Get_Table_Value_Scaled_Entry(p.Owner,3)*volume;if(!(level>0))level=0;current=volume;}
    Set_Stream_Sample_Volume_Pan(staged.Handle,level,.5f);
    if(loop==1)api.SetLoops(staged.Handle,0);
    if(!p.PauseDepth)api.Start(staged.Handle);
    // Only replace existing music after the open/configuration succeeds.
    Retarget_Stream_Fade(self,fade_out);
    p.Current.Handle=staged.Handle;staged.Handle=nullptr;
    p.Current.Volume=current;p.Current.TargetVolume=volume;p.Current.FadeRate=rate;
    p.Current.State=id;p.Current.Held=0;p.Current.Restart=loop;
    return true;
}
REIMPL_REPLACE(0x14022cf30,leaf::Start_Speech_Stream_TK);
REIMPL_REPLACE(0x14022c030,leaf::Open_Music_Stream_NU);
