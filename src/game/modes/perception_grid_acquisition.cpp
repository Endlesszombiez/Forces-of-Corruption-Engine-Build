#include "perception_grid.hpp"
#include "perception_grid_storage.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "core/hook.hpp"
namespace leaf {
void Initialize_Global_Perception_Grid_UP(const float* minimum,const float* maximum,std::int32_t width,std::int32_t height) {
    auto** global=engine::modes::Tactical_Perception_Grid_Field<void*>();
    if(*global) return;
    void* grid=game_stl::Game_New(0xd0);
    if(grid) grid=leaf::Construct_Tactical_Perception_Grid(grid);
    *global=grid;
    try {
        Initialize_Perception_Grid_UL(grid,minimum,maximum,width,height);
    } catch(...) {
        // Preserve publish-before-initialize on success. Native initialization
        // drains its owning lists on failure and never attaches signal listeners.
        // Discard must not allocate a dispatcher while allocation is failing.
        if(*global==grid)*global=nullptr;
        engine::modes::Discard_Failed_Perception_Grid_Initialization(grid);
        throw;
    }
}
REIMPL_REPLACE(0x1404dcfd0,leaf::Initialize_Global_Perception_Grid_UP);
}
