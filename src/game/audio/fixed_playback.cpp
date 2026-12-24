#include "game/audio/frame_update.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/io/logging.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstring>
#include <limits>
#include <memory>
#include <xmmintrin.h>
namespace {
constexpr char LogName[]="_SFX2DLog.txt";
constexpr char Replaced[]="SFX2DManager: Priority system killing SFX2D index %d (pri %d) for pri %d\n";
constexpr char Missing[]="SFX2DManagerClass::SFX2D_Start ERROR: File %s not in SFX2D megafile.\n";
// Miles takes no buffer length. Reject incomplete RIFF containers before handing
// them over. Other Miles-supported file types still use Miles' format detection.
bool Complete_Riff(const void* buffer,std::uint32_t size) {
    if(size<16)return false;
    const auto* data=static_cast<const unsigned char*>(buffer);
    if(std::memcmp(data,"RIFF",4)!=0)return true;
    auto word=[&](std::uint32_t at){std::uint32_t value;std::memcpy(&value,data+at,4);return value;};
    const auto length=word(4);
    if(length<4 || length>size-8 || std::memcmp(data+8,"WAVE",4)!=0)return false;
    const auto end=length+8;bool format=false,audio=false;
    for(std::uint32_t at=12;at<end;) {
        if(end-at<8)return false;
        const auto bytes=word(at+4);if(bytes>end-at-8)return false;
        if(std::memcmp(data+at,"fmt ",4)==0){if(bytes<16)return false;format=true;}
        if(std::memcmp(data+at,"data",4)==0)audio=true;
        at+=8+bytes;
        if(bytes&1){if(at==end)return false;++at;}
    }
    return format&&audio;
}
struct StagedSample {
    std::unique_ptr<void,void(*)(void*)> Data{nullptr,foundation::Deallocate};
    void* Handle=nullptr;
    ~StagedSample(){if(Handle)audio::Release_Sample(Handle);}
};
}
namespace leaf {
std::int32_t Start_2D_Sample_UK(void* self,const void* filename,std::uint32_t id,std::uintptr_t,
    float volume,std::uint8_t voice,std::int32_t priority,float pan,std::int32_t loops,float rate,float fade) {
    if(!self || !filename)return -1;
    auto* bank=static_cast<audio::FixedSampleBank*>(self);
    auto* owner=static_cast<audio::AudioFrameState*>(bank->Owner);
    if(!owner || !owner->Driver || !bank->Enabled || !(volume>0.0f))return -1;
    auto* samples=reinterpret_cast<audio::FixedChannel*>(bank->Slots);
    int index=-1;
    for(int i=0;i<16;++i) {
        if(!samples[i].Active){index=i;break;}
        if(index==-1 || samples[index].Priority<samples[i].Priority ||
            (samples[index].Priority==samples[i].Priority && samples[i].Started<samples[index].Started))index=i;
    }
    auto& sample=samples[index];
    if(!sample.Sample || (sample.Active && sample.Priority<priority))return -1;
    const auto& name=*static_cast<const std::string*>(filename);
    FileClass file(name);
    if(!file.FileClass::Open(FILE_ACCESS_READ,false)) {
        engine::logging::Write_File(LogName,Missing,name.c_str());return -1;
    }
    const auto bytes=file.FileClass::Size();
    if(bytes<16 || bytes>static_cast<std::uint32_t>((std::numeric_limits<int>::max)()))return -1;
    StagedSample next;
    next.Data.reset(foundation::Allocate(bytes));
    if(file.FileClass::Read(next.Data.get(),bytes)!=static_cast<int>(bytes))return -1;
    file.FileClass::Close();
    if(!Complete_Riff(next.Data.get(),bytes))return -1;
    // A replacement is prepared on its own real handle. The live sample and its
    // data remain untouched on file, allocation, decoder or handle exhaustion.
    next.Handle=audio::Allocate_Sample(owner->Driver);
    if(!next.Handle)return -1;
    audio::Initialize_Sample(next.Handle);
    if(!audio::Miles_Samples().SetFile(next.Handle,next.Data.get(),0)) {
        engine::logging::Write_File(LogName,"SFX2DManager: Unable to load %s - MSS error '%s'\n",name.c_str(),audio::Miles_Samples().LastError());
        return -1;
    }
    const auto nativeRate=audio::Sample_Rate(next.Handle);
    const auto level=fade>0.0f?0.0f:1.0f;
    const auto scaled=Get_Table_Value_Scaled_Entry(owner,voice?2:1);
    audio::Set_Sample_Volume_Pan(next.Handle,(scaled*volume)*level,pan);
    if(!loops)audio::Set_Sample_Loops(next.Handle,0);
    if(rate!=1.0f)audio::Set_Sample_Rate(next.Handle,_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(nativeRate)*rate)));
    if(sample.Active)engine::logging::Write_File(LogName,Replaced,index,sample.Priority,priority);
    // All fallible preparation precedes retirement. Keep exactly sixteen owned
    // bank handles after publication; the previous handle is released once.
    audio::Clear_Sample_Slot(bank,index);
    audio::Release_Sample(sample.Sample);
    sample.Sample=next.Handle;next.Handle=nullptr;
    sample.Buffer=next.Data.release();
    sample.Active=1;sample.Category2=voice;sample.StartsLeft=loops;sample.Priority=priority;
    sample.Paused=bank->PauseDepth>0;sample.Started=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    sample.Volume=volume;sample.FadeSeconds=fade;sample.Fade=level;sample.Pan=pan;
    sample.Rate=nativeRate;sample.Id=std::bit_cast<std::int32_t>(id);
    if(!bank->PauseDepth)audio::Start_Sample(sample.Sample);
    return index;
}
}
REIMPL_REPLACE(0x140228750,leaf::Start_2D_Sample_UK);
