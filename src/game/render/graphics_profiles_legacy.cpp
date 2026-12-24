#include "graphics_profiles.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "core/hook.hpp"
namespace leaf {
std::uint32_t Get_Graphics_Detail_VH(std::uint32_t index,void* output){
 auto& db=engine::graphics::Graphics_Profiles();
 // Device identity, memory, CPU and the shared player benchmarks are owned.
 // VC now captures, logs and matches through the owned hardware-detection service.
 if(!db.Selected){engine::graphics::Hardware_Profile snapshot;if(!Capture_Hardware_Profile_VC(&snapshot))return 0;}
 return engine::graphics::Selected_Graphics_Profile(db,index,*static_cast<engine::graphics::Graphics_Detail*>(output))?1u:0u;
}
}
REIMPL_REPLACE(0x14025f0f0,leaf::Get_Graphics_Detail_VH);
