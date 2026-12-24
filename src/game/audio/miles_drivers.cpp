#include "game/audio/miles_drivers.hpp"
#include "core/hook.hpp"
#include "game/application/development_session.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/timing/clock.hpp"
#include <cstring>
#include <utility>
#include <windows.h>
namespace audio
{
void Trace_Audio_Startup(const char *step) noexcept
{
    if (!engine::development::Current().Enabled)
        return;
    const auto win_error = GetLastError();
    const auto crt_error = errno;
    unsigned long dos_error = 0;
    (void)_get_doserrno(&dos_error);
    std::fprintf(stderr, "Fork audio startup: tick_ms=%llu step=%s\n", GetTickCount64(), step);
    std::fflush(stderr);
    (void)_set_doserrno(dos_error);
    errno = crt_error;
    SetLastError(win_error);
}

AudioDriverSettings &Driver_Settings()
{
    static AudioDriverSettings value;
    return value;
}
void Request_Provider_Reset(std::uint8_t value)
{
    Driver_Settings().ResetProvider = value;
}
DigitalDrivers::DigitalDrivers(DigitalDrivers &&other) noexcept
    : TwoD(std::exchange(other.TwoD, nullptr)), ThreeD(std::exchange(other.ThreeD, nullptr)),
      Started(std::exchange(other.Started, false)), Multichannel(other.Multichannel), Config2D(other.Config2D),
      Config3D(other.Config3D), DefaultChannels(other.DefaultChannels), DirectSound(other.DirectSound)
{
    std::memcpy(Speaker, other.Speaker, sizeof Speaker);
    std::memcpy(Version, other.Version, sizeof Version);
}
DigitalDrivers::~DigitalDrivers()
{
    Close();
}
void DigitalDrivers::Close()
{
    if (TwoD)
    {
        Miles_Drivers().Close(TwoD);
        TwoD = nullptr;
    }
    if (ThreeD)
    {
        Miles_Drivers().Close(ThreeD);
        ThreeD = nullptr;
    }
    if (Started)
    {
        Miles_Drivers().Shutdown();
        Started = false;
    }
}
void DigitalDrivers::Release() noexcept
{
    TwoD = ThreeD = nullptr;
    Started = false;
}
DigitalDrivers Open_Digital_Drivers(const char *redist_directory)
{
    Trace_Audio_Startup("resolve");
    auto &api = Miles_Drivers();
    DigitalDrivers owner;
    Trace_Audio_Startup("redist");
    api.SetRedist(redist_directory);
    Trace_Audio_Startup("startup");
    if (!api.Startup())
        return owner;
    owner.Started = true;
    Trace_Audio_Startup("version");
    LoadStringA(static_cast<HMODULE>(Miles_Module()), 1, owner.Version, sizeof owner.Version);
    Trace_Audio_Startup("callbacks");
    api.SetFiles(leaf::Open_File_Into_MI, leaf::Miles_Close_File_OI, leaf::Audio_File_Seek_OZ,
                 leaf::Audio_File_Read_LW);
    Trace_Audio_Startup("open_stereo");
    owner.TwoD = api.Open(44100, 16, 2, 0);
    if (!owner.TwoD)
        return owner;
    Trace_Audio_Startup("configure_stereo");
    api.Configuration(owner.TwoD, &owner.Config2D.Rate, &owner.Config2D.Format, owner.Config2D.Name);
    Trace_Audio_Startup("open_multichannel");
    owner.ThreeD = api.Open(44100, 16, 16, 0);
    owner.Multichannel = owner.ThreeD != nullptr;
    if (owner.ThreeD)
    {
        Trace_Audio_Startup("configure_multichannel");
        api.Configuration(owner.ThreeD, &owner.Config3D.Rate, &owner.Config3D.Format, owner.Config3D.Name);
    }
    else
    {
        Trace_Audio_Startup("open_fallback");
        owner.ThreeD = api.Open(44100, 16, 2, 0);
    }
    if (!owner.ThreeD)
        return owner;
    Trace_Audio_Startup("speakers");
    api.Speakers(owner.ThreeD, nullptr, nullptr, nullptr, owner.Speaker);
    Trace_Audio_Startup("preferences");
    owner.DefaultChannels = api.GetPreference(1);
    api.SetPreference(1, 64);
    Trace_Audio_Startup("platform");
    if (!api.PlatformProperty(owner.TwoD, 4, &owner.DirectSound, nullptr, nullptr))
        owner.DirectSound = nullptr;
    return owner;
}
const char *Digital_Format(std::int32_t format) noexcept
{
    switch (format)
    {
    case 0:
        return "DIG_F_MONO_8";
    case 1:
        return "DIG_F_MONO_16";
    case 2:
        return "DIG_F_STEREO_8";
    case 3:
        return "DIG_F_STEREO_16";
    case 5:
        return "DIG_F_ADPCM_MONO_16";
    case 7:
        return "DIG_F_ADPCM_STEREO_16";
    case 32:
        return "DIG_F_OUTPUT_FILTER_IN_USE";
    default:
        return "Unknown";
    }
}
const char *Speaker_Name(std::int32_t specification) noexcept
{
    switch (specification)
    {
    case 16:
        return "@ Windows Speaker Configuration";
    case 1:
        return "@ Mono";
    case 2:
        return "@ Stereo Speakers";
    case 32:
        return "@ Stereo Headphones";
    case 48:
        return "@ Dolby Surround";
    case 64:
        return "@ SRS Circle Surround";
    case 72:
        return "@ 4.0 DTS (NEED LEGAL APPROVAL?)";
    case 88:
        return "@ 5.1 DTS (NEED LEGAL APPROVAL?)";
    case 80:
        return "@ 4.0 Discrete";
    case 96:
        return "@ 5.1 Discrete";
    case 112:
        return "@ 6.1 Discrete";
    case 128:
        return "@ 7.1 Discrete";
    case 144:
        return "@ 8.1 Discrete";
    case 160:
        return "@ DirectSound 3D Hardware";
    case 192:
        return "@ Creative Labs EAX 2 [TM]";
    case 208:
        return "@ Creative Labs EAX 3 [TM]";
    case 224:
        return "@ Creative Labs EAX 4 [TM]";
    default:
        return "ERROR";
    }
}
void Initialize_Driver_Volumes(void *owner, const float gains[4])
{
    auto *bytes = static_cast<std::uint8_t *>(owner);
    for (int i = 0; i < 4; ++i)
    {
        std::memcpy(bytes + 0xfa0 + i * 20, gains + i, 4);
        std::memcpy(bytes + 0xfa4 + i * 20, gains + i, 4);
        std::memset(bytes + 0xfa8 + i * 20, 0, 4);
    }
}
void Initialize_Driver_Fields(void *owner)
{
    auto *bytes = static_cast<std::uint8_t *>(owner);
    bytes[0] = 1;
    std::memset(bytes + 4, 0, 4);
    bytes[8] = 1;
    auto elapsed = engine::timing::Clock_Elapsed();
    std::memcpy(bytes + 12, &elapsed, 4);
    std::memset(bytes + 0x1000, 0, 0x24);
    const float one = 1;
    std::memcpy(bytes + 0x1024, &one, 4);
    std::memcpy(bytes + 0x1028, &one, 4);
}
} // namespace audio
REIMPL_REPLACE(0x14021c130, audio::Request_Provider_Reset);
