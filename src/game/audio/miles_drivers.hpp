#pragma once
#include <cstdint>
#include <string>
namespace audio
{
// Each marker begins a step. Flush before entering the driver so a hang leaves evidence.
void Trace_Audio_Startup(const char *step) noexcept;
struct MilesDriverAPI
{
    using OpenFile = std::uint32_t (*)(const char *, void **);
    using CloseFile = void (*)(void *);
    using SeekFile = std::int32_t (*)(void *, std::int32_t, std::uint32_t);
    using ReadFile = std::uint32_t (*)(void *, void *, std::uint32_t);
    void (*ListenerPosition)(void*,float,float,float);
    void (*ListenerOrientation)(void*,float,float,float,float,float,float);
    void (*Serve)();
    const char *(*SetRedist)(const char *);
    std::int32_t (*Startup)();
    void (*Shutdown)();
    void (*SetFiles)(OpenFile, CloseFile, SeekFile, ReadFile);
    void *(*Open)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void (*Close)(void *);
    void (*Configuration)(void *, std::int32_t *, std::int32_t *, char *);
    void (*Speakers)(void *, void *, void *, void *, std::int32_t *);
    std::int32_t (*GetPreference)(std::uint32_t);
    std::int32_t (*SetPreference)(std::uint32_t, std::int32_t);
    std::int32_t (*PlatformProperty)(void *, std::uint32_t, void *, void *, void *);
};
const MilesDriverAPI &Miles_Drivers();
void *Miles_Module();
struct AudioDriverSettings
{
    std::uint8_t Disabled = 0, ResetProvider = 0;
    std::string RedistDirectory = ".\\MSS64";
};
AudioDriverSettings &Driver_Settings();
void Request_Provider_Reset(std::uint8_t value);
struct DigitalConfiguration
{
    std::int32_t Rate = 0, Format = 0;
    char Name[256]{};
};
struct DigitalDrivers
{
    void *TwoD = nullptr, *ThreeD = nullptr;
    bool Started = false, Multichannel = false;
    DigitalConfiguration Config2D, Config3D;
    std::int32_t Speaker[3] = {0xffff, 0, 0}, DefaultChannels = 0;
    void *DirectSound = nullptr;
    char Version[256]{};
    DigitalDrivers() = default;
    DigitalDrivers(const DigitalDrivers &) = delete;
    DigitalDrivers &operator=(const DigitalDrivers &) = delete;
    DigitalDrivers(DigitalDrivers &&) noexcept;
    ~DigitalDrivers();
    explicit operator bool() const noexcept
    {
        return TwoD && ThreeD;
    }
    void Close();
    void Release() noexcept;
};
// Owns startup and both drivers until released to the actual sound manager.
DigitalDrivers Open_Digital_Drivers(const char *redist_directory);
const char *Digital_Format(std::int32_t format) noexcept;
const char *Speaker_Name(std::int32_t specification) noexcept;
void Initialize_Driver_Volumes(void *owner, const float gains[4]);
void Initialize_Driver_Fields(void *owner);
} // namespace audio
