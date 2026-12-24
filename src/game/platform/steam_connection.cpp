#include "game/foundation/singleton_registry.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/platform/steam_sync.hpp"
#include "game/foundation/memory.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/nat_utility.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <new>
#include <stdexcept>
namespace engine::steam {
namespace {
template<class Fn>Fn Method(void* object,unsigned slot){return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);}
using Delete=void*(*)(void*,std::uint32_t);
struct Connection_Table {Delete Destroy;};
struct Holder_Table {std::uintptr_t(*Clear)(void*);Delete Destroy;};
const Connection_Table connection_table{Destroy_Connection};
const Holder_Table holder_table{Clear_Connection_Holder,Destroy_Connection_Holder};
struct Owner {
    Connection_Holder Holder{const_cast<Holder_Table*>(&holder_table),nullptr};
    ~Owner(){Clear_Connection_Holder(&Holder);}
};
Owner& Shared_Owner(){static Owner owner;return owner;}
void Exit_Cleanup(){
    auto& holder=Shared_Connection_Holder();
    if(holder.Instance)Disconnect_Connection(holder.Instance);
    Clear_Connection_Holder(&holder);
}
}
void* Construct_Connection(void* memory){return ::new(memory) Connection{const_cast<Connection_Table*>(&connection_table),nullptr,nullptr};}
void* Destroy_Connection(void* self,std::uint32_t flags){
    auto* object=static_cast<Connection*>(self);object->Table=const_cast<Connection_Table*>(&connection_table);
    if(object->Socket)Method<std::uint32_t(*)(void*)>(object->Socket,1)(object->Socket);
    if(flags&1)foundation::Deallocate_Sized(self,sizeof(Connection));
    return self;
}
std::uintptr_t Clear_Connection_Holder(void* self){
    auto* holder=static_cast<Connection_Holder*>(self);
    if(!holder->Instance)return 0;
    foundation::Remove_Singleton_Holder(holder);
    const auto result=Method<Delete>(holder->Instance,0)(holder->Instance,1);
    holder->Instance=nullptr;return reinterpret_cast<std::uintptr_t>(result);
}
void* Destroy_Connection_Holder(void* self,std::uint32_t flags){
    static_cast<Connection_Holder*>(self)->Table=const_cast<Holder_Table*>(&holder_table);
    if(flags&1)foundation::Deallocate_Sized(self,sizeof(Connection_Holder));
    return self;
}
Connection_Holder& Shared_Connection_Holder(){return Shared_Owner().Holder;}
Connection* Get_Connection(){
    auto& holder=Shared_Connection_Holder();
    if(!holder.Instance)holder.Instance=static_cast<Connection*>(Construct_Connection(foundation::Allocate(sizeof(Connection))));
    return holder.Instance;
}
void Reset_Connection_Holder_Table(){Shared_Connection_Holder().Table=const_cast<Holder_Table*>(&holder_table);}
void Arm_Connection_Exit_Cleanup(){
    // These owners must be alive for disconnect even when setup later throws.
    (void)Shared_Connection_Holder();(void)net::Primary_Connections();
    (void)net::Primary_Nat_Utility();(void)Peer_Synchronization();
    static const bool armed=[](){if(std::atexit(Exit_Cleanup)!=0)throw std::runtime_error("Cannot register Steam connection cleanup");return true;}();
    (void)armed;
}
void Disconnect_Connection(void* self,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9){
    auto* connection=static_cast<Connection*>(self);
    if(connection->Socket){
        Method<void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(connection->Socket,1)(connection->Socket,rdx,r8,r9);
        connection->Socket=nullptr;connection->Implementation=nullptr;
        net::Shutdown_Primary_Services();
    }
}
void Shutdown_Connection(void* self,bool enabled,void(*release_api)()){
    if(!enabled)return;
    Disconnect_Connection(self);release_api();
}
}
namespace leaf {
void* Construct_SteamClass_Object(void* self){return engine::steam::Construct_Connection(self);}
void* SteamClass_Deleting_Destructor_MM(void* self,std::uint32_t flags){return engine::steam::Destroy_Connection(self,flags);}
std::uintptr_t Steam_Singleton_Clear_MG(void* self){return engine::steam::Clear_Connection_Holder(self);}
void Reset_Steam_Singleton_ADB(){engine::steam::Reset_Connection_Holder_Table();}
void Release_Connection_Pair_VW(void* self,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9){engine::steam::Disconnect_Connection(self,rdx,r8,r9);}
}
REIMPL_REPLACE(0x14006a000,leaf::Construct_SteamClass_Object);
REIMPL_REPLACE(0x14006af50,leaf::SteamClass_Deleting_Destructor_MM);
REIMPL_REPLACE(0x140025ac0,leaf::Steam_Singleton_Clear_MG);
REIMPL_REPLACE(0x1407e6580,leaf::Reset_Steam_Singleton_ADB);
REIMPL_REPLACE(0x14006a3f0,leaf::Release_Connection_Pair_VW);
REIMPL_REPLACE(0x140067c80,engine::steam::Get_Connection);
REIMPL_REPLACE(0x140025b00,engine::steam::Destroy_Connection_Holder);
