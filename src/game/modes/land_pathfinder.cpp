#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "land_pathfinder.hpp"
#include "core/hook.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include <cstdlib>
#include <stdexcept>

namespace engine::modes {
namespace {
constexpr std::size_t Finder_Size=0x188;
using Delete=void*(*)(void*,std::uint32_t);
void* Delete_Finder(void* p,std::uint32_t flags) {
    leaf::Destroy_Land_Pathfinder_PV(p);
    if(flags&1)game_stl::Game_Delete(p,Finder_Size);
    return p;
}
Delete finder_table[]{Delete_Finder};
constexpr std::size_t Dynamic_Size=0x198;
void* Delete_Dynamic(void* p,std::uint32_t flags) {
    leaf::Destroy_Dynamic_Land_Path_Finder_LB(p);
    if(flags&1)game_stl::Game_Delete(p,Dynamic_Size);
    return p;
}
Delete dynamic_table[]{Delete_Dynamic};

struct Holder_Table {void(*Release)(void*);Delete Destroy;};
struct Holder {Holder_Table* Table;void* Instance;};
// The region finder has a map at offset zero, unlike the two polymorphic finders.
void Delete_Region(void* finder) {
    leaf::Destroy_Container_Owner_LS(finder);
    game_stl::Game_Delete(finder,0x168);
}
void Delete_Polymorphic(void* finder) {
    (*static_cast<Delete**>(finder))[0](finder,1);
}
template<auto Destroy>
void Release(void* value) {
    auto* owner=static_cast<Holder*>(value);
    auto* finder=owner->Instance;
    if(!finder)return;
    owner->Instance=nullptr;
    foundation::Remove_Singleton_Holder(owner);
    Destroy(finder);
}
void* Delete_Holder(void* value,std::uint32_t flags) {
    static_cast<Holder*>(value)->Table->Release(value);
    if(flags&1)game_stl::Game_Delete(value,sizeof(Holder));
    return value;
}
Holder_Table holder_table{Release<Delete_Polymorphic>,Delete_Holder};
Holder_Table region_table{Release<Delete_Region>,Delete_Holder};
constinit Holder region_holder{&region_table,nullptr};
constinit Holder holder{&holder_table,nullptr},dynamic_holder{&holder_table,nullptr};
template<Holder& Owner,std::size_t Size,auto Construct,auto Destroy=Delete_Polymorphic>
void* Get_Finder() {
    if(Owner.Instance)return Owner.Instance;
    foundation::Singleton_Registry();
    static const int registered=std::atexit([]{Release<Destroy>(&Owner);});
    if(registered)throw std::runtime_error("Land pathfinder cleanup registration failed");
    void* storage=game_stl::Game_New(Size);
    if(!storage)return nullptr;
    void* finder=nullptr;
    try {
        finder=Construct(storage);
        foundation::Append_Singleton_Holder(&Owner);
    } catch(...) {
        if(finder)Destroy(finder);
        else game_stl::Game_Delete(storage,Size);
        throw;
    }
    return Owner.Instance=finder;
}
}

void Install_Land_Pathfinder_Table(void* value) {
    *static_cast<Delete**>(value)=finder_table;
}
void* Restore_Land_Pathfinder_Holder() {
    holder.Table=&holder_table;
    return holder.Table;
}
void* Land_Region_Pathfinder() {
    return Get_Finder<region_holder,0x168,leaf::Construct_Hint_State_LA,Delete_Region>();
}
void* Land_Pathfinder() {
    return Get_Finder<holder,Finder_Size,leaf::Construct_Land_Path_Finder_KM>();
}
void Install_Dynamic_Land_Pathfinder_Table(void* value) {
    *static_cast<Delete**>(value)=dynamic_table;
}
void Restore_Dynamic_Land_Holder() {dynamic_holder.Table=&holder_table;}
void* Dynamic_Land_Pathfinder() {
    return Get_Finder<dynamic_holder,Dynamic_Size,leaf::Construct_Land_Path_Finder_KN>();
}
REIMPL_REPLACE(0x1403b7cb0,Land_Pathfinder);

namespace {
void* Delete_Position_Holder(void* value,std::uint32_t flags) {
    Restore_Land_Position_Holder();
    if(flags&1)game_stl::Game_Delete(value,sizeof(Holder));
    return value;
}
Holder_Table position_table{leaf::Release_Registered_Byte_LK,Delete_Position_Holder};
constinit Holder position_holder{&position_table,nullptr};
}
void Restore_Land_Position_Holder() {position_holder.Table=&position_table;}
void* Land_Position_Finder() {
    if(position_holder.Instance)return position_holder.Instance;
    foundation::Singleton_Registry();
    static const int registered=std::atexit([]{leaf::Release_Registered_Byte_LK(&position_holder);});
    if(registered)throw std::runtime_error("Position finder cleanup registration failed");
    void* token=game_stl::Game_New(1);
    if(!token)return nullptr;
    try {foundation::Append_Singleton_Holder(&position_holder);}
    catch(...) {game_stl::Game_Delete(token,1);throw;}
    return position_holder.Instance=token;
}
}
