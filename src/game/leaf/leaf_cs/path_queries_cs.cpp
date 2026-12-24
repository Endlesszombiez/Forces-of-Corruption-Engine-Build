#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
namespace {
struct PathGridCS {
    std::uint32_t** Layers;
    std::uint8_t Pad8[0x68-8];
    std::int32_t Width, Height;
    std::uint8_t Pad70[0xa0-0x70];
    std::int32_t OriginX, OriginY, RegionWidth, RegionHeight;
};
struct ThreatOwnerCS { std::uint8_t Pad0[0x58];std::int32_t Player; };
struct ThreatPathCS {
    std::uint8_t Pad0[0x120];ThreatOwnerCS* Owner;
    std::uint8_t Pad128[0x134-0x128];float Threshold, Multiplier;
};
struct CostTypeCS {
    std::uint8_t Pad0[0x2358];std::int32_t Cost;
    std::uint8_t Pad235c[0x23e0-0x235c];float OrdinaryMultiplier, SpecialMultiplier;
};
struct CostComponentCS { std::uint8_t Pad0[0x2f4];std::int32_t SpecialIndex; };
struct CostObjectCS {
    std::uint8_t Pad0[0xb8];CostComponentCS* Component;
    std::uint8_t Padc0[0x298-0xc0];CostTypeCS* Type;
};
static_assert(offsetof(PathGridCS,Width)==0x68);
static_assert(offsetof(PathGridCS,OriginX)==0xa0);
static_assert(offsetof(PathGridCS,RegionHeight)==0xac);
static_assert(offsetof(ThreatOwnerCS,Player)==0x58);
static_assert(offsetof(ThreatPathCS,Owner)==0x120);
static_assert(offsetof(ThreatPathCS,Threshold)==0x134);
static_assert(offsetof(ThreatPathCS,Multiplier)==0x138);
static_assert(offsetof(CostObjectCS,Component)==0xb8);
static_assert(offsetof(CostObjectCS,Type)==0x298);
static_assert(offsetof(CostComponentCS,SpecialIndex)==0x2f4);
static_assert(offsetof(CostTypeCS,Cost)==0x2358);
static_assert(offsetof(CostTypeCS,OrdinaryMultiplier)==0x23e0);
static_assert(offsetof(CostTypeCS,SpecialMultiplier)==0x23e4);
std::int32_t SignedCS(std::uint32_t value) { return std::bit_cast<std::int32_t>(value); }
}
namespace leaf {
// Original name unknown. Refresh precedes every range/storage read; native
// index arithmetic wraps at 32 bits even though comparisons are signed.
std::uint32_t Query_Regional_Path_Flags_CS(void* object,const std::int32_t* cell,std::int32_t layer) {
    if (layer==-1) return 0xffffffffu;
    leaf::Rebuild_Collision_Grid_UB(object);
    auto* self=static_cast<PathGridCS*>(object);
    const auto x=cell[0], originX=self->OriginX, y=cell[1];
    if (x<originX || x>=SignedCS(static_cast<std::uint32_t>(originX)+static_cast<std::uint32_t>(self->RegionWidth))) return 0xffffffffu;
    if (y<self->OriginY || y>=SignedCS(static_cast<std::uint32_t>(self->OriginY)+static_cast<std::uint32_t>(self->RegionHeight))) return 0xffffffffu;
    const auto index=(static_cast<std::uint32_t>(y)-static_cast<std::uint32_t>(self->OriginY))*static_cast<std::uint32_t>(self->Width)-static_cast<std::uint32_t>(originX)+static_cast<std::uint32_t>(x);
    if (index>=static_cast<std::uint32_t>(self->Width)*static_cast<std::uint32_t>(self->Height)) return 0xffffffffu;
    return self->Layers[layer][index];
}
REIMPL_REPLACE(0x14050e610,Query_Regional_Path_Flags_CS);
float Path_Position_Threat_Multiplier_CS(void* object,const float* position) {
    auto* self=static_cast<ThreatPathCS*>(object);
    auto* threat=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    if (!threat || !self->Owner) return 1.0f;
    auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Owner->Player);
    const float score=static_cast<float>(leaf::Sample_Threat_Grid_PH(threat,position,player));
    if (self->Threshold>score) return 1.0f;
    const float multiplier=score*self->Multiplier+1.0f;
    return multiplier>1.0f ? multiplier : 1.0f;
}
REIMPL_REPLACE(0x1405a38a0,Path_Position_Threat_Multiplier_CS);
float Object_Team_Cost_CS(void* object,void* target) {
    auto* self=static_cast<CostObjectCS*>(object);
    auto* other=static_cast<CostObjectCS*>(target);
    if (!self || !other) return 0.0f;
    const float cost=static_cast<float>(other->Type->Cost);
    if (cost<=1.0f) return 0.0f;
    auto* active=static_cast<CostObjectCS*>(leaf::Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
    if (!active || !active->Component) return cost;
    return cost*(active->Component->SpecialIndex!=-1 ? self->Type->SpecialMultiplier : self->Type->OrdinaryMultiplier);
}
REIMPL_REPLACE(0x1405b0ec0,Object_Team_Cost_CS);
}
