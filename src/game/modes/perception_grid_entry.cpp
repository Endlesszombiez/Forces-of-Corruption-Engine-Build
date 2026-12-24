#include "perception_grid_entry.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/players/registry_access.hpp"
#include <stdexcept>
namespace {
namespace m=engine::modes;
constinit const m::Perception_Entry_Table table{m::Delete_Perception_Entry};
std::uint64_t Player_Count() {return static_cast<std::uint64_t>(static_cast<std::int64_t>(players::Primary_Count()));}
template<class T> void Fill(game_stl::Vector<T>& v,std::uint64_t n,const T& value) {
    v={};
    if(n>0xffffffffffffffffULL/sizeof(T)) throw std::length_error("vector too long");
    if(!n)return;
    auto* p=static_cast<T*>(game_stl::Allocate_Bytes(n*sizeof(T)));
    v.First=p;v.End=p+n;
    for(std::uint64_t i=0;i<n;++i)p[i]=value;
    v.Last=p+n;
}
template<class T> void Free(game_stl::Vector<T>& v) {if(v.First)game_stl::Free_Storage(&v);}
// Also used for construction rollback, restricted to headers already initialized.
void Free_Prefix(m::Perception_Entry& e,unsigned initialized) {
    if(initialized>=5)Free(e.States);
    if(initialized>=4)Free(e.Scales);
    if(initialized>=3)Free(e.Rotations);
    if(initialized>=2)Free(e.Positions);
    if(initialized>=1)Free(e.Radii);
}
}
namespace leaf {
void* Construct_Perception_Grid_Entry_UA(void* self) {
    auto& e=*static_cast<engine::modes::Perception_Entry*>(self);
    e.Table=&table;e.Chain=nullptr;e.Object=nullptr;e.Index=-1;e.Radius=-1.0f;
    e.Position={};e.Rotation={};e.Scale=1.0f;e.State=-1;
    unsigned initialized=0;
    try {
        auto n=Player_Count();initialized=1;Fill(e.Radii,n,-1.0f);
        n=Player_Count();initialized=2;Fill(e.Positions,n,engine::modes::Perception_Pair{});
        n=Player_Count();initialized=3;Fill(e.Rotations,n,engine::modes::Perception_Triple{});
        n=Player_Count();initialized=4;Fill(e.Scales,n,1.0f);
        e.States={};n=Player_Count();initialized=5;Fill(e.States,n,std::int32_t{-1});
    } catch(...) {Free_Prefix(e,initialized);throw;}
    return self;
}
REIMPL_REPLACE(0x140653100,Construct_Perception_Grid_Entry_UA);
void Destroy_Linked_Vectors_KT(void* self) {
    Free_Prefix(*static_cast<engine::modes::Perception_Entry*>(self),5);
    static_cast<MultiLinkedListMember*>(self)->Unlink_All();
}
REIMPL_REPLACE(0x140653470,Destroy_Linked_Vectors_KT);
}
namespace engine::modes {
void* Delete_Perception_Entry(void* self,std::uint32_t flags) {
    leaf::Destroy_Linked_Vectors_KT(self);
    if(flags&1)game_stl::Game_Delete(self,0xb8);
    return self;
}
REIMPL_REPLACE(0x140653660,Delete_Perception_Entry);
}
