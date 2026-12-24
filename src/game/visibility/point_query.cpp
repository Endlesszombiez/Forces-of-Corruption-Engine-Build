#include "fog_state.hpp"
#include "game/config/perception.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// GameModeClass grid array and per-player grid handle, 14035f3b0.
struct Mode_Grid_OJ { std::uint8_t Pad[0x198]; void** Grids; };
struct Player_Grid_OJ { std::uint8_t Pad[0x62]; std::uint8_t IsHuman; };
static_assert(offsetof(Mode_Grid_OJ,Grids)==0x198);
static_assert(offsetof(Player_Grid_OJ,IsHuman)==0x62);
}
namespace leaf {
bool GameModeClass_Grid_Point_OJ(void* self, std::int32_t player, const float* point, std::uint8_t force) {
    // GameModeClass slots 72 (14017dc70/14013b7d0), 28 (14018ceb0/14018cec0).
    using Enabled=bool(*)(void*); using Kind=std::int32_t(*)(void*);
    if(!(*reinterpret_cast<Enabled* const*>(self))[72](self) || !engine::visibility::Fog_Of_War_Enabled()) return false;
    if(!force) {
        auto* state=reinterpret_cast<Player_Grid_OJ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));
        if(!state->IsHuman) {
            const auto kind=(*reinterpret_cast<Kind* const*>(self))[28](self);
            std::uint8_t flag=0;
            switch(kind) { case 0:flag=engine::config::AI_Uses_Fog_Of_War(0);break;case 1:flag=engine::config::AI_Uses_Fog_Of_War(1);break;case 2:flag=engine::config::AI_Uses_Fog_Of_War(2);break;default:return false; }
            if(!flag) return false;
        }
    }
    auto* grids=static_cast<Mode_Grid_OJ*>(self)->Grids;
    return grids && grids[player] && Grid_Point_Is_Clear_KL(grids[player],point);
}
REIMPL_REPLACE(0x14035f3b0, leaf::GameModeClass_Grid_Point_OJ);
}
