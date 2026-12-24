#include "core/hook.hpp"
#include "perception_grid_initialization.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
namespace {
std::int32_t Perception_Player_Count(){return static_cast<std::int32_t>(::players::Primary_Field<game_stl::Vector<void*>>()->size());}
}
namespace leaf {
void Initialize_Perception_Grid_UL(void* self,const float* minimum,const float* maximum,std::int32_t width,std::int32_t height){
    engine::modes::Initialize_Perception_Grid_Storage(self,minimum,maximum,width,height,Perception_Player_Count);
}
REIMPL_REPLACE(0x140657fc0,Initialize_Perception_Grid_UL);
}

