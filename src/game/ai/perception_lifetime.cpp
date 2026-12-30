#include "game/foundation/hash_map_layout.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "perception_load_state.hpp"
#include "player_restore.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "perception_lifetime.hpp"
#include "diagnostics.hpp"
#include "game/foundation/memory.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstdlib>
#include <stdexcept>
namespace leaf_ds {void AIPerceptionSystemClass_Clear_Entries(void*);}
namespace engine::ai {
namespace {
std::uintptr_t Zero(){return 0;}
[[noreturn]] void Pure(){std::abort();}
// Resolve only repository registrations. No image address is read or called.
void* Method(std::uintptr_t identity){if(identity==0x14076af38)return reinterpret_cast<void*>(Pure);if(identity==0x14017d070)return reinterpret_cast<void*>(Zero);for(auto* r=reimpl::replacements();r;r=r->next)if(r->va==identity)return r->target;throw std::logic_error("Unregistered native AI virtual method");}
template<std::size_t N>auto Table(const std::array<std::uintptr_t,N>& ids){std::array<void*,N> out{};for(std::size_t i=0;i<N;++i)out[i]=Method(ids[i]);return out;}
auto& tactical_table(){static auto table=[] {auto t=Table(std::array<std::uintptr_t,11>{0x1405f4c30,0x1405f5040,0x1405f5d70,0x1405f5ab0,0x1405f52e0,0x1405f5230,0x1405f5360,0x1405f51e0,0x1405f52b0,0x1405f5390,0x1405f55f0});return t;}();return table;}
auto& serviced_table(){static auto table=[] {auto t=Table(std::array<std::uintptr_t,6>{0x14064c2a0,0x14017d070,0x14064c4d0,0x14076af38,0x14064c420,0x14064c350});t[0]=reinterpret_cast<void*>(Delete_Serviced_System);return t;}();return table;}
auto& perception_table(){static auto table=[] {auto t=Table(std::array<std::uintptr_t,13>{0x1404db190,0x1404dc410,0x1404e0180,0x1404de260,0x1404dfd90,0x1404df230,0x14001fa90,0x1404e0220,0x14076af38,0x14017d070,0x14017d070,0x14001fa90,0x1404df960});t[0]=reinterpret_cast<void*>(Delete_Perception);return t;}();return table;}
auto& galactic_table(){static auto table=[] {auto t=Table(std::array<std::uintptr_t,13>{0x1404e18c0,0x1404dc410,0x1404e4510,0x1404de260,0x1404e4110,0x1404e28e0,0x1404e2060,0x1404e4520,0x1404e1e00,0x14017d070,0x14017d070,0x14001fa90,0x1404e3e30});t[0]=reinterpret_cast<void*>(Delete_Galactic_Perception);return t;}();return table;}
struct Galactic {Perception Base;game_stl::Vector<void*> Locations;};
static_assert(sizeof(Galactic)==0xe8);
Galactic_Shared shared{};
void Initialize_Flags(Flag_Map& m){auto* head=static_cast<Flag_Node*>(foundation::Allocate(0x40));head->Next=head->Previous=head;
 try{auto** buckets=static_cast<Flag_Node**>(foundation::Allocate(128));for(unsigned i=0;i<16;++i)buckets[i]=head;m.Traits=0;m.Load=1;m.Head=head;m.Size=0;m.Buckets={buckets,buckets+16,buckets+16};m.Mask=7;m.Count=8;}catch(...){foundation::Deallocate_Sized(head,0x40);throw;}}
void Destroy_Flags(Flag_Map& m){for(auto* n=m.Head->Next;n!=m.Head;){auto* next=n->Next;game_stl::Tidy(&n->Name);foundation::Deallocate_Sized(n,0x40);n=next;}game_stl::Free_Storage(&m.Buckets);foundation::Deallocate_Sized(m.Head,0x40);m.Head=nullptr;m.Size=0;}
}
Galactic_Shared& Galactic_Perception_Shared() noexcept{return shared;}
void Release_Galactic_Vector(bool active){game_stl::Free_Storage(active?&shared.Active:&shared.Inactive);}
void Destroy_Travel_Weights(void* p){foundation::Destroy_Identity_Map(reinterpret_cast<foundation::IdentityMap*>(static_cast<char*>(p)+0x40));statics::Destroy_Hash_Map_Trivial<0x18>(static_cast<std::uint8_t*>(p));}
void Install_Tactical_Manager_Table(void* p){*static_cast<void***>(p)=tactical_table().data();}
void Install_Serviced_Table(void* p){*static_cast<void***>(p)=serviced_table().data();}
void Install_Perception_Table(void* p,bool galactic){*static_cast<void***>(p)=galactic?galactic_table().data():perception_table().data();}
void* New_Tactical_Manager(void* player){if(!player)return nullptr;void* p=foundation::Allocate(0x70);try{leaf::Construct_Tactical_AI_Manager(p);*reinterpret_cast<void**>(static_cast<char*>(p)+0x28)=player;return p;}catch(...){foundation::Deallocate_Sized(p,0x70);throw;}}
void* Construct_Perception(void* p,void* context){Player_Restore::Loading_System(p);leaf::Construct_ServicedAI_Object(p,context);Install_Perception_Table(p);auto* s=static_cast<Perception*>(p);foundation::Initialize_Identity_Map(&s->Evaluators);try{Initialize_Flags(s->Flags);}catch(...){foundation::Destroy_Identity_Map(&s->Evaluators);throw;}s->Names={};return p;}
void Destroy_Perception(void* p){Forget_Perception_Records(p);Install_Perception_Table(p);auto* s=static_cast<Perception*>(p);leaf_ds::AIPerceptionSystemClass_Clear_Entries(p);engine::players::Destroy_Player_Names(&s->Names);Destroy_Flags(s->Flags);foundation::Destroy_Identity_Map(&s->Evaluators);leaf::Destroy_Serviced_AI_System_WL(p,0,0,0);}
void* Delete_Perception(void* p,unsigned flags){Destroy_Perception(p);if(flags&1)foundation::Deallocate_Sized(p,0xd0);return p;}
void* Delete_Galactic_Perception(void* p,unsigned flags){Install_Perception_Table(p,true);leaf::Tidy_Reference_Vector_MC(&static_cast<Galactic*>(p)->Locations);Destroy_Perception(p);if(flags&1)foundation::Deallocate_Sized(p,0xf0);return p;}
void* Delete_Serviced_System(void* p,unsigned flags){Install_Serviced_Table(p);leaf::Destroy_Serviced_AI_System_WL(p,0,0,0);if(flags&1)foundation::Deallocate_Sized(p,0x38);return p;}
}

namespace engine::ai {
namespace {
void* Create_Learning_Product(void* context) {
    void* memory = foundation::Allocate(0x2c0);
    if(!memory)return nullptr;
    try{return leaf::Construct_AI_Learning_System_QO(memory,context);}
    catch(...){foundation::Deallocate_Sized(memory,0x2c0);throw;}
}
void* Create_Planning_Product(void* context) {
    void* memory = foundation::Allocate(0x88);
    if(!memory)return nullptr;
    try{return leaf::Construct_AI_Planning_System_CW(memory, context);}
    catch(...){foundation::Deallocate_Sized(memory,0x88);throw;}
}
void* Create_Template_Product(void* context) {
    void* memory = foundation::Allocate(0x58);
    if(!memory)return nullptr;
    try{return leaf::Construct_AI_Template_System_CW(memory,context);}
    catch(...){foundation::Deallocate_Sized(memory,0x58);throw;}
}
REIMPL_REPLACE(0x1405f52b0, Create_Learning_Product);
REIMPL_REPLACE(0x1405f5360, Create_Planning_Product);
REIMPL_REPLACE(0x1405f5390, Create_Template_Product);
}
}

namespace engine::ai {
namespace {
float Perception_Interval() {return 10.0f;}
void* Delete_Space_Secondary(void* secondary,unsigned flags) {
    return Delete_Space_Perception(static_cast<char*>(secondary)-0xd0,flags);
}
REIMPL_REPLACE(0x1404de260,Perception_Interval);
REIMPL_REPLACE(0x1406b9a70,Delete_Space_Secondary);
struct Tactical_Tables {std::array<void*,13> Primary;std::array<void*,3> Secondary;};
const Tactical_Tables& Space_Methods() {
    static const Tactical_Tables tables{
        Table(std::array<std::uintptr_t,13>{0x1406b9a80,0x1404dc410,0x1404e0180,0x1404de260,0x1406b9840,0x1406ba6e0,0x1406ba570,0x1406b99b0,0x1406b9130,0x14017d070,0x14017d070,0x1406b9b60,0x1404df960}),
        Table(std::array<std::uintptr_t,3>{0x1406b9a70,0x1406b96f0,0x14017dc70})};
    return tables;
}
struct Land_Perception {
    Space_Perception Common;
    foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;
};
static_assert(offsetof(Land_Perception,Map)==0xf8 && sizeof(Land_Perception)==0x138);
const Tactical_Tables& Land_Methods() {
    static const Tactical_Tables tables{
        Table(std::array<std::uintptr_t,13>{0x1406b8a60,0x1404dc410,0x1404e4510,0x1404de260,0x1406b9840,0x1406b9350,0x1406b9140,0x1406b99b0,0x1406b9130,0x1406b9040,0x1406b8fd0,0x1406b8b40,0x1406b9580}),
        Table(std::array<std::uintptr_t,3>{0x1406b8a4c,0x1406b96f0,0x14017dc70})};
    return tables;
}
void Install_Tactical_Tables(Space_Perception* p,const Tactical_Tables& tables) {
    *reinterpret_cast<void* const**>(p)=tables.Primary.data();
    p->Listener_Table=const_cast<void**>(tables.Secondary.data());
}
void** Listener_Base_Methods() {
    static SignalListenerClass base;
    return *reinterpret_cast<void***>(&base);
}
}
bool Is_Space_Perception(void* value){
    return value&&*static_cast<void* const**>(value)==Space_Methods().Primary.data();
}
void Install_Space_Perception_Tables(void* value) {
    Install_Tactical_Tables(static_cast<Space_Perception*>(value),Space_Methods());
}
void* Construct_Space_Perception(void* value,void* context) {
    // Resolve both tables before the base starts owning allocated storage.
    (void)Space_Methods();Construct_Perception(value,context);
    auto* p=static_cast<Space_Perception*>(value);Install_Space_Perception_Tables(p);
    p->Chain=nullptr;p->Objects={};return p;
}
void* Construct_Land_Perception(void* value,void* context) {
    const auto& tables=Land_Methods();
    Construct_Perception(value,context);
    auto* p=static_cast<Land_Perception*>(value);
    Install_Tactical_Tables(&p->Common,tables);
    p->Common.Chain=nullptr;
    p->Common.Objects={};
    try {p->Map.Construct();}
    catch(...) {
        if(p->Map.Head)foundation::Deallocate_Sized(p->Map.Head,sizeof(*p->Map.Head));
        Destroy_Perception(value);
        throw;
    }
    return value;
}
static void Destroy_Tactical_Perception(Space_Perception* p,void* land_map) {
    auto* end=p->Objects.Last;
    for(auto* item=p->Objects.First;item!=end;++item)if(*item)(*static_cast<void(***)(void*)>(*item))[1](*item);
    p->Objects.Last=p->Objects.First;
    leaf_ds::AIPerceptionSystemClass_Clear_Entries(p);
    if(land_map)foundation::Destroy_Trivial_Hash_Map32(land_map);
    leaf::Tidy_Reference_Vector_MC(&p->Objects);
    p->Listener_Table=Listener_Base_Methods();
    reinterpret_cast<MultiLinkedListMember*>(&p->Listener_Table)->Unlink_All();
    Destroy_Perception(p);
}
void* Delete_Land_Perception(void* value,unsigned flags) {
    auto* p=static_cast<Land_Perception*>(value);
    Install_Tactical_Tables(&p->Common,Land_Methods());
    Destroy_Tactical_Perception(&p->Common,&p->Map);
    if(flags&1)foundation::Deallocate_Sized(p,sizeof(*p));
    return value;
}
void* Delete_Space_Perception(void* value,unsigned flags) {
    auto* p=static_cast<Space_Perception*>(value);
    Install_Space_Perception_Tables(p);
    Destroy_Tactical_Perception(p,nullptr);
    if(flags&1)foundation::Deallocate_Sized(p,sizeof(*p));
    return value;
}
}
