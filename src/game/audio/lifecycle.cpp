#include "game/audio/lifecycle.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/audio/stream_playback.hpp"
#include "game/profile/player_profile.hpp"
#include "game/io/archive_manager.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/core/debug.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace audio {
void Construct_Audio(AudioFrameState& owner) {
    owner={};
    leaf::Construct_Record_Block_Manager_LQ(&owner.Dynamic);
    try{leaf::Construct_List_State_LT(&owner.Ambient);}
    catch(...){leaf::Destroy_Record_Map_Owner_QP(&owner.Dynamic);owner={};throw;}
    Reset_Audio(owner);
}
void Reset_Audio(AudioFrameState& owner) {
    leaf::Shutdown_Audio_UU(&owner);
    Close_Fixed_Sample_Bank(&owner.Fixed);
    leaf::Reset_Record_Blocks_KW(&owner.Dynamic);
    leaf::Reset_Music_Streams(&owner.Music);
    Close_Owned_Stream_List(&owner.Ambient);owner.Ambient.NextId=0;
    owner.Enabled=owner.Active=0;owner.Pause=0;owner.Last=0;
    std::memset(owner.Position,0,sizeof owner.Position);
    std::memset(owner.Front,0,sizeof owner.Front);
    std::memset(owner.Up,0,sizeof owner.Up);
    owner.DistanceScale=owner.Scale=1;
    for(auto& volume:owner.Volumes)volume={-1,-1,0,0xbf800000,0};
}
void Destroy_Audio(AudioFrameState& owner) {
    leaf::Shutdown_Audio_UU(&owner);
    leaf::Destroy_List_State_LT(&owner.Ambient);
    if(owner.Dynamic.Cache.Names.Head)leaf::Destroy_Record_Map_Owner_QP(&owner.Dynamic);
    owner={};
}
namespace {
struct PrimaryStorage {
    AudioFrameState Value{};bool Constructed=false;
    ~PrimaryStorage(){if(Constructed)Destroy_Audio(Value);}
};
PrimaryStorage& Storage(){(void)The_Archive_Manager();static PrimaryStorage storage;return storage;}
}
AudioFrameState& Primary_Audio(){auto& s=Storage();if(!s.Constructed){Construct_Audio(s.Value);s.Constructed=true;}return s.Value;}
void Destroy_Primary_Audio(){auto& s=Storage();if(s.Constructed){Destroy_Audio(s.Value);s.Constructed=false;}}
}
namespace leaf {
void Shutdown_Audio_UU(void* self) {
    auto& p=*static_cast<audio::AudioFrameState*>(self);
    audio::Drain_Primary_Sound_Playback(p);
    if(!p.Enabled)return;
    audio::Close_Fixed_Sample_Bank(&p.Fixed);
    audio::Close_Sample_Pool(&p.Dynamic);
    audio::Close_Stream_Pair(&p.Music);
    audio::Close_Owned_Stream_List(&p.Ambient);
    if(p.Driver){audio::Miles_Drivers().Close(p.Driver);p.Driver=nullptr;}
    if(p.Listener){audio::Miles_Drivers().Close(p.Listener);p.Listener=nullptr;}
    audio::Miles_Drivers().Shutdown();
    p.Enabled=p.Active=0;p.Pause=0;p.Last=0;
    std::memset(p.Position,0,sizeof p.Position);
    std::memset(p.Front,0,sizeof p.Front);p.Front[2]=1;
    std::memset(p.Up,0,sizeof p.Up);p.Up[1]=1;
    p.DistanceScale=p.Scale=1;
}
void Set_Miles_Provider_UB() {
    // Original copies 30 bytes, including the literal's trailing NUL, then
    // assigns all 30 bytes to the profile string before saving it.
    player_profile::Global().MSS3DProviderName.assign("Miles Fast 2D Positional Audio",0x1e);
    (&player_profile::Global())->PlayerProfileClass::Save();
}
bool Initialize_Audio_VB(void* self,std::int32_t language,std::uint8_t flag) {
    auto* audio=static_cast<audio::AudioFrameState*>(self);
    auto& settings=audio::Driver_Settings();
    if(settings.Disabled){audio::Trace_Audio_Startup("disabled");return false;}
    if(audio->Enabled){audio::Trace_Audio_Startup("already_open");return true;} // Already owns its live driver lifetime.
    audio::Trace_Audio_Startup("provider");
    if(settings.ResetProvider){Set_Miles_Provider_UB();settings.ResetProvider=0;}
    const auto reset=[] {audio::Trace_Audio_Startup("failed");Set_Miles_Provider_UB();return false;};
    auto drivers=audio::Open_Digital_Drivers(settings.RedistDirectory.c_str());
    if(!drivers)return reset();
    audio->Driver=drivers.TwoD;audio->Listener=drivers.ThreeD;
    struct PublishedDrivers {
        audio::AudioFrameState* Owner;bool Transferred=false;
        ~PublishedDrivers(){if(!Transferred){
            audio::Close_Owned_Stream_List(&Owner->Ambient);
            audio::Close_Stream_Pair(&Owner->Music);
            audio::Close_Sample_Pool(&Owner->Dynamic);
            audio::Close_Fixed_Sample_Bank(&Owner->Fixed);
            Owner->Driver=Owner->Listener=nullptr;
        }}
    } published{audio};
    audio::Trace_Audio_Startup("driver_log");
    const char* log="_Audio_Drivers.txt";
    Log_To_File_TZ(log,"Using 64-Bit Miles Sound System - MSS_VERSION %s; AIL_MSS_version %s\n","8.0c",drivers.Version);
    auto logConfig=[&](const audio::DigitalConfiguration& config,const char* format) {Log_To_File_TZ(log,format,config.Rate,audio::Digital_Format(config.Format),config.Format,config.Name);};
    logConfig(drivers.Config2D,"Audio: MSS2DDigitalDriverHandle: rate %d, format '%s' (%d), name '%s'\n");
    if(drivers.Multichannel)logConfig(drivers.Config3D,"Audio: MSS3DDigitalDriverHandle: rate %d, format '%s' (%d), name '%s'\n");
    Debug_Printf("AudioClass: 3D audio currently using MSS multichannel spec: '%s'\n",audio::Speaker_Name(drivers.Speaker[0]));
    const float gains[]={*player_profile::Field<float>(&PlayerProfileClass::VolumeMaster),*player_profile::Field<float>(&PlayerProfileClass::VolumeSFX),*player_profile::Field<float>(&PlayerProfileClass::VolumeSpeech),*player_profile::Field<float>(&PlayerProfileClass::VolumeMusic)};
    audio::Initialize_Driver_Volumes(self,gains);
    Log_To_File_TZ(log,"MSS: Default mixer channels / max samples = %d\n",drivers.DefaultChannels);
    if(drivers.DirectSound)Log_To_File_TZ(log,"MSS: Queried DirectSound is 0x%p",drivers.DirectSound);
    else Log_To_File_TZ(log,"MSS: Queried DirectSound is NULL");
    audio::Trace_Audio_Startup("music");
    auto result=static_cast<std::uint8_t>(audio::Start_Timed_Entry(&audio->Music,reinterpret_cast<std::uintptr_t>(self)));
    if(result==1) {
        audio::Trace_Audio_Startup("samples");
        result=static_cast<std::uint8_t>(Initialize_Sound_Samples_UW(&audio->Fixed,self,language));
        if(result==1) {
  
            audio::Trace_Audio_Startup("pool");
            result=static_cast<std::uint8_t>(Initialize_Sample_Pool_UY(&audio->Dynamic,self));
            if(result==1) {
                audio::Trace_Audio_Startup("ambient");
                result=static_cast<std::uint8_t>(audio::Start_Timed_Entry_Clear_28(&audio->Ambient,reinterpret_cast<std::uintptr_t>(self)));
            }
        }
    }
    // flag is read and retained by the original, but none of these recovered
    // helpers reads its extra register position.
    (void)flag;
    if(result) {
        audio::Initialize_Driver_Fields(self);
        drivers.Release();published.Transferred=true;
        audio::Trace_Audio_Startup("ready");
        return true;
    }
    audio::Close_Owned_Stream_List(&audio->Ambient);
    audio::Close_Stream_Pair(&audio->Music);
    audio::Close_Sample_Pool(&audio->Dynamic);
    audio::Close_Fixed_Sample_Bank(&audio->Fixed);
    published.Transferred=true;
    drivers.Close();audio->Driver=audio->Listener=nullptr;
    return reset();
}
}
REIMPL_REPLACE(0x14021c2f0,leaf::Initialize_Audio_VB);
REIMPL_REPLACE(0x14021c940,leaf::Shutdown_Audio_UU);
REIMPL_REPLACE(0x14021d380,leaf::Set_Miles_Provider_UB);

#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
namespace leaf {
void* Construct_Composite_Block_PP(void* self) {audio::Construct_Audio(*static_cast<audio::AudioFrameState*>(self));return self;}
REIMPL_REPLACE(0x14021c140, leaf::Construct_Composite_Block_PP);
}

#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
namespace leaf {
std::uint64_t Reset_Composite_Block_NB(void* self) {audio::Reset_Audio(*static_cast<audio::AudioFrameState*>(self));return 0;}
REIMPL_REPLACE(0x14021d1b0,leaf::Reset_Composite_Block_NB);
}

#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
namespace leaf {
void Reset_Composite_Ranges_RI(void* self) {audio::Destroy_Audio(*static_cast<audio::AudioFrameState*>(self));}
REIMPL_REPLACE(0x14021c230, leaf::Reset_Composite_Ranges_RI);
}

#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
namespace leaf {
std::int32_t Initialize_Sound_Defaults_QD() { (void)audio::Primary_Audio();return 0; }
REIMPL_REPLACE(0x140014d60, leaf::Initialize_Sound_Defaults_QD);
}

#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
namespace leaf {
void Destroy_Static_Audio_System_ADE() {audio::Destroy_Primary_Audio();}
REIMPL_REPLACE(0x1407ed730, leaf::Destroy_Static_Audio_System_ADE);
}
