#include "perception_grid_storage.hpp"
#include "game/behaviors/perception_entries.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/net/packet_pool.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/generator.hpp"
#include "game/signals/registry.hpp"
#include <cstring>
namespace {
struct CategoryType {std::uint8_t Pad[0x1648];std::uint64_t Categories;};
struct Object {
    void* Table;std::uint8_t Pad08[0x10];std::uint64_t Membership[4];
    std::uint8_t Signal[0x20];std::int32_t Player;std::uint8_t Pad5c[0x23c];CategoryType* Type;
    std::uint8_t Pad2a0[0x30];DynamicVectorClass<void*>* Components;
    std::uint8_t Pad2d8[0x5f];std::int8_t Kind;
};
struct ComponentInfo {std::uint8_t Pad[0x48];std::uint32_t Kind;std::uint8_t Enabled;};
struct Component {std::uint8_t Pad[0x20];ComponentInfo* Info;};
struct Player {std::uint8_t Pad[0x48];std::int32_t Index;};
static_assert(offsetof(Object,Membership)==0x18&&offsetof(Object,Signal)==0x38&&offsetof(Object,Player)==0x58);
static_assert(offsetof(Object,Type)==0x298&&offsetof(Object,Components)==0x2d0&&offsetof(Object,Kind)==0x337);
static_assert(offsetof(Component,Info)==0x20&&offsetof(ComponentInfo,Kind)==0x48&&offsetof(ComponentInfo,Enabled)==0x4c&&offsetof(Player,Index)==0x48);
template<class T>T Slot(void* p,unsigned i){return reinterpret_cast<T>((*static_cast<void***>(p))[i]);}
// Same native field reader as registered294df0: member2d0, signed count10.
std::int32_t Component_Count(Object* o){return o->Components?o->Components->ActiveCount:0;}
void Register(void* generator){engine::signals::Register_Generator(engine::signals::Get_Dispatcher(),reinterpret_cast<std::uintptr_t>(generator));}
}
namespace leaf {
void Attach_Object_To_Perception_Grid_UJ(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    namespace b=engine::behaviors;namespace m=engine::modes;namespace sig=engine::signals;
    auto* obj=static_cast<Object*>(object);auto* grid=static_cast<m::Perception_Grid_Storage*>(self);
    // The first query forwards incoming r8/r9; subsequent queries have two arguments.
    void* behavior=Slot<void*(*)(void*,std::uint32_t,std::uintptr_t,std::uintptr_t)>(object,2)(object,18,pass_r8,pass_r9);
    if(!behavior)return;
    for(std::int32_t i=0;i<Component_Count(obj);++i){
        auto* component=static_cast<Component*>(Vector_Element_Or_Null(object,i));
        if(component->Info->Kind-5U<6&&component->Info->Enabled)
            b::Create_And_Append_Perception_Entry(behavior,object,i);
    }
    if(b::Table_Count_18_Or_Zero(behavior)==0)b::Create_And_Append_Perception_Entry(behavior,object,-1);
    auto* type=obj->Kind==-1?static_cast<CategoryType*>(Query_Slot2_Then_Forward(object)):obj->Type;
    grid->Tail|=type->Categories;
    if(collision::Find_Owner_By_Index(players::Primary_Field<void>(),obj->Player)){
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),obj->Player));
        net::Attach_Membership(grid->Objects.First[player->Index],obj->Membership,true);
    }
    for(std::int32_t i=0;i<players::Primary_Count();++i){
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(players::Primary_Field<void>(),i));
        if(!player||!b::Byte_Table_Lookup_Or_One(behavior,player))continue;
        const auto index=player->Index;
        void* current=Slot<void*(*)(void*,std::uint32_t)>(object,2)(object,18);if(!current)continue;
        for(std::int32_t j=0;j<b::Table_Count_18_Or_Zero(current);++j){
            auto* entry=static_cast<m::Perception_Entry*>(b::Pointer_Table_Entry_Or_Null(current,j));
            std::memcpy(entry->Radii.First+index,&entry->Radius,4);
            std::memcpy(entry->Positions.First+index,&entry->Position,8);
            std::memcpy(entry->Rotations.First+index,&entry->Rotation,12);
            entry->States.First[index]=entry->State;
        }
    }
    // Original acquires dispatcher even if this generator already has a map.
    (void)sig::Get_Dispatcher();sig::Attach_Listener(obj->Signal,40,self,Register);
}
REIMPL_REPLACE(0x1406537d0,Attach_Object_To_Perception_Grid_UJ);
}
