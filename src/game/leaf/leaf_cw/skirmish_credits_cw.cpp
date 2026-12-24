#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "leaf_api_cw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
namespace {
struct SkirmishCreditRangeCW { std::uint8_t Unknown00[0x234];std::uint32_t Minimum;std::uint32_t Maximum; };
static_assert(offsetof(SkirmishCreditRangeCW,Minimum)==0x234);
static_assert(offsetof(SkirmishCreditRangeCW,Maximum)==0x238);
__declspec(noinline) float MultiplyCreditsCW(float first,float second) {
    return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(first),_mm_set_ss(second)));
}
__declspec(noinline) float AddCreditsCW(float first,float second) {
    return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(first),_mm_set_ss(second)));
}
__declspec(noinline) float DivideCreditsCW(float first,float second) {
    return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(first),_mm_set_ss(second)));
}
__declspec(noinline) float MinimumCreditsCW(float first,float second) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(first),_mm_set_ss(second)));
}
}
namespace leaf {
// Original name unknown. Round up to thousands after native float truncation;
// all integer additions/subtractions retain the original 32-bit wrapping.
std::int32_t Get_Skirmish_Credits_Slider_CW() {
    float value;
    {
        const std::string key="IDC_SKIRMISH_CREDITS_SLIDER";
        value=Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),&key);
    }
    std::uint32_t minimum,maximum;
    if(const auto* range=*reimpl::at<SkirmishCreditRangeCW*>(0x140a621e0)) {
        minimum=range->Minimum;maximum=range->Maximum;
    } else {
        minimum=*engine::config::Game_Constants_Field<std::uint32_t,0x1172c>();
        maximum=*engine::config::Game_Constants_Field<std::uint32_t,0x11730>();
    }
    const auto difference=std::bit_cast<std::int32_t>(maximum-minimum);
    const float interpolated=AddCreditsCW(MultiplyCreditsCW(float(difference),value),0.5f); // 0.5 @1408007c0
    const auto truncated=_mm_cvttss_si32(_mm_set_ss(interpolated));
    const auto biased=std::bit_cast<std::int32_t>(std::uint32_t(truncated)+999U);
    const auto rounded=(biased/1000)*1000;
    return std::bit_cast<std::int32_t>(std::uint32_t(rounded)+minimum);
}
REIMPL_REPLACE(0x1400ecaf0,Get_Skirmish_Credits_Slider_CW);
void Refresh_Skirmish_Credits_Value_CW() {
    auto value=Get_Skirmish_Credits_Slider_CW();
    if(!*reimpl::at<std::uint8_t>(0x140a621d1))value=*reimpl::at<std::int32_t>(0x140a621e8);
    wchar_t buffer[132];
    static_cast<std::int32_t>(leaf::Format_Wide_Counted_IY(buffer,std::size_t{128},L"%d",value));
    const std::wstring text(buffer);
    const std::string key="IDC_SKIRMISH_CREDITS_VALUE";
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),&key,const_cast<std::wstring*>(&text));
}
REIMPL_REPLACE(0x1400ecc20,Refresh_Skirmish_Credits_Value_CW);
void Set_Skirmish_Credits_Slider_CW() {
    std::uint32_t minimum,maximum;
    if(const auto* range=*reimpl::at<SkirmishCreditRangeCW*>(0x140a621e0)) {
        minimum=range->Minimum;maximum=range->Maximum;
    } else {
        minimum=*engine::config::Game_Constants_Field<std::uint32_t,0x1172c>();
        maximum=*engine::config::Game_Constants_Field<std::uint32_t,0x11730>();
    }
    const auto difference=std::bit_cast<std::int32_t>(maximum-minimum);
    const auto numerator=std::bit_cast<std::int32_t>((*reimpl::at<std::uint32_t>(0x140a621e8)-minimum)*100U);
    // Keep native signed IDIV, including its divide-by-zero/overflow faults.
    const auto quotient=numerator/difference;
    const float normalized=DivideCreditsCW(float(quotient),100.0f); //100 @1408007f0
    const float clamped=0.0f>normalized?0.0f:MinimumCreditsCW(1.0f,normalized);
    {
        const std::string key="IDC_SKIRMISH_CREDITS_SLIDER";
        Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),&key,clamped);
    }
    Refresh_Skirmish_Credits_Value_CW();
}
REIMPL_REPLACE(0x1400ec9d0,Set_Skirmish_Credits_Slider_CW);
}
