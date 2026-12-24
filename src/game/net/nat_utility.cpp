#include "game/net/nat_utility.hpp"
#include "game/net/upnp_discovery_windows.hpp"
#include "game/net/firewall.hpp"
#include "game/net/nat_mapping.hpp"
#include "game/foundation/dynamic_array_stage.hpp"
#include "core/hook.hpp"
#include <condition_variable>
#include <deque>
#include <future>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <utility>

namespace {
long initialize_apartment(){return CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);}
void uninitialize_apartment(){CoUninitialize();}
struct StreamRelease {void operator()(IStream* p)const{if(p){CoReleaseMarshalData(p);p->Release();}}};
using Stream=std::unique_ptr<IStream,StreamRelease>;
bool device_result(std::future<bool> result){
    // Preserve a caller's quit request while COM finishes using its device.
    struct Quit {bool Seen=false;int Code=0;~Quit(){if(Seen)PostQuitMessage(Code);}} quit;
    while(result.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready){
        MsgWaitForMultipleObjectsEx(0,nullptr,10,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        MSG message;while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message==WM_QUIT){quit.Seen=true;quit.Code=static_cast<int>(message.wParam);}else{TranslateMessage(&message);DispatchMessageW(&message);}}
    }
    return result.get();
}
}
struct net::NatUtility::Impl {
    struct Request {
        NatOperation Operation;std::uint16_t Port;std::wstring Text;bool Flag;
        std::shared_ptr<std::promise<bool>> Reply;
        Stream Device;
    };
    NatUtilityApi Api;
    NatMappingState Mapping{};
    FirewallState Firewall{};
    UpnpDiscoveryState Discovery{};
    mutable std::mutex Lock;
    std::mutex Lifetime;
    std::condition_variable Ready;
    std::deque<Request> Queue;
    std::thread Worker;
    HANDLE Wake=nullptr;
    NatSnapshot Published;
    bool Started=false,Stopping=false,Active=false;
    std::uint64_t Leases=0;
    explicit Impl(const NatUtilityApi& api):Api(api){
        if(!Api.Firewall)Api.Firewall=&System_Firewall_Api();
        if(!Api.Mapping)Api.Mapping=&System_Nat_Mapping_Api();
        if(!Api.Discovery)Api.Discovery=&System_Upnp_Discovery_Api();
        if(!Api.InitializeApartment)Api.InitializeApartment=initialize_apartment;
        if(!Api.UninitializeApartment)Api.UninitializeApartment=uninitialize_apartment;
        Wake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
        if(!Wake)throw std::system_error(GetLastError(),std::system_category(),"NAT wake event");
    }
    ~Impl(){
        Stop(true);
        foundation::Clear_Dynamic_Array(Mapping.Mappings);
        foundation::Clear_Dynamic_Array(Mapping.Ports);foundation::Clear_Dynamic_Array(Mapping.Protocols);
        foundation::Clear_Dynamic_Array(Firewall.Ports);foundation::Clear_Dynamic_Array(Firewall.Protocols);
        Clear_Upnp_Devices(&Discovery);CloseHandle(Wake);
    }
    // Caller holds Lifetime, preventing a submit from racing final join.
    void Start(){
        if(Worker.joinable())return;
        {std::lock_guard guard(Lock);Started=false;Stopping=false;}
        Worker=std::thread([this]{Run();});
        std::unique_lock guard(Lock);Ready.wait(guard,[this]{return Started;});
        if(FAILED(Published.ApartmentResult)){
            guard.unlock();Worker.join();
            throw std::runtime_error("NAT COM apartment initialization failed");
        }
    }
    void PublishCounts(){
        Published.FirewallAvailable=Firewall.Manager!=nullptr;
        Published.PendingMappings=Mapping.Ports.ActiveCount;
        Published.PendingFirewallPorts=Firewall.Ports.ActiveCount;
    }
    bool Dispatch(Request& r){
        switch(r.Operation){
        case NatOperation::Discover:{
            const bool ok=Discover_Upnp_Gateways(&Discovery,*Api.Discovery);
            std::vector<GatewayDevice> snapshot;
            if(ok && Discovery.Devices.ActiveCount)snapshot.assign(Discovery.Devices.Vector,Discovery.Devices.Vector+Discovery.Devices.ActiveCount);
            std::lock_guard guard(Lock);
            if(ok)Published.Devices.swap(snapshot);
            Published.DiscoveryCompleted=ok;return ok;
        }
        case NatOperation::OpenMapping:return Open_Nat_Mapping(&Mapping,r.Port,r.Text,r.Flag,*Api.Mapping);
        case NatOperation::RemoveMapping:return Remove_Nat_Mapping(&Mapping,r.Port,r.Text,*Api.Mapping);
        case NatOperation::InitializeFirewall:return Initialize_Firewall(&Firewall,*Api.Firewall);
        case NatOperation::RegisterApplication:
            return Initialize_Firewall(&Firewall,*Api.Firewall) && Register_Firewall_Application(&Firewall,*Api.Firewall);
        case NatOperation::RemoveApplication:return Remove_Firewall_Application(&Firewall,*Api.Firewall);
        case NatOperation::OpenFirewall:return Open_Firewall_Port(&Firewall,r.Port,r.Text,*Api.Firewall);
        case NatOperation::CloseFirewall:return Close_Firewall_Port(&Firewall,r.Port,r.Text,*Api.Firewall);
        case NatOperation::CloseFirewallPorts:return Close_Firewall_Ports(&Firewall,r.Flag,*Api.Firewall);
        case NatOperation::ReadServices:case NatOperation::ReadChildren:{
            IUPnPDevice* device=nullptr;
            auto* stream=r.Device.release();
            const auto hr=CoGetInterfaceAndReleaseStream(stream,__uuidof(IUPnPDevice),reinterpret_cast<void**>(&device));
            if(FAILED(hr) || !device)return false;
            struct Release {IUPnPDevice* P;~Release(){P->Release();}} release{device};
            const bool ok=r.Operation==NatOperation::ReadChildren?Read_Upnp_Children(&Discovery,device,*Api.Discovery):Read_Upnp_Services(&Discovery,device,*Api.Discovery);
            if(ok){
                std::vector<GatewayDevice> snapshot;
                if(Discovery.Devices.ActiveCount)snapshot.assign(Discovery.Devices.Vector,Discovery.Devices.Vector+Discovery.Devices.ActiveCount);
                std::lock_guard guard(Lock);Published.Devices.swap(snapshot);
            }
            return ok;
        }
        case NatOperation::Barrier:return true;
        }
        throw std::invalid_argument("Unknown NAT operation");
    }
    void Run(){
        const auto initialized=Api.InitializeApartment();
        {std::lock_guard guard(Lock);Published.ApartmentResult=initialized;Started=true;}Ready.notify_all();
        if(FAILED(initialized))return;
        for(;;){
            Request request{NatOperation::Barrier,0,{},false,{},{}};bool have=false;
            {
                std::lock_guard guard(Lock);
                if(!Queue.empty()){request=std::move(Queue.front());Queue.pop_front();Active=true;have=true;}
                else if(Stopping)break;
            }
            if(have){
                bool success=false;std::exception_ptr error;
                try{success=Dispatch(request);}catch(...){error=std::current_exception();}
                {
                    std::lock_guard guard(Lock);if(request.Operation!=NatOperation::Barrier)Published.LastTaskSucceeded=success;
                    if(request.Operation==NatOperation::Discover && !success)Published.DiscoveryCompleted=false;
                    ++Published.Completed;Active=false;Published.Busy=!Queue.empty();PublishCounts();
                }
                if(request.Reply){if(error)request.Reply->set_exception(error);else request.Reply->set_value(success);}
                continue;
            }
            // An STA must dispatch incoming COM/window messages while idle.
            const auto result=MsgWaitForMultipleObjectsEx(1,&Wake,INFINITE,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
            if(result==WAIT_OBJECT_0+1){MSG message;while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){TranslateMessage(&message);DispatchMessageW(&message);}}
        }
        // Cleanup is independent: a mapping failure cannot skip firewall release.
        bool mappings=false,firewall=false;
        try{mappings=Close_Nat_Mappings(&Mapping,*Api.Mapping);}catch(...){}
        try{firewall=Close_Firewall_Ports(&Firewall,false,*Api.Firewall);}catch(...){}
        {std::lock_guard guard(Lock);Published.CleanupSucceeded=mappings && firewall;Published.Busy=false;PublishCounts();}
        Api.UninitializeApartment();
    }
    std::future<bool> Submit(Request request){
        auto reply=request.Reply;std::future<bool> result;
        if(reply)result=reply->get_future();
        std::lock_guard life(Lifetime);Start();
        {std::lock_guard guard(Lock);Queue.push_back(std::move(request));++Published.Submitted;Published.Busy=true;}
        SetEvent(Wake);return result;
    }
    bool Stop(bool force){
        std::lock_guard life(Lifetime);
        if(!force && Leases>1){--Leases;std::lock_guard guard(Lock);Published.Leases=Leases;return true;}
        Leases=0;
        {std::lock_guard guard(Lock);Published.Leases=0;Stopping=true;}
        if(Worker.joinable()){SetEvent(Wake);Worker.join();}
        std::lock_guard guard(Lock);return Published.CleanupSucceeded;
    }
};
net::NatUtility::NatUtility(const NatUtilityApi& api):State(std::make_unique<Impl>(api)){}
net::NatUtility::~NatUtility()=default;
void net::NatUtility::Acquire(){
    std::lock_guard life(State->Lifetime);State->Start();++State->Leases;
    std::lock_guard guard(State->Lock);State->Published.Leases=State->Leases;
}
bool net::NatUtility::Release(){return State->Stop(false);}
bool net::NatUtility::Shutdown(){return State->Stop(true);}
bool net::NatUtility::Execute(NatOperation operation,std::uint16_t port,const std::wstring& text,bool flag){
    return State->Submit({operation,port,text,flag,std::make_shared<std::promise<bool>>(),{}}).get();
}
void net::NatUtility::Enqueue(std::uint32_t kind,std::uint16_t port,const std::wstring& text){
    NatOperation operation;
    switch(kind){case 1:operation=NatOperation::Discover;break;case 2:operation=NatOperation::OpenMapping;break;case 3:operation=NatOperation::RemoveMapping;break;default:throw std::invalid_argument("Unknown NAT request kind");}
    State->Submit({operation,port,text,false,{},{}});
}
void net::NatUtility::WaitIdle(){Execute(NatOperation::Barrier);}
net::NatSnapshot net::NatUtility::Snapshot()const{std::lock_guard guard(State->Lock);return State->Published;}
bool net::NatUtility::ReadDevice(IUPnPDevice* device,bool children){
    if(!device)return false;
    IStream* stream=nullptr;
    if(FAILED(CoMarshalInterThreadInterfaceInStream(__uuidof(IUPnPDevice),device,&stream)))return false;
    Stream owned(stream);
    return device_result(State->Submit({children?NatOperation::ReadChildren:NatOperation::ReadServices,0,{},false,std::make_shared<std::promise<bool>>(),std::move(owned)}));
}
net::NatUtility& net::Primary_Nat_Utility(){static NatUtility utility;return utility;}
namespace leaf {
void Queue_NAT_Reset(void* self){static_cast<net::NatUtility*>(self)->Enqueue(1,0,L"");}
bool Queue_NAT_Kind_Two_UX(void* self,std::uint16_t port,void* text){static_cast<net::NatUtility*>(self)->Enqueue(2,port,*static_cast<const std::wstring*>(text));return true;}
bool Queue_NAT_Type3_UY(void* self,std::uint16_t port,void* text){static_cast<net::NatUtility*>(self)->Enqueue(3,port,*static_cast<const std::wstring*>(text));return true;}
void* NATUtilsClass_Construct_MB(void* self){return new(self)net::NatUtility();}
void Init_COM_Ref_Object(void* self){static_cast<net::NatUtility*>(self)->Acquire();}
void Shutdown_Nat_Utility_UA(void* self){static_cast<net::NatUtility*>(self)->Release();}
void Queue_NAT_Request_US(void* self,std::uint32_t kind,std::uint32_t port,void* text){static_cast<net::NatUtility*>(self)->Enqueue(kind,static_cast<std::uint16_t>(port),*static_cast<const std::wstring*>(text));}
void Process_UPnP_Queue_ACW(){net::Primary_Nat_Utility().WaitIdle();}
void Destroy_Thread_Registry_Globals_ADD(){net::Primary_Nat_Utility().Shutdown();}
std::int32_t Initialize_NAT_State_NM(){net::Primary_Nat_Utility();return 0;}
}
REIMPL_REPLACE(0x140223000,leaf::NATUtilsClass_Construct_MB);
REIMPL_REPLACE(0x140223140,leaf::Init_COM_Ref_Object);
REIMPL_REPLACE(0x1402231b0,leaf::Shutdown_Nat_Utility_UA);
REIMPL_REPLACE(0x140225bf0,leaf::Queue_NAT_Request_US);
REIMPL_REPLACE(0x140225eb0,leaf::Process_UPnP_Queue_ACW);
REIMPL_REPLACE(0x1407edac0,leaf::Destroy_Thread_Registry_Globals_ADD);
REIMPL_REPLACE(0x140014ed0,leaf::Initialize_NAT_State_NM);
REIMPL_REPLACE(0x1402239c0,leaf::Queue_NAT_Reset);
REIMPL_REPLACE(0x140223480,leaf::Queue_NAT_Kind_Two_UX);
REIMPL_REPLACE(0x1402234b0,leaf::Queue_NAT_Type3_UY);
