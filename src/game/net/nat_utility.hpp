#pragma once
#include "game/net/upnp_discovery.hpp"
#include <memory>
#include <vector>
struct IStream;
namespace net {
struct FirewallApi;
struct NatMappingApi;
// Supplied immutable provider objects must outlive the utility and its worker.
struct NatUtilityApi {
    const FirewallApi* Firewall=nullptr;
    const NatMappingApi* Mapping=nullptr;
    const UpnpDiscoveryApi* Discovery=nullptr;
    // Null uses real Windows STA initialization/uninitialization. Custom
    // providers must preserve successful-init/one-uninitialize semantics.
    long (*InitializeApartment)()=nullptr;
    void (*UninitializeApartment)()=nullptr;
};
enum class NatOperation {
    Discover,OpenMapping,RemoveMapping,InitializeFirewall,RegisterApplication,
    RemoveApplication,OpenFirewall,CloseFirewall,CloseFirewallPorts,Barrier,
    ReadServices,ReadChildren
};
struct NatSnapshot {
    std::vector<GatewayDevice> Devices;
    bool FirewallAvailable=false,Busy=false,DiscoveryCompleted=false,LastTaskSucceeded=true,CleanupSucceeded=true;
    long ApartmentResult=0;
    std::uint64_t Submitted=0,Completed=0,Leases=0;
    std::uint32_t PendingMappings=0,PendingFirewallPorts=0;
};
// Owns state, request records and a dedicated Windows COM apartment. All COM
// creation, use and release occurs on that thread. Synchronous operations wait
// for their own result; queue submission copies all request data before publish.
class NatUtility {
    struct Impl;
    std::unique_ptr<Impl> State;
public:
    explicit NatUtility(const NatUtilityApi& = {});
    ~NatUtility();
    NatUtility(const NatUtility&)=delete;
    NatUtility& operator=(const NatUtility&)=delete;
    void Acquire();
    bool Release();
    bool Shutdown();
    bool Execute(NatOperation,std::uint16_t port=0,const std::wstring& text=L"",bool flag=false);
    void Enqueue(std::uint32_t kind,std::uint16_t port,const std::wstring& text);
    void WaitIdle();
    NatSnapshot Snapshot()const;
    bool ReadDevice(IUPnPDevice*,bool children);
};
NatUtility& Primary_Nat_Utility();
}
