#include "game/ui/video_options.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "leaf_api_cw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstdint>
#include <string>
#include <xmmintrin.h>
#include "game/statics/tiny_templates.hpp"
namespace {
__declspec(noinline) float SubGammaCW(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float MulGammaCW(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float AddGammaCW(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
// Original name unknown. The gamma action maps the slider to the native range.
void Apply_Gamma_Slider_CW() {
    float slider;
    {
        const std::string key="IDC_GAMMA_SLIDER";
        slider=Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,&key);
    }
    const auto minimum=(0.25f);
    const auto range=SubGammaCW(0x1.cp+0f,minimum);
    const auto gamma=AddGammaCW(MulGammaCW(range,slider),0x1p-2f);
    if(gamma!=static_cast<float>(player_profile::Gamma()))Set_Gamma_And_Save_Profile(gamma);
}
REIMPL_REPLACE(0x14012ac10,Apply_Gamma_Slider_CW);
}
