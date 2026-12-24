#include "window_state.hpp"
#include "graphics_startup.hpp"
#include "game/profile/player_profile.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "display_enumeration.hpp"
namespace leaf {
std::uint32_t Benchmark_And_Apply_Graphics_AAY() {
 const auto reinitialized=static_cast<std::uint8_t>(Reinitialize_Render_Resources_AAE());
 auto* caps=engine::graphics::Device_Info_Field<D3DADAPTER_IDENTIFIER9,0x130>();
 engine::graphics::Publish_Cached_Fill_Rate(player_profile::Global());
 bool changed=false;
 auto* profile=(&player_profile::Global());
 if(engine::graphics::Needs_Graphics_Benchmarks(*profile,caps->DeviceId)) {
  engine::graphics::Store_Primitive_Fill_Rate(*profile,Benchmark_Fill_Rate_Forward_AAU());
  double rates[4]{};double effects[2]{};
  Measure_Fill_Rates_Forward_AAZ(rates);Benchmark_Render_Effects_Forward_ABB(effects);
  engine::graphics::Store_Graphics_Benchmarks(*profile,caps->DeviceId,rates,effects);changed=true;
 }
 if(!engine::graphics::Graphics_Startup().Forced_Fallback && changed){
  // Windowed clients already have a matching backbuffer, including when their
  // dimensions came from the profile. Only fullscreen needs a display change.
  Select_Automatic_Graphics_Detail_ZY(*engine::graphics::Windowed_Field()?0:1);
 }
 Apply_Graphics_Detail_WB();engine::graphics::Graphics_Startup().Forced_Fallback=0;
 if(reinitialized)Preload_Shader_Patterns_Forward_WJ();
 const float gamma=*player_profile::Field<float>(&PlayerProfileClass::Gamma);Set_Primary_Device_Gamma_SF(gamma);
 *player_profile::Field<float>(&PlayerProfileClass::Gamma)=gamma;profile->PlayerProfileClass::Save();
 engine::graphics::Apply_Startup_Aspect(*profile);return reinitialized;
}
REIMPL_REPLACE(0x14025de70,leaf::Benchmark_And_Apply_Graphics_AAY);
}
