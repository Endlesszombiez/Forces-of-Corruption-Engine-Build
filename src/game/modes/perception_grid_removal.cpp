#include "perception_grid_storage.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/generator.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/net/packet_pool.hpp"
#include <xmmintrin.h>
namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
struct Vec3{float X,Y,Z;};
struct Object {
    std::uint8_t Pad0[0x18]; std::uint8_t Membership[0x20]; std::uint8_t Signal[0x20]; std::int32_t OwnerId;
    std::uint8_t Pad5c[0x1c]; Vec3 Position,Angles; std::uint8_t Pad90[0x18]; void* Movement;
    std::uint8_t Padb0[8]; void* PlanetData; std::uint8_t Padc0[0x1d8]; void* Type;
    std::uint8_t Pad2a0[0xa7]; std::uint8_t ShieldIndex,TeamIndex;
};
FIELD(Object,Membership,0x18); FIELD(Object,Signal,0x38); FIELD(Object,OwnerId,0x58); FIELD(Object,Position,0x78); FIELD(Object,Angles,0x84); FIELD(Object,Movement,0xa8); FIELD(Object,PlanetData,0xb8); FIELD(Object,Type,0x298); FIELD(Object,ShieldIndex,0x347); FIELD(Object,TeamIndex,0x348);
struct Player { std::uint8_t Pad0[0x48]; std::int32_t Index; std::uint8_t Pad4c[0x1c]; void* Faction; };
FIELD(Player,Index,0x48); FIELD(Player,Faction,0x68);
struct Grid { std::uint8_t Pad0[0x40]; game_stl::Vector<void*>* Layers; std::uint8_t Pad48[0x40]; void** Memberships; std::uint8_t Pad90[0x20]; std::int32_t Width,Height; float CellWidth,CellHeight; };
FIELD(Grid,Layers,0x40); FIELD(Grid,Memberships,0x88); FIELD(Grid,Width,0xb0); FIELD(Grid,Height,0xb4); FIELD(Grid,CellWidth,0xb8); FIELD(Grid,CellHeight,0xbc);
struct Obstacle { std::uint8_t Pad0[0x40]; float* Radii; std::uint8_t Pad48[0x10]; float (*Positions)[2]; };
FIELD(Obstacle,Radii,0x40); FIELD(Obstacle,Positions,0x58);
void* Interface(void* object,std::int32_t id){return (*static_cast<void*(***)(void*,std::int32_t)>(object))[2](object,id);}
std::int32_t PlayerCount(){return static_cast<std::int32_t>((*players::Primary_Field<std::intptr_t,8>()-*players::Primary_Field<std::intptr_t>())>>3);}
std::int32_t Truncate(float v){return _mm_cvttss_si32(_mm_set_ss(v));}
#undef FIELD
}
namespace leaf {
std::uintptr_t TacticalPerceptionGridClass_Remove_Object_NK(void* self,void* signal) {
    // SignalGeneratorClass subobject is +38 in GameObjectClass.
    Object* object=signal?reinterpret_cast<Object*>(static_cast<std::uint8_t*>(signal)-offsetof(Object,Signal)):nullptr;
    void* behavior=Interface(object,0x12); if(!behavior) return 0;
    auto* grid=static_cast<Grid*>(self);
    if(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerId)) {
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerId));
        net::Detach_Membership(grid->Memberships[player->Index],object->Membership);
    }
    for(std::int32_t i=0;i<PlayerCount();++i) {
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if(!player || !engine::behaviors::Byte_Table_Lookup_Or_One(behavior,player)) continue;
        const auto layer=player->Index; void* table=Interface(object,0x12); if(!table) continue;
        for(std::int32_t j=0;j<engine::behaviors::Table_Count_18_Or_Zero(table);++j) {
            auto* entry=static_cast<Obstacle*>(engine::behaviors::Pointer_Table_Entry_Or_Null(table,j));
            if(0.0f>entry->Radii[layer]) break;
            const float x=entry->Positions[layer][0],y=entry->Positions[layer][1]; const float radius=entry->Radii[player->Index];
            const auto width=grid->Width;
            const auto lx=Truncate((x-radius)/grid->CellWidth),hx=Truncate((radius+x)/grid->CellWidth);
            const auto ly=Truncate((y-radius)/grid->CellHeight),hy=Truncate((radius+y)/grid->CellHeight);
            const auto x0=lx>0?lx:0,x1=hx<width-1?hx:width-1,y0=ly>0?ly:0,y1=hy<grid->Height-1?hy:grid->Height-1;
            std::int64_t cell=static_cast<std::int32_t>(width*y0+x0);
            const auto step=static_cast<std::int64_t>(static_cast<std::int32_t>((x0-1)+(width-x1)));
            for(std::int32_t row=y0;row<=y1;++row) {
                for(std::int32_t col=x0;col<=x1;++col) { net::Detach_Membership(grid->Layers[player->Index].First[cell],entry); ++cell; }
                cell+=step;
            }
        }
    }
    for(std::int32_t i=0;i<engine::behaviors::Table_Count_18_Or_Zero(behavior);++i) {
        void* entry=engine::behaviors::Pointer_Table_Entry_Or_Null(behavior,i); if(entry) Remove_Grid_Influence_MV(self,entry);
    }
    (void)engine::signals::Get_Dispatcher();
    return engine::signals::Detach_Listener(object->Signal,0x28,self);
}
REIMPL_REPLACE(0x1406585f0,leaf::TacticalPerceptionGridClass_Remove_Object_NK);
}
