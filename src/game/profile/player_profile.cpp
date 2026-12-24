#include "game/application/development_session.hpp"
#include "game/profile/player_profile.hpp"

#include <string>

#include "core/hook.hpp"
#include "game/foundation/utf8.hpp"
#include <cstdlib>
#include <new>
#include <optional>
#include "game/render/graphics_detail.hpp"
#include "game/render/hardware_capture.hpp"
#include <bit>

using profile_registry::Close_Key;
using profile_registry::Open_Key;
using profile_registry::Read_Bool;
using profile_registry::Read_Dword;
using profile_registry::Read_Narrow_String;
using profile_registry::Read_Wide_String;
using profile_registry::Write_Bool;
using profile_registry::Write_Dword;
using profile_registry::Write_Narrow_String;
using profile_registry::Write_Wide_String;

namespace {

std::string& Player_Section() { static std::string text="Player"; return text; }
std::wstring& Fallback_Name() { static std::wstring text=L"Player"; return text; }
std::wstring& Empty_Password() { static std::wstring text; return text; }
void Release_Player_Section() { std::string().swap(Player_Section()); }
void Release_Fallback_Name() { std::wstring().swap(Fallback_Name()); }
void Release_Empty_Password() { std::wstring().swap(Empty_Password()); }
int Initialize_Player_Section() { Player_Section()="Player"; return std::atexit(Release_Player_Section); }
int Initialize_Fallback_Name() { Fallback_Name()=L"Player"; return std::atexit(Release_Fallback_Name); }
int Initialize_Empty_Password() { Empty_Password().clear(); return std::atexit(Release_Empty_Password); }
struct Key_Scope {
    void** Key;
    ~Key_Scope() { profile_registry::Close_Key(Key); }
};

// Registers a profile in the global list. The original wrapper passes the
// object pointer twice; its own name is unknown.
void Register_Player_Profile(PlayerProfileClass* profile) {
    profile_registry::Register_Profile(profile, profile);
}

}  // namespace

REIMPL_REPLACE(0x140014a60, Initialize_Player_Section);
REIMPL_REPLACE(0x1407ed080, Release_Player_Section);
REIMPL_REPLACE(0x140014ac0, Initialize_Fallback_Name);
REIMPL_REPLACE(0x1407ed160, Release_Fallback_Name);
REIMPL_REPLACE(0x140014a90, Initialize_Empty_Password);
REIMPL_REPLACE(0x1407ed0f0, Release_Empty_Password);

std::wstring player_profile::Name_From_UTF8(const char* username) {
    return username ? foundation::UTF8_To_Wide(username) : Fallback_Name();
}
PlayerProfileClass::PlayerProfileClass() {
    char username[512]; DWORD length=511;
    Name=player_profile::Name_From_UTF8(GetUserNameA(username,&length) ? username : nullptr);
    Password=Empty_Password();
    profile_keys::Copy_Assign(KeySettingsCopy.Storage(),KeySettings.Storage());
}
PlayerProfileClass::~PlayerProfileClass() = default;
std::wstring& PlayerProfileClass::Set_Name(std::wstring_view name) {
    return Name.assign(name);
}
std::wstring* player_profile::Assign_Name(PlayerProfileClass* profile, const game_stl::WString* source) {
    if (static_cast<const void*>(&profile->Name)==source) return &profile->Name;
    return &profile->Set_Name(std::wstring_view(source->c_str(),source->Size));
}
REIMPL_REPLACE(0x140203b70,player_profile::Assign_Name);
namespace leaf {
void* Construct_Player_Profile_TW(void* self) { return ::new(self) PlayerProfileClass(); }
void Destroy_Key_Settings_KW(void* self) { static_cast<PlayerProfileClass*>(self)->~PlayerProfileClass(); }
}
REIMPL_REPLACE(0x140202510,leaf::Construct_Player_Profile_TW);
REIMPL_REPLACE(0x1402040b0,leaf::Destroy_Key_Settings_KW);

std::string& PlayerProfileClass::Get_Section_Name() { return Player_Section(); }
REIMPL_METHOD(0x140204030, PlayerProfileClass, Get_Section_Name);

// Reads every field in the original order. Floats are read as DWORDs.
// Key-binding defaults, persistence and copy use the same owned native service.
void PlayerProfileClass::Load() {
    std::string key;
    Get_Section_Key(key);
    void* h = nullptr;
    Key_Scope key_scope{&h};
    Open_Key(&h, key.c_str(), 1, 1, 0);

    Read_Wide_String(&h, "Name", Name, nullptr);
    Read_Wide_String(&h, "Password", Password, nullptr);
    Read_Wide_String(&h, "Email", Email, nullptr);
    Color = Read_Dword(&h, "Color", Color);
    Faction = Read_Dword(&h, "Faction", Faction);
    Team = Read_Dword(&h, "Team", Team);
    ScreenWidth = Read_Dword(&h, "ScreenWidth", ScreenWidth);
    ScreenHeight = Read_Dword(&h, "ScreenHeight", ScreenHeight);
    ScreenRefresh = Read_Dword(&h, "ScreenRefresh", ScreenRefresh);
    WindowWidth = Read_Dword(&h, "WindowWidth", WindowWidth);
    WindowHeight = Read_Dword(&h, "WindowHeight", WindowHeight);
    Maximized = Read_Bool(&h, "Maximized", Maximized);
    ScreenAA = Read_Dword(&h, "ScreenAA", ScreenAA);
    ShaderReloadingEnabled = Read_Bool(&h, "ShaderReloadingEnabled", ShaderReloadingEnabled);
    AutoScrollEnabled = Read_Bool(&h, "AutoScrollEnabled", AutoScrollEnabled);
    TextureReloadingEnabled = Read_Bool(&h, "TextureReloadingEnabled", TextureReloadingEnabled);
    GraphicsDetail = Read_Dword(&h, "GraphicsDetail", GraphicsDetail);
    LastInternetGameType = Read_Dword(&h, "LastInternetGameType", LastInternetGameType);
    Read_Wide_String(&h, "LastInternetGameName", LastInternetGameName, nullptr);
    RememberInternetPassword = Read_Bool(&h, "RememberInternetPassword", RememberInternetPassword);
    AbsoluteScroll = Read_Bool(&h, "AbsoluteScroll", AbsoluteScroll);
    ScrollSpeed = Read_Dword(&h, "ScrollSpeed", ScrollSpeed);
    TooltipDelayed = Read_Bool(&h, "TooltipDelayed", TooltipDelayed);
    RMBScroll = Read_Bool(&h, "RMBScroll", RMBScroll);
    BothButtonsRotate = Read_Bool(&h, "BothButtonsRotate", BothButtonsRotate);
    RedGreenFactionColors = Read_Bool(&h, "RedGreenFactionColors", RedGreenFactionColors);
    AbilitiesDefaultToAutofire =
        Read_Bool(&h, "AbilitiesDefaultToAutofire", AbilitiesDefaultToAutofire);
    VolumeMaster = Read_Dword(&h, "VolumeMaster", VolumeMaster);
    VolumeMusic = Read_Dword(&h, "VolumeMusic", VolumeMusic);
    VolumeSpeech = Read_Dword(&h, "VolumeSpeech", VolumeSpeech);
    VolumeSFX = Read_Dword(&h, "VolumeSFX", VolumeSFX);
    if(engine::development::Current().Enabled&&engine::development::Current().Background)VolumeMaster=VolumeMusic=VolumeSpeech=VolumeSFX=0;
    Read_Narrow_String(&h, "MSS3DProviderName", MSS3DProviderName, nullptr);
    ShaderDetail = Read_Dword(&h, "ShaderDetail", ShaderDetail);
    WaterDetail = Read_Dword(&h, "WaterDetail", WaterDetail);
    TextureMipLevel = Read_Dword(&h, "TextureMipLevel", TextureMipLevel);
    ShadowVolumes = Read_Dword(&h, "ShadowVolumes", ShadowVolumes);
    SoftShadows = Read_Dword(&h, "SoftShadows", SoftShadows);
    HeatDistortion = Read_Dword(&h, "HeatDistortion", HeatDistortion);
    Bloom = Read_Dword(&h, "Bloom", Bloom);
    ParticleDetail = Read_Dword(&h, "ParticleDetail", ParticleDetail);
    MeshDetail = Read_Dword(&h, "MeshDetail", MeshDetail);
    ShadowDetail = Read_Dword(&h, "ShadowDetail", ShadowDetail);
    EnvironmentDetail = Read_Dword(&h, "EnvironmentDetail", EnvironmentDetail);
    HardwareCursor = Read_Bool(&h, "HardwareCursor", HardwareCursor);
    Windowed = Read_Bool(&h, "Windowed", Windowed);
    DebugWindowEnabled = Read_Bool(&h, "DebugWindowEnabled", DebugWindowEnabled);
    Read_Narrow_String(&h, "LastScenarioMap", LastScenarioMap, nullptr);
    Read_Narrow_String(&h, "LastInternetMapCampaign", LastInternetMapCampaign, nullptr);
    Read_Narrow_String(&h, "LastInternetMapLand", LastInternetMapLand, nullptr);
    Read_Narrow_String(&h, "LastInternetMapSpace", LastInternetMapSpace, nullptr);
    // Quirk kept: the original reads LastInternetMapSpace twice.
    Read_Narrow_String(&h, "LastInternetMapSpace", LastInternetMapSpace, nullptr);
    Subtitles = Read_Bool(&h, "Subtitles", Subtitles);
    LastInternetCredits = Read_Dword(&h, "LastInternetCredits", LastInternetCredits);
    LastInternetGameTimer = Read_Dword(&h, "LastInternetGameTimer", LastInternetGameTimer);
    CinematicPreviewDisabled = Read_Bool(&h, "CinematicPreviewDisabled", CinematicPreviewDisabled);
    VsyncEnabled = Read_Bool(&h, "VsyncEnabled", VsyncEnabled);
    LastDeviceID = Read_Dword(&h, "LastDeviceID", LastDeviceID);
    MeasuredFillRate = Read_Dword(&h, "MeasuredFillRate", MeasuredFillRate);
    MeasuredFillRate0 = Read_Dword(&h, "MeasuredFillRate0", MeasuredFillRate0);
    MeasuredFillRate1 = Read_Dword(&h, "MeasuredFillRate1", MeasuredFillRate1);
    MeasuredFillRate2 = Read_Dword(&h, "MeasuredFillRate2", MeasuredFillRate2);
    MeasuredFillRate3 = Read_Dword(&h, "MeasuredFillRate3", MeasuredFillRate3);
    MeasuredVertexRate0 = Read_Dword(&h, "MeasuredVertexRate0", MeasuredVertexRate0);
    MeasuredVertexRate1 = Read_Dword(&h, "MeasuredVertexRate1", MeasuredVertexRate1);
    DeviceBenchmarkTimestamp = Read_Dword(&h, "DeviceBenchmarkTimestamp", DeviceBenchmarkTimestamp);
    TacticalGameSpeed = Read_Dword(&h, "TacticalGameSpeed", TacticalGameSpeed);
    StrategicGameSpeed = Read_Dword(&h, "StrategicGameSpeed", StrategicGameSpeed);
    ScrollSpeedModifier = Read_Dword(&h, "ScrollSpeedModifier", ScrollSpeedModifier);
    ScrollAbsolute = Read_Bool(&h, "ScrollAbsolute", ScrollAbsolute);
    AlternateMouseControl = Read_Bool(&h, "AlternateMouseControl", AlternateMouseControl);
    Gamma = Read_Dword(&h, "Gamma", Gamma);
    WidescreenMonitor = Read_Bool(&h, "WidescreenMonitor", WidescreenMonitor);
    WidescreenAspectRatio = Read_Dword(&h, "WidescreenAspectRatio", WidescreenAspectRatio);
    AutoResolve = Read_Bool(&h, "AutoResolve", AutoResolve);
    Read_Narrow_String(&h, "TutorialsPlayed", TutorialsPlayed, nullptr);
    profile_keys::Load(KeySettings.Storage(), &h);
    profile_keys::Copy_Assign(KeySettingsCopy.Storage(), KeySettings.Storage());
    Close_Key(&h);
}
REIMPL_METHOD(0x1402029d0, PlayerProfileClass, Load);

// Writes every field in the original order.
void PlayerProfileClass::Save() {
    std::string key;
    Get_Section_Key(key);
    void* h = nullptr;
    Key_Scope key_scope{&h};
    Open_Key(&h, key.c_str(), 1, 1, 0);

    Write_Wide_String(&h, "Name", &Name);
    Write_Wide_String(&h, "Password", &Password);
    Write_Wide_String(&h, "Email", &Email);
    Write_Dword(&h, "Color", Color);
    Write_Dword(&h, "Faction", Faction);
    Write_Dword(&h, "Team", Team);
    Write_Dword(&h, "ScreenWidth", ScreenWidth);
    Write_Dword(&h, "ScreenHeight", ScreenHeight);
    Write_Dword(&h, "ScreenRefresh", ScreenRefresh);
    Write_Dword(&h, "WindowWidth", WindowWidth);
    Write_Dword(&h, "WindowHeight", WindowHeight);
    Write_Bool(&h, "Maximized", Maximized);
    Write_Dword(&h, "VolumeMaster", VolumeMaster);
    Write_Dword(&h, "VolumeMusic", VolumeMusic);
    Write_Dword(&h, "VolumeSpeech", VolumeSpeech);
    Write_Dword(&h, "VolumeSFX", VolumeSFX);
    Write_Narrow_String(&h, "MSS3DProviderName", MSS3DProviderName);
    Write_Dword(&h, "ScreenAA", ScreenAA);
    Write_Bool(&h, "ShaderReloadingEnabled", ShaderReloadingEnabled);
    Write_Bool(&h, "AutoScrollEnabled", AutoScrollEnabled);
    Write_Bool(&h, "TextureReloadingEnabled", TextureReloadingEnabled);
    Write_Dword(&h, "GraphicsDetail", GraphicsDetail);
    Write_Dword(&h, "LastInternetGameType", LastInternetGameType);
    Write_Wide_String(&h, "LastInternetGameName", &LastInternetGameName);
    Write_Bool(&h, "RememberInternetPassword", RememberInternetPassword);
    Write_Bool(&h, "AbsoluteScroll", AbsoluteScroll);
    Write_Dword(&h, "ScrollSpeed", ScrollSpeed);
    Write_Bool(&h, "TooltipDelayed", TooltipDelayed);
    Write_Bool(&h, "RMBScroll", RMBScroll);
    Write_Bool(&h, "BothButtonsRotate", BothButtonsRotate);
    Write_Bool(&h, "RedGreenFactionColors", RedGreenFactionColors);
    Write_Bool(&h, "AbilitiesDefaultToAutofire", AbilitiesDefaultToAutofire);
    Write_Dword(&h, "ShaderDetail", ShaderDetail);
    Write_Dword(&h, "WaterDetail", WaterDetail);
    Write_Dword(&h, "TextureMipLevel", TextureMipLevel);
    Write_Dword(&h, "ShadowVolumes", ShadowVolumes);
    Write_Dword(&h, "SoftShadows", SoftShadows);
    Write_Dword(&h, "HeatDistortion", HeatDistortion);
    Write_Dword(&h, "Bloom", Bloom);
    Write_Dword(&h, "ParticleDetail", ParticleDetail);
    Write_Dword(&h, "MeshDetail", MeshDetail);
    Write_Dword(&h, "ShadowDetail", ShadowDetail);
    Write_Dword(&h, "EnvironmentDetail", EnvironmentDetail);
    Write_Bool(&h, "HardwareCursor", HardwareCursor);
    Write_Bool(&h, "Windowed", Windowed);
    Write_Bool(&h, "DebugWindowEnabled", DebugWindowEnabled);
    Write_Narrow_String(&h, "LastScenarioMap", LastScenarioMap);
    Write_Narrow_String(&h, "LastInternetMapCampaign", LastInternetMapCampaign);
    Write_Narrow_String(&h, "LastInternetMapLand", LastInternetMapLand);
    Write_Narrow_String(&h, "LastInternetMapSpace", LastInternetMapSpace);
    Write_Bool(&h, "Subtitles", Subtitles);
    Write_Dword(&h, "LastInternetCredits", LastInternetCredits);
    Write_Dword(&h, "LastInternetGameTimer", LastInternetGameTimer);
    Write_Bool(&h, "CinematicPreviewDisabled", CinematicPreviewDisabled);
    Write_Bool(&h, "VsyncEnabled", VsyncEnabled);
    Write_Dword(&h, "LastDeviceID", LastDeviceID);
    Write_Dword(&h, "MeasuredFillRate", MeasuredFillRate);
    Write_Dword(&h, "MeasuredFillRate0", MeasuredFillRate0);
    Write_Dword(&h, "MeasuredFillRate1", MeasuredFillRate1);
    Write_Dword(&h, "MeasuredFillRate2", MeasuredFillRate2);
    Write_Dword(&h, "MeasuredFillRate3", MeasuredFillRate3);
    Write_Dword(&h, "MeasuredVertexRate0", MeasuredVertexRate0);
    Write_Dword(&h, "MeasuredVertexRate1", MeasuredVertexRate1);
    Write_Dword(&h, "DeviceBenchmarkTimestamp", DeviceBenchmarkTimestamp);
    Write_Dword(&h, "TacticalGameSpeed", TacticalGameSpeed);
    Write_Dword(&h, "StrategicGameSpeed", StrategicGameSpeed);
    Write_Dword(&h, "ScrollSpeedModifier", ScrollSpeedModifier);
    Write_Bool(&h, "ScrollAbsolute", ScrollAbsolute);
    Write_Bool(&h, "AlternateMouseControl", AlternateMouseControl);
    Write_Dword(&h, "Gamma", Gamma);
    Write_Bool(&h, "WidescreenMonitor", WidescreenMonitor);
    Write_Dword(&h, "WidescreenAspectRatio", WidescreenAspectRatio);
    Write_Bool(&h, "AutoResolve", AutoResolve);
    Write_Narrow_String(&h, "TutorialsPlayed", TutorialsPlayed);
    profile_keys::Save(KeySettings.Storage(), &h);
    Close_Key(&h);
}
REIMPL_METHOD(0x140203330, PlayerProfileClass, Save);

REIMPL_REPLACE(0x1402029c0, Register_Player_Profile);

namespace {
std::optional<PlayerProfileClass>& Shared_Player() {
    static std::optional<PlayerProfileClass> profile;
    return profile;
}
}
namespace player_profile {
PlayerProfileClass& Global() {
    auto& profile=Shared_Player();
    if (!profile) profile.emplace();
    return *profile;
}
int Initialize_Global() {
    (void)Global();
    return std::atexit(Release_Global);
}
void Release_Global() { Shared_Player().reset(); }
float Gamma() { return std::bit_cast<float>(Global().Gamma); }
float Aspect_Ratio() { return std::bit_cast<float>(Global().WidescreenAspectRatio); }
std::uint32_t Widescreen() { return Global().WidescreenMonitor ? 1u : 0u; }
engine::graphics::Graphics_Options Graphics_Options() {
    const auto& p=Global();
    auto value=[](std::uint32_t bits){return std::bit_cast<std::int32_t>(bits);};
    return {value(p.GraphicsDetail),{
        value(p.TextureMipLevel),value(p.ShaderDetail),value(p.WaterDetail),
        value(p.ShadowVolumes),value(p.SoftShadows),value(p.HeatDistortion),
        value(p.Bloom),value(p.ParticleDetail),value(p.MeshDetail),
        value(p.ShadowDetail),value(p.EnvironmentDetail)},
        value(p.ScreenWidth),value(p.ScreenHeight),value(p.ScreenAA)};
}
engine::graphics::Graphics_Benchmarks Graphics_Benchmarks() {
    const auto& p=Global();
    return {{{std::bit_cast<float>(p.MeasuredFillRate0),std::bit_cast<float>(p.MeasuredFillRate1),
              std::bit_cast<float>(p.MeasuredFillRate2),std::bit_cast<float>(p.MeasuredFillRate3)}},
              std::bit_cast<float>(p.MeasuredVertexRate1)};
}
}
REIMPL_REPLACE(0x140014af0,player_profile::Initialize_Global);
REIMPL_REPLACE(0x1407ed1d0,player_profile::Release_Global);
REIMPL_REPLACE(0x14025e730,player_profile::Gamma);
REIMPL_REPLACE(0x14025ea30,player_profile::Aspect_Ratio);
REIMPL_REPLACE(0x14025ec00,player_profile::Widescreen);

void PlayerProfileClass::Reset_Graphics_Overrides() noexcept {
    for(auto field : {&PlayerProfileClass::TextureMipLevel,&PlayerProfileClass::ShaderDetail,
        &PlayerProfileClass::WaterDetail,&PlayerProfileClass::ShadowVolumes,&PlayerProfileClass::SoftShadows,
        &PlayerProfileClass::HeatDistortion,&PlayerProfileClass::Bloom,&PlayerProfileClass::ParticleDetail,
        &PlayerProfileClass::MeshDetail,&PlayerProfileClass::ShadowDetail,&PlayerProfileClass::EnvironmentDetail})
        this->*field=0xffffffffu;
}
namespace leaf {
void Reset_Index_Block_1ac(void* self) {static_cast<PlayerProfileClass*>(self)->Reset_Graphics_Overrides();}
}
REIMPL_REPLACE(0x140203b20,leaf::Reset_Index_Block_1ac);
