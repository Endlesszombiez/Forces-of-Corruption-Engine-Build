#include "game/application/development_session.hpp"
#include "graphics_startup.hpp"
#include "vulkan_display.hpp"
#include "game/profile/player_profile.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
namespace engine::graphics {
Graphics_Startup_State& Graphics_Startup() noexcept {static Graphics_Startup_State state;return state;}
void Set_Forced_Graphics_Fallback(std::uint8_t value) noexcept {Graphics_Startup().Forced_Fallback=value;}
float Graphics_Aspect() noexcept {return Graphics_Startup().Aspect;}
void Set_Graphics_Aspect(float value) noexcept {Graphics_Startup().Aspect=value;}
bool Needs_Graphics_Benchmarks(const PlayerProfileClass& p,std::uint32_t device_id) noexcept {
    return p.DeviceBenchmarkTimestamp!=6 || p.LastDeviceID!=device_id;
}
void Publish_Cached_Fill_Rate(const PlayerProfileClass& p) noexcept {
    Graphics_Startup().Measured_Fill_Rate=std::bit_cast<float>(p.MeasuredFillRate);
}
void Store_Primitive_Fill_Rate(PlayerProfileClass& p,double rate) noexcept {
    const float rounded=static_cast<float>(rate);
    Graphics_Startup().Measured_Fill_Rate=rounded;p.MeasuredFillRate=std::bit_cast<std::uint32_t>(rounded);
}
void Store_Graphics_Benchmarks(PlayerProfileClass& p,std::uint32_t device_id,
    const double (&fill)[4],const double (&effects)[2]) {
    p.LastDeviceID=device_id;p.DeviceBenchmarkTimestamp=6;
    p.MeasuredFillRate0=std::bit_cast<std::uint32_t>(static_cast<float>(fill[0]));
    p.MeasuredFillRate1=std::bit_cast<std::uint32_t>(static_cast<float>(fill[1]));
    p.MeasuredFillRate2=std::bit_cast<std::uint32_t>(static_cast<float>(fill[2]));
    p.MeasuredFillRate3=std::bit_cast<std::uint32_t>(static_cast<float>(fill[3]));
    p.MeasuredVertexRate0=std::bit_cast<std::uint32_t>(static_cast<float>(effects[0]));
    p.MeasuredVertexRate1=std::bit_cast<std::uint32_t>(static_cast<float>(effects[1]));
    p.PlayerProfileClass::Save();
}
Startup_Display_Mode Apply_Startup_Display_Profile(PlayerProfileClass& p,Startup_Display_Mode mode,bool preserve_requested_mode) {
    const auto requested_mode=mode.Fullscreen;
    if(p.LastDeviceID==0) {
        mode={0,1024,768};p.Windowed=false;p.ScreenWidth=mode.Width;p.ScreenHeight=mode.Height;
        p.PlayerProfileClass::Save();
    }
    if(Graphics_Startup().Forced_Fallback) {
        mode={1,800,600};p.Windowed=true;p.ScreenWidth=mode.Width;p.ScreenHeight=mode.Height;
        p.PlayerProfileClass::Save();
    }
    // Command-line/default independent-entry mode wins over cold-profile defaults.
    if(preserve_requested_mode)mode.Fullscreen=requested_mode;
    // Development background sessions retain real rendering in a hidden window.
    if(engine::development::Background()){mode.Fullscreen=1;p.Windowed=true;}
    if (Native_4K_Active() && !Graphics_Startup().Forced_Fallback) {
        mode.Width = UHD_Width;
        mode.Height = UHD_Height;
    }
    return mode;
}
Graphics_Detail Apply_Startup_Detail_Profile(PlayerProfileClass& p,const Graphics_Detail& current) {
    if(!Graphics_Startup().Forced_Fallback)return current;
    const auto detail=Fallback_Graphics_Detail(0);
    p.Reset_Graphics_Overrides();p.ScreenWidth=detail.Screen_Width;p.GraphicsDetail=0;
    p.ScreenAA=0;p.ScreenHeight=detail.Screen_Height;p.PlayerProfileClass::Save();
    return detail;
}
void Apply_Startup_Aspect(PlayerProfileClass& p) {
    const auto stored=std::bit_cast<float>(p.WidescreenAspectRatio);
    float scale=p.WidescreenMonitor ? 1.7777777910232544f : 1.3333333730697632f;
    if(stored!=0.0f && !std::isnan(stored))scale=stored;
    if(p.WidescreenMonitor && stored!=0.0f && !std::isnan(stored) && scale>1.399999976158142f)
        p.WidescreenAspectRatio=std::bit_cast<std::uint32_t>(scale);
    Set_Graphics_Aspect(scale);p.PlayerProfileClass::Save();
}
}
namespace leaf {
void Set_Global_Scale_RZ(float scale) {engine::graphics::Set_Graphics_Aspect(scale);}
}
REIMPL_REPLACE(0x14014ee20,leaf::Set_Global_Scale_RZ);
REIMPL_REPLACE(0x14014ee30,engine::graphics::Graphics_Aspect);
REIMPL_REPLACE(0x14025fcf0,engine::graphics::Set_Forced_Graphics_Fallback);
