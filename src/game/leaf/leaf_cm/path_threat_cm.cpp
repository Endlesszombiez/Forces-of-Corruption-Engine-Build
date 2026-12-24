#include "game/modes/terrain_grid.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
namespace {
struct ThreatOwnerCM { std::uint8_t Pad0[0x58]; std::int32_t Player; };
static_assert(offsetof(ThreatOwnerCM, Player)==0x58);
struct ThreatPathCM {
    std::uint8_t Pad0[0x120];
    ThreatOwnerCM* Owner;
    std::uint8_t Pad128[0x134-0x128];
    float Threshold;
    float Multiplier;
};
static_assert(offsetof(ThreatPathCM, Owner)==0x120);
static_assert(offsetof(ThreatPathCM, Threshold)==0x134);
static_assert(offsetof(ThreatPathCM, Multiplier)==0x138);
}
namespace leaf {
// Original name unknown. Pseudocode loses the float return and scaling tail.
float Path_Cell_Threat_Multiplier_CM(void* object, const std::int32_t* cell) {
    auto* self=static_cast<ThreatPathCM*>(object);
    auto* threat=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    float position[3];
    position[1]=static_cast<float>(cell[1]) * engine::modes::Terrain_Grid().Cell_Height;
    position[0]=static_cast<float>(cell[0]) * engine::modes::Terrain_Grid().Cell_Width;
    position[2]=0.0f;
    if (!threat || !self->Owner) return 1.0f;
    auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Owner->Player);
    const float score=static_cast<float>(leaf::Sample_Threat_Grid_PH(threat,position,player));
    if (self->Threshold>score) return 1.0f;
    const float multiplier=score*self->Multiplier+1.0f;
    // COMISS/JA clamps unordered results to one as well.
    return multiplier>1.0f ? multiplier : 1.0f;
}
REIMPL_REPLACE(0x1405a37d0, Path_Cell_Threat_Multiplier_CM);
}
