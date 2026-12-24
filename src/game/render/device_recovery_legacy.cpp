#include "game/render/shader_quality.hpp"
#include "device_recovery.hpp"
#include "game/text/text_record.hpp"
#include <cstdio>
#include <exception>
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "core/hook.hpp"
namespace {
// Recovery reads the same owned shader/water state as effect loading.
engine::graphics::Effect_Load_Options Current_Quality(){return {engine::graphics::Shader_Quality(),engine::graphics::Water_Quality()};}
}
namespace leaf {
std::int32_t Reset_D3D_Device_ZG(){
 const auto result=engine::graphics::Reset_Render_Device(Current_Quality);
 if(SUCCEEDED(result)){
  try{engine::text::Resize_Display_Text();}
  catch(const std::exception& error){std::fprintf(stderr,"Display text resize failed: %s\n",error.what());}
 }
 return result;
}
}
REIMPL_REPLACE(0x140179dc0,leaf::Reset_D3D_Device_ZG);
