#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/net/packet_pool.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/generator.hpp"
#include <xmmintrin.h>
namespace {
template<class T>T Slot(void* object,unsigned n){return reinterpret_cast<T>((*static_cast<void***>(object))[n]);}
void* Interface(void* object,std::int32_t id){return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id);}
std::int32_t PlayerCount(){return players::Primary_Count();}
std::int32_t Truncate(float f){return _mm_cvttss_si32(_mm_set_ss(f));}
struct Grid_Owner {std::uint8_t Pad[0x40];game_stl::Vector<void*>* Layers;std::uint8_t Pad48[0x68];std::int32_t Width,Height;float Cell_Width,Cell_Height;};
struct Layer {std::uint8_t Pad[0x48];std::int32_t Index;};
struct Obstacle {std::uint8_t Pad[0x40];float* Radii;std::uint8_t Pad48[0x10];float (*Positions)[2];};
struct Grid {std::uint8_t Pad[0x88];void** Memberships;};
struct GameObject {std::uint8_t Pad[0x18];std::uint8_t Membership[0x20];std::uint8_t Signals[0x20];std::int32_t OwnerId;};
using Player=Layer;
static_assert(offsetof(Grid_Owner,Layers)==0x40&&offsetof(Grid_Owner,Width)==0xb0&&offsetof(Grid_Owner,Cell_Height)==0xbc);
static_assert(offsetof(Layer,Index)==0x48&&offsetof(Obstacle,Radii)==0x40&&offsetof(Obstacle,Positions)==0x58);
static_assert(offsetof(Grid,Memberships)==0x88&&offsetof(GameObject,Membership)==0x18&&offsetof(GameObject,Signals)==0x38&&offsetof(GameObject,OwnerId)==0x58);
}
namespace leaf {
std::uintptr_t Detach_Obstacle_From_Grid_MU(void* self, void* object, void* layer) {
    if (!object) return 0; // Incoming RAX on the null path is unspecified.
    auto* grid = static_cast<Grid_Owner*>(self);
    auto* descriptor = static_cast<Layer*>(layer);
    const std::int64_t layer_index = descriptor->Index;
    // GameObjectClass primary slot 2 (140395ac0): Get_Interface(18).
    using Get = void* (*)(void*, std::int32_t);
    void* behavior = Slot<Get>(object, 2)(object, 18);
    if (!behavior) return 0;
    using Count = std::int32_t (*)(void*);
    using Entry = void* (*)(void*, std::int32_t);
    auto count = engine::behaviors::Table_Count_18_Or_Zero(behavior);
    if (count <= 0) return static_cast<std::uint32_t>(count);
    for (std::int32_t index = 0;;) {
        auto* obstacle = static_cast<Obstacle*>(engine::behaviors::Pointer_Table_Entry_Or_Null(behavior,index));
        float* radii = obstacle->Radii;
        // COMISS 0,radius; JA exits only for strictly negative, ordered radius.
        if (radii[layer_index] < 0.0f) return reinterpret_cast<std::uintptr_t>(radii);
        const float radius = radii[descriptor->Index];
        const float x = obstacle->Positions[layer_index][0], y = obstacle->Positions[layer_index][1];
        const std::int32_t width = grid->Width;
        auto x0 = Truncate((x - radius) / grid->Cell_Width); if (x0 <= 0) x0 = 0;
        auto x1 = Truncate((x + radius) / grid->Cell_Width); if (x1 >= width - 1) x1 = width - 1;
        auto y0 = Truncate((y - radius) / grid->Cell_Height); if (y0 <= 0) y0 = 0;
        auto y1 = Truncate((radius + y) / grid->Cell_Height); if (y1 >= grid->Height - 1) y1 = grid->Height - 1;
        const auto row_step = static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(x0) - 1u + static_cast<std::uint32_t>(width) - static_cast<std::uint32_t>(x1)));
        if (y0 <= y1) {
            auto cell = static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(width) * static_cast<std::uint32_t>(y0) + static_cast<std::uint32_t>(x0)));
            auto rows = static_cast<std::uint32_t>(y1) - static_cast<std::uint32_t>(y0) + 1u;
            do {
                if (x0 <= x1) {
                    auto columns = static_cast<std::uint32_t>(x1) - static_cast<std::uint32_t>(x0) + 1u;
                    do {
                        // Re-read layer and its cell vector before every detach.
                        void* list = grid->Layers[descriptor->Index].First[cell++];
                        net::Detach_Membership(list,obstacle);
                    } while (--columns);
                }
                cell += row_step;
            } while (--rows);
        }
        ++index;
        count = engine::behaviors::Table_Count_18_Or_Zero(behavior);
        if (index >= count) return static_cast<std::uint32_t>(count);
    }
}
REIMPL_REPLACE(0x140657db0, leaf::Detach_Obstacle_From_Grid_MU);
std::uintptr_t Remove_Object_From_Influence_Grid_MW(void* self,void* object) {
    void* behavior=Interface(object,0x12); if(!behavior) return 0;
    auto* s=static_cast<Grid*>(self); auto* o=static_cast<GameObject*>(object);
    if(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->OwnerId)) {
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->OwnerId));
        net::Detach_Membership(s->Memberships[player->Index],o->Membership);
    }
    for(std::int32_t i=0;i<PlayerCount();++i) {
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
        if(player&&engine::behaviors::Byte_Table_Lookup_Or_One(behavior,player)) Detach_Obstacle_From_Grid_MU(self,object,player);
    }
    using CountFn=std::int32_t(*)(void*); using AtFn=void*(*)(void*,std::int32_t);
    for(std::int32_t i=0;i<engine::behaviors::Table_Count_18_Or_Zero(behavior);++i) {
        void* obstacle=engine::behaviors::Pointer_Table_Entry_Or_Null(behavior,i); if(obstacle) Remove_Grid_Influence_MV(self,obstacle);
    }
    (void)engine::signals::Get_Dispatcher();
    return engine::signals::Detach_Listener(o->Signals,0x28,self);
}
REIMPL_REPLACE(0x140658930,leaf::Remove_Object_From_Influence_Grid_MW);
}
