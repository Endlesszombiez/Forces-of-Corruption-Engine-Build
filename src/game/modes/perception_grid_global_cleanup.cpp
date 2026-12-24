#include "perception_grid.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "core/hook.hpp"
namespace leaf {
std::uintptr_t Clear_Tactical_Perception_Grid_MG(std::uint8_t keep) {
    void*& grid = *engine::modes::Tactical_Perception_Grid_Field<void*>();
    if (keep) {
        if (!grid) grid = nullptr;
        return 0;
    }
    std::uintptr_t result = 0;
    if (grid) {
        // TacticalPerceptionGridClass from 140653340; slot 0 1406536a0.
        using Fn = void* (*)(void*, std::uint32_t);
        result = reinterpret_cast<std::uintptr_t>((*static_cast<Fn**>(grid))[0](grid, 1));
    }
    grid = nullptr;
    return result;
}
REIMPL_REPLACE(0x1404dd180, leaf::Clear_Tactical_Perception_Grid_MG);
}
