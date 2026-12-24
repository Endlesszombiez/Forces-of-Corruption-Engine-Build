#include "perception_grid_storage.hpp"
#include "manager.hpp"
#include "game/config/perception.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/net/packet_pool.hpp"
#include "game/render/membership_front.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "core/hook.hpp"
#include <bit>
namespace {
struct Source {std::uint8_t Padding[0x24];std::int32_t Width;std::uint8_t Padding28[0x20];std::int32_t Owner;};
struct Player {std::uint8_t Padding[0x48];std::int32_t Index;};
struct Clock {std::uint8_t Padding[0x10];std::uint32_t Frame;};
static_assert(offsetof(Source,Width)==0x24&&offsetof(Source,Owner)==0x48);
static_assert(offsetof(Player,Index)==0x48&&offsetof(Clock,Frame)==0x10);
}
namespace leaf {
void TacticalPerceptionGridClass_Refresh_Cell(void* object,void* source,std::int32_t cell) {
    if(!source)return;
    auto& input=*static_cast<Source*>(source);
    auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),input.Owner));
    if(!player)return;
    auto& grid=*static_cast<engine::modes::Perception_Grid_Storage*>(object);
    const std::int64_t playerIndex=player->Index;
    auto* clock=*engine::modes::Manager_Field<Clock*,0x38>();
    const auto divisor=engine::config::Current_Perception_Configuration().Fog_Cells_Per_Threat_Cell;
    const std::int32_t row=cell/input.Width,column=cell%input.Width;
    const auto bits=static_cast<std::uint32_t>(row/divisor)*static_cast<std::uint32_t>(grid.Width)+static_cast<std::uint32_t>(column/divisor);
    const std::int64_t index=std::bit_cast<std::int32_t>(bits);
    grid.Timestamps.First[playerIndex].First[index]=clock?clock->Frame:0;
    void* members=grid.Memberships.First[playerIndex].First[index];
    while(net::Front_Membership(members)){void* detached;net::Take_Membership(members,&detached);}
    auto& list=*static_cast<net::MembershipListLayout*>(grid.Cells.First[index]);
    for(auto* node=list.Sentinel.RingNext;node!=&list.Sentinel;node=node->RingNext)
        net::Attach_Membership(grid.Memberships.First[playerIndex].First[index],node->Reserved18,true);
    grid.Cache.First[playerIndex].First[index]=grid.Source.First[playerIndex].First[index];
}
REIMPL_REPLACE(0x140657bb0,TacticalPerceptionGridClass_Refresh_Cell);
}
