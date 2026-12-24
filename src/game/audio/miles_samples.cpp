#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/audio/miles_drivers.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include <mutex>
#include <system_error>
#include <windows.h>
namespace
{
std::once_flag initialized;
audio::MilesSampleAPI samples{};
audio::MilesDriverAPI drivers{};
audio::MilesStreamAPI streams{};
HMODULE milesModule=nullptr;
struct Library
{
    HMODULE Module;
    ~Library()
    {
        if (Module)
            FreeLibrary(Module);
    }
};
template <class T> T Resolve(HMODULE module, const char *name)
{
    auto function = GetProcAddress(module, name);
    if (!function)
        throw std::system_error(GetLastError(), std::system_category(), name);
    return reinterpret_cast<T>(function);
}
} // namespace
void audio::Initialize_Miles_Samples(const wchar_t *path)
{
    std::call_once(initialized, [path] {
        const DWORD flags = LOAD_LIBRARY_SEARCH_DEFAULT_DIRS | (path ? LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR : 0);
        Library library{LoadLibraryExW(path ? path : L"mss64.dll", nullptr, flags)};
        if (!library.Module)
            throw std::system_error(GetLastError(), std::system_category(), "Load Miles sample library");
        MilesSampleAPI staged{};
        staged.Status = Resolve<decltype(staged.Status)>(library.Module, "AIL_sample_status");
        staged.End = Resolve<MilesSampleAPI::Control>(library.Module, "AIL_end_sample");
        staged.Stop = Resolve<MilesSampleAPI::Control>(library.Module, "AIL_stop_sample");
        staged.Resume = Resolve<MilesSampleAPI::Control>(library.Module, "AIL_resume_sample");
        staged.Allocate = Resolve<decltype(staged.Allocate)>(library.Module, "AIL_allocate_sample_handle");
        staged.Release = Resolve<MilesSampleAPI::Control>(library.Module, "AIL_release_sample_handle");
        staged.Init = Resolve<decltype(staged.Init)>(library.Module, "AIL_init_sample");
        staged.SetFile = Resolve<decltype(staged.SetFile)>(library.Module, "AIL_set_sample_file");
        staged.LastError = Resolve<decltype(staged.LastError)>(library.Module, "AIL_last_error");
        staged.Start = Resolve<MilesSampleAPI::Control>(library.Module, "AIL_start_sample");
        staged.Rate = Resolve<decltype(staged.Rate)>(library.Module, "AIL_sample_playback_rate");
        staged.SetRate = Resolve<decltype(staged.SetRate)>(library.Module, "AIL_set_sample_playback_rate");
        staged.SetLoops = Resolve<decltype(staged.SetLoops)>(library.Module, "AIL_set_sample_loop_count");
        staged.VolumePan = Resolve<decltype(staged.VolumePan)>(library.Module, "AIL_set_sample_volume_pan");
        staged.Position = Resolve<decltype(staged.Position)>(library.Module, "AIL_set_sample_3D_position");
        staged.Distances = Resolve<decltype(staged.Distances)>(library.Module, "AIL_set_sample_3D_distances");
        MilesDriverAPI stagedDrivers{};
        stagedDrivers.ListenerPosition=Resolve<decltype(stagedDrivers.ListenerPosition)>(library.Module,"AIL_set_listener_3D_position");
        stagedDrivers.ListenerOrientation=Resolve<decltype(stagedDrivers.ListenerOrientation)>(library.Module,"AIL_set_listener_3D_orientation");
        stagedDrivers.Serve=Resolve<decltype(stagedDrivers.Serve)>(library.Module,"AIL_serve");
        stagedDrivers.SetRedist=Resolve<decltype(stagedDrivers.SetRedist)>(library.Module,"AIL_set_redist_directory");
        stagedDrivers.Startup=Resolve<decltype(stagedDrivers.Startup)>(library.Module,"AIL_startup");
        stagedDrivers.Shutdown=Resolve<decltype(stagedDrivers.Shutdown)>(library.Module,"AIL_shutdown");
        stagedDrivers.SetFiles=Resolve<decltype(stagedDrivers.SetFiles)>(library.Module,"AIL_set_file_callbacks");
        stagedDrivers.Open=Resolve<decltype(stagedDrivers.Open)>(library.Module,"AIL_open_digital_driver");
        stagedDrivers.Close=Resolve<decltype(stagedDrivers.Close)>(library.Module,"AIL_close_digital_driver");
        stagedDrivers.Configuration=Resolve<decltype(stagedDrivers.Configuration)>(library.Module,"AIL_digital_configuration");
        stagedDrivers.Speakers=Resolve<decltype(stagedDrivers.Speakers)>(library.Module,"AIL_speaker_configuration");
        stagedDrivers.GetPreference=Resolve<decltype(stagedDrivers.GetPreference)>(library.Module,"AIL_get_preference");
        stagedDrivers.SetPreference=Resolve<decltype(stagedDrivers.SetPreference)>(library.Module,"AIL_set_preference");
        stagedDrivers.PlatformProperty=Resolve<decltype(stagedDrivers.PlatformProperty)>(library.Module,"AIL_platform_property");
        MilesStreamAPI stagedStreams{};
        stagedStreams.Open=Resolve<decltype(stagedStreams.Open)>(library.Module,"AIL_open_stream");
        stagedStreams.Start=Resolve<decltype(stagedStreams.Start)>(library.Module,"AIL_start_stream");
        stagedStreams.SetLoops=Resolve<decltype(stagedStreams.SetLoops)>(library.Module,"AIL_set_stream_loop_count");
        stagedStreams.Sample=Resolve<decltype(stagedStreams.Sample)>(library.Module,"AIL_stream_sample_handle");
        stagedStreams.Pause=Resolve<decltype(stagedStreams.Pause)>(library.Module,"AIL_pause_stream");
        stagedStreams.Close=Resolve<decltype(stagedStreams.Close)>(library.Module,"AIL_close_stream");
        stagedStreams.Status=Resolve<decltype(stagedStreams.Status)>(library.Module,"AIL_stream_status");
        HMODULE pinned = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                                reinterpret_cast<LPCWSTR>(staged.Status), &pinned))
            throw std::system_error(GetLastError(), std::system_category(), "Pin Miles sample library");
        samples = staged;
        drivers = stagedDrivers;
        streams = stagedStreams;
        milesModule=library.Module;
    });
}
const audio::MilesSampleAPI &audio::Miles_Samples()
{
    Initialize_Miles_Samples();
    return samples;
}
std::uint32_t audio::Sample_Status(void *sample)
{
    return sample ? Miles_Samples().Status(sample) : 2;
}
void audio::End_Sample(void *sample)
{
    if (sample)
        Miles_Samples().End(sample);
}
std::uint32_t leaf::Sample_Status_Or_Done(void *sample)
{
    return audio::Sample_Status(sample);
}
REIMPL_REPLACE(0x14021d4b0, leaf::Sample_Status_Or_Done);
REIMPL_REPLACE(0x14021d4f0, audio::End_Sample);

void *audio::Allocate_Sample(void *driver)
{
    return Miles_Samples().Allocate(driver);
}
void audio::Release_Sample(void *sample)
{
    if (sample)
        Miles_Samples().Release(sample);
}
void audio::Initialize_Sample(void *sample, std::int32_t flags)
{
    if (sample)
        Miles_Samples().Init(sample, flags);
}
void leaf::Call_AIL_Init_Sample_3(void *sample)
{
    // AIL_init_sample is void; incidental RAX from the original tail call is unused.
    audio::Initialize_Sample(sample, 3);
}
REIMPL_REPLACE(0x14021d440, leaf::Call_AIL_Init_Sample_3);
REIMPL_REPLACE(0x14021d5b0, audio::Release_Sample);

void audio::Start_Sample(void *sample) { if (sample) Miles_Samples().Start(sample); }
void audio::Stop_Sample(void *sample) { if (sample) Miles_Samples().Stop(sample); }
void audio::Resume_Sample(void *sample) { if (sample) Miles_Samples().Resume(sample); }
std::int32_t audio::Sample_Rate(void *sample) { return sample ? Miles_Samples().Rate(sample) : 0; }
void audio::Set_Sample_Rate(void *sample, std::int32_t rate) { if (sample) Miles_Samples().SetRate(sample, rate); }
void audio::Set_Sample_Loops(void *sample, std::int32_t loops) { if (sample) Miles_Samples().SetLoops(sample, loops); }
void audio::Set_Sample_Volume_Pan(void *sample, float volume, float pan) { if (sample) Miles_Samples().VolumePan(sample, volume, pan); }
void audio::Set_Sample_Position(void *sample, float x, float y, float z) { if (sample) Miles_Samples().Position(sample, x, y, z); }
void audio::Set_Sample_Distances(void *sample, float maximum, float minimum) { if (sample) Miles_Samples().Distances(sample, maximum, minimum, 0); }
void leaf::Set_Sample_Volume_Pan_Center(void *sample, float volume) { audio::Set_Sample_Volume_Pan(sample, volume, 0.5f); }
REIMPL_REPLACE(0x14021d4d0, audio::Start_Sample);
REIMPL_REPLACE(0x14021d510, audio::Stop_Sample);
REIMPL_REPLACE(0x14021d530, leaf::Set_Sample_Volume_Pan_Center);
REIMPL_REPLACE(0x14021d550, audio::Resume_Sample);
REIMPL_REPLACE(0x14021d570, audio::Sample_Rate);
REIMPL_REPLACE(0x14021d590, audio::Set_Sample_Rate);
REIMPL_REPLACE(0x14021d5d0, audio::Set_Sample_Distances);
REIMPL_REPLACE(0x14021d5f0, audio::Set_Sample_Loops);
REIMPL_REPLACE(0x14021d610, audio::Set_Sample_Position);

const audio::MilesDriverAPI& audio::Miles_Drivers(){Initialize_Miles_Samples();return drivers;}
void* audio::Miles_Module(){Initialize_Miles_Samples();return milesModule;}

const audio::MilesStreamAPI& audio::Miles_Streams(){Initialize_Miles_Samples();return streams;}

void leaf::Set_Stream_Sample_Volume_Pan(void* stream,float volume,float pan){
    if(stream)if(auto* sample=audio::Miles_Streams().Sample(stream))audio::Miles_Samples().VolumePan(sample,volume,pan);
}
REIMPL_REPLACE(0x14021d460,leaf::Set_Stream_Sample_Volume_Pan);
