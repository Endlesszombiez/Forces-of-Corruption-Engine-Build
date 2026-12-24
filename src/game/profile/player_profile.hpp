#pragma once
// PlayerProfileClass: one player's name, faction and video/audio/game options,
// stored under the profile key's "Player" section. Vtable 0x140851608 (three
// slots inherited from RegistryProfileClass). Field offsets follow the Load and
// Save code and constructor. Native lifetime preserves the recovered0x248-byte
// layout. Floating-point settings are stored as raw DWORD bits.
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>

namespace engine::graphics { struct Graphics_Options; struct Graphics_Benchmarks; }
namespace game_stl { struct WString; }

#include "game/profile/key_bindings.hpp"
#include "game/profile/registry_profile.hpp"

namespace player_profile {
// nullptr selects the recovered fallback; otherwise decode explicit UTF-8 bytes.
std::wstring Name_From_UTF8(const char* username);
}

class PlayerProfileClass : public RegistryProfileClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140851608;

    PlayerProfileClass();
    ~PlayerProfileClass();

    std::wstring& Set_Name(std::wstring_view name);
    void Reset_Graphics_Overrides() noexcept;

    void Load() override;
    void Save() override;
    std::string& Get_Section_Name() override;

    std::wstring Name;                          // +0x08 "Name" (REG_BINARY wide)
    std::wstring Password;                      // +0x28 "Password"
    std::wstring Email;                         // +0x48 "Email"
    std::uint32_t Color = 0;                    // +0x68 "Color"
    std::uint32_t Faction = 0;                  // +0x6c "Faction"
    std::uint32_t Team = 0;                     // +0x70 "Team"
    std::string LastInternetMapCampaign;        // +0x78 "LastInternetMapCampaign"
    std::string LastInternetMapLand;            // +0x98 "LastInternetMapLand"
    std::string LastInternetMapSpace;           // +0xb8 "LastInternetMapSpace"
    std::string LastScenarioMap;                // +0xd8 "LastScenarioMap"
    std::uint32_t LastInternetGameType = 1;     // +0xf8 "LastInternetGameType"
    std::wstring LastInternetGameName;          // +0x100 "LastInternetGameName"
    std::uint32_t ScreenWidth = 800;            // +0x120 "ScreenWidth"
    std::uint32_t ScreenHeight = 600;           // +0x124 "ScreenHeight"
    std::uint32_t ScreenRefresh = 75;           // +0x128 "ScreenRefresh"
    std::uint32_t WindowWidth = 800;            // +0x12c "WindowWidth"
    std::uint32_t WindowHeight = 600;           // +0x130 "WindowHeight"
    std::uint32_t ScreenAA = 0;                 // +0x134 "ScreenAA"
    std::uint32_t VolumeMaster = 0x3f400000;    // +0x138 "VolumeMaster"
    std::uint32_t VolumeMusic = 0x3f400000;     // +0x13c "VolumeMusic"
    std::uint32_t VolumeSpeech = 0x3f400000;    // +0x140 "VolumeSpeech"
    std::uint32_t VolumeSFX = 0x3f400000;       // +0x144 "VolumeSFX"
    std::string MSS3DProviderName = "Miles Fast 2D Positional Audio";// +0x148 "MSS3DProviderName"
    std::uint32_t TacticalGameSpeed = 2;        // +0x168 "TacticalGameSpeed"
    std::uint32_t StrategicGameSpeed = 2;       // +0x16c "StrategicGameSpeed"
    std::uint32_t ScrollSpeedModifier = 0x3f800000;// +0x170 "ScrollSpeedModifier" (float bits)
    Key_Settings KeySettings;                   // +0x178 (loaded from "KeySettingsCount")
    Key_Settings KeySettingsCopy;               // +0x190 (copy of KeySettings on load)
    std::uint32_t GraphicsDetail = 2;           // +0x1a8 "GraphicsDetail"
    std::uint32_t TextureMipLevel = 0xffffffff; // +0x1ac "TextureMipLevel"
    std::uint32_t ShaderDetail = 0xffffffff;    // +0x1b0 "ShaderDetail"
    std::uint32_t WaterDetail = 0xffffffff;     // +0x1b4 "WaterDetail"
    std::uint32_t ShadowVolumes = 0xffffffff;   // +0x1b8 "ShadowVolumes"
    std::uint32_t SoftShadows = 0xffffffff;     // +0x1bc "SoftShadows"
    std::uint32_t HeatDistortion = 0xffffffff;  // +0x1c0 "HeatDistortion"
    std::uint32_t Bloom = 0xffffffff;           // +0x1c4 "Bloom"
    std::uint32_t ParticleDetail = 0xffffffff;  // +0x1c8 "ParticleDetail"
    std::uint32_t MeshDetail = 0xffffffff;      // +0x1cc "MeshDetail"
    std::uint32_t ShadowDetail = 0xffffffff;    // +0x1d0 "ShadowDetail"
    std::uint32_t EnvironmentDetail = 0xffffffff;// +0x1d4 "EnvironmentDetail"
    std::uint32_t LastInternetCredits = 0xffffffff;// +0x1d8 "LastInternetCredits"
    std::uint32_t LastInternetGameTimer = 0;    // +0x1dc "LastInternetGameTimer"
    std::uint32_t WidescreenAspectRatio = 0;    // +0x1e0 "WidescreenAspectRatio" (float bits)
    std::uint32_t Gamma = 0x3f800000;           // +0x1e4 "Gamma" (float bits)
    std::string TutorialsPlayed;                // +0x1e8 "TutorialsPlayed"
    std::uint32_t ScrollSpeed = 0x3f800000;     // +0x208 "ScrollSpeed" (float bits)
    bool Maximized = false;                     // +0x20c "Maximized"
    bool ShaderReloadingEnabled = false;        // +0x20d "ShaderReloadingEnabled"
    bool TextureReloadingEnabled = false;       // +0x20e "TextureReloadingEnabled"
    bool AutoScrollEnabled = true;              // +0x20f "AutoScrollEnabled"
    bool HardwareCursor = true;                 // +0x210 "HardwareCursor"
    bool Windowed = false;                      // +0x211 "Windowed"
    bool Subtitles = true;                      // +0x212 "Subtitles"
    bool DebugWindowEnabled = false;            // +0x213 "DebugWindowEnabled"
    bool CinematicPreviewDisabled = true;       // +0x214 "CinematicPreviewDisabled"
    bool VsyncEnabled = false;                  // +0x215 "VsyncEnabled"
    std::uint32_t LastDeviceID = 0;             // +0x218 "LastDeviceID"
    std::uint32_t MeasuredFillRate = 0;         // +0x21c "MeasuredFillRate" (float bits)
    std::uint32_t MeasuredFillRate0 = 0;        // +0x220 "MeasuredFillRate0" (float bits)
    std::uint32_t MeasuredFillRate1 = 0;        // +0x224 "MeasuredFillRate1" (float bits)
    std::uint32_t MeasuredFillRate2 = 0;        // +0x228 "MeasuredFillRate2" (float bits)
    std::uint32_t MeasuredFillRate3 = 0;        // +0x22c "MeasuredFillRate3" (float bits)
    std::uint32_t MeasuredVertexRate0 = 0;      // +0x230 "MeasuredVertexRate0" (float bits)
    std::uint32_t MeasuredVertexRate1 = 0;      // +0x234 "MeasuredVertexRate1" (float bits)
    std::uint32_t DeviceBenchmarkTimestamp = 0; // +0x238 "DeviceBenchmarkTimestamp"
    bool ScrollAbsolute = true;                 // +0x23c "ScrollAbsolute"
    bool AlternateMouseControl = false;         // +0x23d "AlternateMouseControl"
    bool WidescreenMonitor = false;             // +0x23e "WidescreenMonitor"
    bool AutoResolve = false;                   // +0x23f "AutoResolve"
    bool RememberInternetPassword = true;       // +0x240 "RememberInternetPassword"
    bool AbsoluteScroll = true;                 // +0x241 "AbsoluteScroll"
    bool TooltipDelayed = false;                // +0x242 "TooltipDelayed"
    bool RMBScroll = false;                     // +0x243 "RMBScroll"
    bool BothButtonsRotate = false;             // +0x244 "BothButtonsRotate"
    bool RedGreenFactionColors = false;         // +0x245 "RedGreenFactionColors"
    bool AbilitiesDefaultToAutofire = true;     // +0x246 "AbilitiesDefaultToAutofire"
};

static_assert(offsetof(PlayerProfileClass, Name) == 0x08);
static_assert(offsetof(PlayerProfileClass, Team) == 0x70);
static_assert(offsetof(PlayerProfileClass, LastInternetGameName) == 0x100);
static_assert(offsetof(PlayerProfileClass, KeySettings) == 0x178);
static_assert(offsetof(PlayerProfileClass, KeySettingsCopy) == 0x190);
static_assert(offsetof(PlayerProfileClass, GraphicsDetail) == 0x1a8);
static_assert(offsetof(PlayerProfileClass, TutorialsPlayed) == 0x1e8);
static_assert(offsetof(PlayerProfileClass, Maximized) == 0x20c);
static_assert(offsetof(PlayerProfileClass, AbilitiesDefaultToAutofire) == 0x246);

static_assert(sizeof(PlayerProfileClass) == 0x248);

namespace player_profile {
// One engine-owned object. First access initializes defaults; startup registers
// it with the profile manager separately, in the recovered order.
PlayerProfileClass& Global();
// Bridge for existing recovered string objects, including exact self-assignment.
std::wstring* Assign_Name(PlayerProfileClass* profile, const game_stl::WString* source);
int Initialize_Global();
// Shutdown entry. Registered profiles are non-owning: manager traversal must
// finish before cleanup, just as with other registered profile lifetimes.
void Release_Global();
float Gamma();
float Aspect_Ratio();
std::uint32_t Widescreen();
engine::graphics::Graphics_Options Graphics_Options();
engine::graphics::Graphics_Benchmarks Graphics_Benchmarks();

// Existing reconstructed consumers use recovered MSVC string/vector layouts
// and DWORD/float views. Select a named member instead of an image address.
template<class View,class Member> View* Field(Member PlayerProfileClass::* member) {
    if constexpr (!std::is_void_v<View>) {
        static_assert(sizeof(View)==sizeof(Member));
        static_assert(alignof(View)<=alignof(Member));
    }
    return reinterpret_cast<View*>(&(Global().*member));
}
}
