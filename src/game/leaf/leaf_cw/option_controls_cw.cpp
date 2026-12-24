#include "game/ui/gameplay_options.hpp"
#include "game/ui/story_summary.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/ui/video_options.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/custom_image.hpp"
#include "game/profile/player_profile.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include <bit>
#include <cstdint>
#include <string>
#include <xmmintrin.h>
namespace {
__declspec(noinline) float SubOptionCW(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float DivOptionCW(float a,float b) {return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float MinOptionCW(float a,float b) {return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float ClampOptionCW(float value) {return 0.0f>value?0.0f:MinOptionCW(1.0f,value);}
void ApplyAdvancedVideoButtonCW(std::uint8_t state) {
    const std::string name="IDC_APPLY";
    const auto id=engine::ui::Advanced_Video_Options().Id;
    engine::ui::Advanced_Video_Options().Dirty=state;
    if(state)leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),id,&name);
    else leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),id,&name);
}
void ApplyVideoButtonCW(std::uint8_t state) {
    const std::string name="IDC_APPLY";
    const auto id=engine::ui::Video_Options().Id;
    engine::ui::Video_Options().Apply_Dirty=state;
    if(state)leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),id,&name);
    else leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),id,&name);
}
void SetSpeedSliderCW(std::int32_t requested,const std::int32_t* active,std::uint32_t PlayerProfileClass::*saved,const char* name) {
    auto value=*active;
    if(!*engine::modes::Manager_Field<void*,0x38>() || *engine::modes::Manager_Field<std::uint8_t,0x1e4>())value=std::bit_cast<std::int32_t>(player_profile::Global().*saved);
    if(requested!=-1)value=requested;
    const auto normalized=ClampOptionCW(DivOptionCW(SubOptionCW(float(value),0.0f),SubOptionCW(4.0f,0.0f))); // 4 @8007e0
    const std::string key=name;
    leaf::Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Gameplay_Options().Id,&key,normalized);
}
}
namespace leaf {
// Original names unknown. Dialog IDs and dirty flags are native writable state.
void Set_Video_Options_Dirty_CW(std::uint8_t state) {ApplyAdvancedVideoButtonCW(state);}
REIMPL_REPLACE(0x140081520,Set_Video_Options_Dirty_CW);
void Set_Advanced_Options_Dirty_CW(std::uint8_t state) {ApplyVideoButtonCW(state);}
REIMPL_REPLACE(0x140127d10,Set_Advanced_Options_Dirty_CW);
void Refresh_Image_Control_CW() {
    {const std::string key="IDC_IMAGE";engine::ui::Custom_Image_Action<engine::ui::Clear_Custom_Image_Tint>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),engine::ui::Story_Summary().Dialog,&key);}
    {const std::string key="IDC_IMAGE";engine::ui::Custom_Image_Action<engine::ui::Hide_Custom_Image_Background>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),engine::ui::Story_Summary().Dialog,&key);}
}
REIMPL_REPLACE(0x140109bf0,Refresh_Image_Control_CW);
void Set_Tactical_Speed_Slider_CW(std::int32_t value) {SetSpeedSliderCW(value,engine::simulation::Synchronizer_Field<std::int32_t,0xb094>(),&PlayerProfileClass::TacticalGameSpeed,"IDC_GAME_SPEED_SLIDER");}
REIMPL_REPLACE(0x1400a2050,Set_Tactical_Speed_Slider_CW);
void Set_Strategic_Speed_Slider_CW(std::int32_t value) {SetSpeedSliderCW(value,engine::simulation::Synchronizer_Field<std::int32_t,0xb098>(),&PlayerProfileClass::StrategicGameSpeed,"IDC_STRATEGIC_GAME_SPEED_SLIDER");}
REIMPL_REPLACE(0x1400a2170,Set_Strategic_Speed_Slider_CW);
void Set_Scroll_Speed_Slider_CW(float requested) {
    auto value=*player_profile::Field<float>(&PlayerProfileClass::ScrollSpeed);
    if(requested!=std::bit_cast<float>(std::uint32_t{0x5d5e0b6b}))value=requested; // sentinel @800804
    const auto normalized=ClampOptionCW(DivOptionCW(SubOptionCW(value,0.0f),SubOptionCW(3.0f,0.0f))); // 3 @8007d8
    const std::string key="IDC_SCROLL_SPEED_SLIDER";
    Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Gameplay_Options().Id,&key,normalized);
}
REIMPL_REPLACE(0x1400a22a0,Set_Scroll_Speed_Slider_CW);
}
