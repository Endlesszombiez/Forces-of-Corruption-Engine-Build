#include "game/net/nat_utility.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/async_socket.hpp"
#include "game/net/local_addresses.hpp"
#include "game/net/network_statistics.hpp"
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/net/packet_port.hpp"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <stdexcept>
namespace {
template<class Fn>Fn slot(void* p,unsigned i){return reinterpret_cast<Fn>((*static_cast<void***>(p))[i]);}
void release(void* p){if(p)slot<void(*)(void*)>(p,1)(p);}
struct Reference {void* Value=nullptr;~Reference(){release(Value);}};
void destroy(void* h){if(h){leaf::Destroy_Packet_Handler_TJ(h);foundation::Deallocate(h);}}
struct HandlerOwner {void* Value=nullptr;~HandlerOwner(){destroy(Value);}void* take(){auto* p=Value;Value=nullptr;return p;}};
void* construct(){void* p=foundation::Allocate(sizeof(net::PacketReceiverView));try{return leaf::Construct_Packet_Handler_PN(p,net::kPrimaryHandlerName);}catch(...){foundation::Deallocate(p);throw;}}
struct Primary {
    std::mutex Lifecycle;
    net::ConnectionManager Manager;
    void* Handler=nullptr;
    std::atomic<std::uint8_t> Active{0},NatLease{0},ModeInitialized{0};
    bool Standard=false;
    Primary(){
        // Construct dependencies before this singleton registers its destructor.
        // Its worker and manager must die before their pool/registry/budget.
        (void)net::Primary_Packet_Pool();(void)net::Primary_Rate_Budget();
        (void)net::Primary_Network_Statistics();(void)engine::timing::Clock_Elapsed();
        (void)net::Local_Address_Snapshot();(void)engine::threading::Thread_Registry_Snapshot();
    }
    void Shutdown(){
        if(Handler){auto& t=net::Handler_Thread(Handler);if(t.Id==GetCurrentThreadId() && t.Handle!=INVALID_HANDLE_VALUE)throw std::logic_error("Cannot destroy primary network from its worker");engine::threading::Stop(t);}
        Manager.Shutdown();destroy(Handler);Handler=nullptr;Active.store(0,std::memory_order_release);
        net::Primary_Packet_Pool()->Clear();net::Clear_Local_Addresses();
    }
    ~Primary(){Shutdown();}
};
Primary& primary(){static Primary value;return value;}
void install(Primary& p,net::ConnectionManager& staged,HandlerOwner& owned,void* handler,bool standard){
    auto* old=p.Handler;
    if(old && old!=handler)engine::threading::Stop(net::Handler_Thread(old));
    p.Manager.Shutdown();
    // staged has no published peers/listener. Transfer its prepared name and
    // handler directly; nothing allocates after old peer ownership is retired.
    p.Manager.Name=staged.Name;staged.Name=nullptr;
    p.Manager.Handler=handler;p.Manager.Port=staged.Port;staged.Handler=nullptr;
    p.Handler=owned.Value?owned.take():handler;
    p.Standard=standard;
    p.Active.store(1,std::memory_order_release);
    if(old!=handler)destroy(old);
}
}
net::ConnectionManager* net::Primary_Connections(){return &primary().Manager;}
void* net::Primary_Handler(){return primary().Handler;}
int net::Primary_Connection_Count(){return Primary_Connections()->Count();}
std::atomic<std::uint8_t>& net::Primary_Network_Initialized(){return primary().Active;}
std::atomic<std::uint8_t>& net::Network_Mode_Initialized(){return primary().ModeInitialized;}
std::atomic<std::uint8_t>& net::Primary_Nat_Lease(){return primary().NatLease;}
int net::Initialize_Primary_Connections(){(void)primary();return std::atexit(Shutdown_Primary_Network);}
void net::Shutdown_Primary_Network(){auto& p=primary();std::lock_guard guard(p.Lifecycle);p.Shutdown();}
bool net::Configure_Primary_Network(std::uint16_t port,bool privateBind){
    auto& p=primary();std::lock_guard guard(p.Lifecycle);HandlerOwner owned;
    // Resolve before comparing with the live bind so explicit and default
    // requests for the same transport reuse its worker.
    const auto selected=Packet_Port(port);
    const auto host=privateBind?First_Private_Address():0;
    const auto* oldView=static_cast<PacketReceiverView*>(p.Handler);
    const auto* oldSocket=p.Standard && oldView?static_cast<AsyncSocket*>(oldView->Transport):nullptr;
    const bool reuse=oldSocket && oldSocket->Configuration.Address.Port==selected && oldSocket->Configuration.Address.Host==host;
    void* handler=p.Handler;
    if(!reuse){
        owned.Value=construct();handler=owned.Value;
        if(!leaf::Initialize_Packet_Handler_ST(handler,selected,privateBind?1:0)){
            // A wildcard/specific-interface switch at the same port can require
            // releasing our old bind first. Match rebind semantics: retire the
            // old service, then retry; failure leaves a clean inactive service.
            if(!oldSocket || oldSocket->Configuration.Address.Port!=selected)return false;
            p.Shutdown();
            if(!leaf::Initialize_Packet_Handler_ST(handler,selected,privateBind?1:0))return false;
        }
    }
    net::ConnectionManager staged;if(!staged.Initialize(kDefaultNetworkName,handler,selected))return false;
    auto* budget=Primary_Rate_Budget();budget->Configure(0x60000,0x180000);Set_Handler_Budget(handler,budget);
    Refresh_Local_Addresses();Primary_Packet_Pool()->Resize(256,1200);
    install(p,staged,owned,handler,true);return true;
}
bool net::Configure_Primary_Custom(const char* name,void** holder){
    Reference consumed{holder?*holder:nullptr};if(holder)*holder=nullptr;
    if(!name || !consumed.Value)return false;
    auto& p=primary();std::lock_guard guard(p.Lifecycle);HandlerOwner owned{construct()};
    const auto bytes=slot<std::int32_t(*)(void*)>(consumed.Value,4)(consumed.Value);
    if(bytes<kPacketHeaderBytes)throw std::invalid_argument("Custom socket packet capacity too small");
    slot<void(*)(void*)>(consumed.Value,0)(consumed.Value);void* handoff=consumed.Value;
    if(!leaf::Rebind_Packet_Handler_TH(owned.Value,&handoff))return false;
    net::ConnectionManager staged;if(!staged.Initialize(name,owned.Value,static_cast<std::uint16_t>(static_cast<PacketReceiverView*>(owned.Value)->State)))return false;
    auto* budget=Primary_Rate_Budget();budget->Configure(0x60000,0x180000);Set_Handler_Budget(owned.Value,budget);
    Primary_Packet_Pool()->Resize(256,bytes);
    std::fprintf(stderr,"NetworkClass::Init_For_Custom_Socket -- local_name: %s\n",name);
    install(p,staged,owned,owned.Value,false);return true;
}
bool net::Primary_Endpoint_Is_Local(const void* key){
    if(!key)return false;auto& p=primary();std::lock_guard guard(p.Lifecycle);if(!p.Handler)return false;
    const auto& address=*static_cast<const Endpoint*>(key);
    return address.Port==static_cast<std::uint16_t>(static_cast<PacketReceiverView*>(p.Handler)->State) && Is_Local_Host(address.Host);
}
namespace leaf {void Service_Global_Connection_Group_WB(){net::Primary_Connections()->Service();}}
REIMPL_REPLACE(0x140014b10,net::Initialize_Primary_Connections);
REIMPL_REPLACE(0x1407ed1e0,net::Shutdown_Primary_Network);
REIMPL_REPLACE(0x140208970,net::Primary_Endpoint_Is_Local);
REIMPL_REPLACE(0x1402089e0,leaf::Service_Global_Connection_Group_WB);

void net::Shutdown_Primary_Services(){
    const bool active=Primary_Nat_Lease().load()!=0;
    Shutdown_Primary_Network();
    if(active){Primary_Nat_Utility().Release();Primary_Nat_Lease()=0;}
}
