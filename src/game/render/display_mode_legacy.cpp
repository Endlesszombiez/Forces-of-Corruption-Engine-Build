#include "display_mode.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "core/hook.hpp"
namespace {
HRESULT Reset_Legacy_Display(){return static_cast<HRESULT>(leaf::Reset_D3D_Device_ZG());}
}
namespace leaf {
std::int32_t Set_Display_Mode_ZN(std::int32_t width,std::int32_t height,std::int32_t refresh){
 // Existing reset binding still reads original water quality. Native hosts use
 // Change_Display_Mode with their own complete resource-reset service.
 return engine::graphics::Change_Display_Mode(width,height,refresh,&Reset_Legacy_Display).Window_Positioned;
}
std::int32_t Set_Display_Mode_Forward_ZS(std::int32_t width,std::int32_t height,std::int32_t refresh){return Set_Display_Mode_ZN(width,height,refresh);}
}
REIMPL_REPLACE(0x140178720,leaf::Set_Display_Mode_ZN);
REIMPL_REPLACE(0x14013d3e0,leaf::Set_Display_Mode_Forward_ZS);
