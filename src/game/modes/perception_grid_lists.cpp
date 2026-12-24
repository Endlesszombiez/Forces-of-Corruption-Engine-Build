#include "perception_grid_lists.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/particle_constants.hpp"
#include "game/net/packet_pool.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <new>
namespace engine::modes {
namespace {
struct List_Table {const void*(*Type)(void*) noexcept;void*(*Delete)(void*,std::uint32_t);};
const void* Type(void*) noexcept{return engine::graphics::Particle_List_Type_Identity();}
constinit const List_Table entryTable{Type,Delete_Perception_Entry_List},objectTable{Type,Delete_Perception_Object_List};
void* Delete(void* self,std::uint32_t flags,const List_Table* table) {
    auto& list=*static_cast<net::MembershipListLayout*>(self);list.VTable=const_cast<List_Table*>(table);
    while(list.Sentinel.RingNext!=&list.Sentinel){void* member=nullptr;net::Take_Membership(self,&member);}
    engine::graphics::Install_Generic_Object_List_Table(self);
    if(flags&1)game_stl::Game_Delete(self,0x48);return self;
}
}
void* Construct_Perception_List(void* self,Perception_List_Kind kind) noexcept {
    ::new(self)engine::graphics::Generic_Object_List;
    *static_cast<const List_Table**>(self)=kind==Perception_List_Kind::Entries?&entryTable:&objectTable;
    return self;
}
void* New_Perception_List(Perception_List_Kind kind){return Construct_Perception_List(game_stl::Game_New(0x48),kind);}
void* Delete_Perception_Entry_List(void* self,std::uint32_t flags){return Delete(self,flags,&entryTable);}
void* Delete_Perception_Object_List(void* self,std::uint32_t flags){return Delete(self,flags,&objectTable);}
}
REIMPL_REPLACE(0x1406535e0,engine::modes::Delete_Perception_Entry_List);
REIMPL_REPLACE(0x14029b8e0,engine::modes::Delete_Perception_Object_List);
