#include "bounds.hpp"
#include "fog_state.hpp"
#include "game/config/perception.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include <cstddef>
#include <cstdint>
namespace {
template<class Fn>Fn Slot(void* object,std::size_t n){return reinterpret_cast<Fn>((*static_cast<void***>(object))[n]);}
struct Object {std::uint8_t Pad[0x348];std::uint8_t FleetInterface,Pad349,HiddenInterface,OtherInterface;};
static_assert(offsetof(Object,HiddenInterface)==0x34a&&offsetof(Object,OtherInterface)==0x34b);
struct GridState {std::uint8_t Pad[0x50];std::uint8_t Disabled;};
struct Mode {void** VTable;std::uint8_t Pad8[0x190];GridState** Grids;};
static_assert(offsetof(Mode,Grids)==0x198);
struct Player {std::uint8_t Pad[0x62];std::uint8_t IsHuman;};
Player* PlayerByIndex(std::int32_t i){return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));}
}
namespace leaf {
bool Check_Mode_Grid_Points_PC(void* self,std::int32_t player,void* object,std::uint8_t force) {
    auto* mode=static_cast<Mode*>(self); auto* o=static_cast<Object*>(object);
    if (!engine::visibility::Fog_Of_War_Enabled() || !o || (o->OtherInterface==0xff && o->FleetInterface==0xff)) return false;
    if (Relate_Flag_Owner_Pair_Entry(o,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(player)),0)==1 && o->HiddenInterface!=0xff) return false;
    if (!mode->Grids || !mode->Grids[player] || mode->Grids[player]->Disabled==1) return false;
    auto* points=&engine::visibility::Bounds_Scratch();
    engine::visibility::Release_Bounds_Scratch();
    Append_Rotated_Bounds_LS(mode,o,points);
    for (std::int32_t i=0;i<points->ActiveCount;++i) {
        const engine::visibility::Bounds_Point* point=points->Vector+i;
        // GameModeClass slot 72: bool(self); base/Galactic 14013b7d0,
        // Land/Space 14017dc70. Slot 28 is declared by game_interfaces.hpp.
        if (!Slot<bool (*)(void*)>(mode,72)(mode) || !engine::visibility::Fog_Of_War_Enabled()) return false;
        if (!force && !PlayerByIndex(player)->IsHuman) {
            const auto kind=static_cast<std::int32_t>(reinterpret_cast<game::GameModeClass*>(mode)->Get_Sub_Mode_Type());
            std::uint8_t flag;
            switch (kind) { case 0: flag=engine::config::AI_Uses_Fog_Of_War(0); break; case 1: flag=engine::config::AI_Uses_Fog_Of_War(1); break; case 2: flag=engine::config::AI_Uses_Fog_Of_War(2); break; default: return false; }
            if (!flag) return false;
        }
        if (!mode->Grids || !mode->Grids[player] || !Grid_Point_Is_Clear_KL(mode->Grids[player],&point->X)) return false;
    }
    return true;
}
REIMPL_REPLACE(0x14035f470,leaf::Check_Mode_Grid_Points_PC);
}
