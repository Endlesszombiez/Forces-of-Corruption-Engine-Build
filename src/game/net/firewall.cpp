#include "game/net/nat_utility.hpp"
#include "game/net/firewall.hpp"
#include "game/foundation/dynamic_array_stage.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <mutex>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace {
template<class T> struct Com {
    T* Value=nullptr;
    ~Com(){if(Value)Value->Release();}
    T** Out(){return &Value;}
    T* operator->()const{return Value;}
    T* Take(){return std::exchange(Value,nullptr);}
};
struct Text {
    const net::FirewallApi& Api; BSTR Value;
    Text(const net::FirewallApi& api,const wchar_t* s):Api(api),Value(api.AllocateString(s)){}
    ~Text(){if(Value)Api.FreeString(Value);}
};
std::wstring module_path(){
    for(DWORD size=MAX_PATH;size<=32768;size=(std::min)(size*2,DWORD{32768})){
        std::wstring value(size,L'\0');
        auto count=GetModuleFileNameW(nullptr,value.data(),size);
        if(!count)return {};
        if(count<size){value.resize(count);return value;}
        if(size==32768)return {};
    }
    return {};
}
NET_FW_IP_PROTOCOL protocol(const std::wstring& name){return name==L"TCP"?NET_FW_IP_PROTOCOL_TCP:NET_FW_IP_PROTOCOL_UDP;}
void release_interfaces(net::FirewallState& s){
    if(s.Profile)s.Profile->Release();s.Profile=nullptr;
    if(s.Policy)s.Policy->Release();s.Policy=nullptr;
    if(s.Manager)s.Manager->Release();s.Manager=nullptr;
}
struct InterfaceRelease {net::FirewallState& State;~InterfaceRelease(){release_interfaces(State);}};
// Both arrays and every string are prepared before any externally visible Add.
struct PortStage {
    foundation::DynamicArrayStage<std::uint32_t> Ports;
    foundation::DynamicArrayStage<std::wstring> Protocols;
    void Prepare(const net::FirewallState& s,std::uint16_t port,const std::wstring& text){
        if(s.Ports.ActiveCount!=s.Protocols.ActiveCount)throw std::logic_error("Mismatched firewall port tracking");
        const auto count=static_cast<std::uint32_t>(s.Ports.ActiveCount);
        if(count>=static_cast<unsigned>((std::numeric_limits<int>::max)()>>1))throw std::length_error("Firewall port capacity");
        Ports.Prepare(s.Ports,count+1);Protocols.Prepare(s.Protocols,count+1);
        Ports.Storage.Vector[count]=port;Protocols.Storage.Vector[count]=text;
        Ports.Storage.ActiveCount=Protocols.Storage.ActiveCount=static_cast<int>(count+1);
    }
    void Commit(net::FirewallState& s)noexcept{Ports.Commit(s.Ports);Protocols.Commit(s.Protocols);}
};
void erase(net::FirewallState& s,int index)noexcept{
    for(int i=index;i+1<s.Ports.ActiveCount;++i){s.Ports.Vector[i]=s.Ports.Vector[i+1];s.Protocols.Vector[i].swap(s.Protocols.Vector[i+1]);}
    --s.Ports.ActiveCount;--s.Protocols.ActiveCount;
    std::wstring{}.swap(s.Protocols.Vector[s.Protocols.ActiveCount]);
}
bool remove_port(net::FirewallState& s,std::uint16_t port,const std::wstring& text){
    if(!s.Profile)return false;
    Com<INetFwOpenPorts> ports;
    if(FAILED(s.Profile->get_GloballyOpenPorts(ports.Out())) || !ports.Value)return false;
    const auto result=ports->Remove(port,protocol(text));
    return SUCCEEDED(result) || result==HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
}
}
const net::FirewallApi& net::System_Firewall_Api(){
    static const FirewallApi api{CoCreateInstance,SysAllocString,SysFreeString,module_path};return api;
}
namespace {
struct FriendlyName {std::mutex Lock;std::wstring Value=L"Petroglyph";};
FriendlyName& friendly_name(){static FriendlyName name;return name;}
}
std::wstring net::Network_Friendly_Name(){auto& name=friendly_name();std::lock_guard guard(name.Lock);return name.Value;}
void net::Set_Network_Friendly_Name(std::wstring value){auto& name=friendly_name();std::lock_guard guard(name.Lock);name.Value.swap(value);}

bool net::Register_Firewall_Application(void* self,const FirewallApi& api){
    auto& s=*static_cast<FirewallState*>(self);
    if(s.Registered)return true;
    if(!s.Profile)return false;
    const auto path=api.ModulePath();if(path.empty())return false;
    Text filename(api,path.c_str()),name(api,Network_Friendly_Name().c_str());
    if(!filename.Value || !name.Value)return false;
    Com<INetFwAuthorizedApplications> apps;Com<INetFwAuthorizedApplication> app;
    if(FAILED(s.Profile->get_AuthorizedApplications(apps.Out())) || !apps.Value)return false;
    if(FAILED(api.Create(__uuidof(NetFwAuthorizedApplication),nullptr,CLSCTX_INPROC_SERVER,
                        __uuidof(INetFwAuthorizedApplication),reinterpret_cast<void**>(app.Out()))) || !app.Value)return false;
    if(FAILED(app->put_ProcessImageFileName(filename.Value)) || FAILED(app->put_Name(name.Value)) || FAILED(app->put_Enabled(VARIANT_TRUE)) ||
       FAILED(apps->Add(app.Value)))return false;
    s.Registered=1;return true;
}
namespace {
bool acquire_firewall(void* self,const net::FirewallApi& api,bool registerApplication){
    auto& s=*static_cast<net::FirewallState*>(self);
    if(s.Manager && s.Policy && s.Profile)return !registerApplication || net::Register_Firewall_Application(self,api);
    // Stage all interface acquisition; no partially initialized fields survive.
    Com<INetFwMgr> manager;Com<INetFwPolicy> policy;Com<INetFwProfile> profile;
    if(FAILED(api.Create(__uuidof(NetFwMgr),nullptr,CLSCTX_INPROC_SERVER,__uuidof(INetFwMgr),reinterpret_cast<void**>(manager.Out()))) || !manager.Value)return false;
    if(FAILED(manager->get_LocalPolicy(policy.Out())) || !policy.Value ||
       FAILED(policy->get_CurrentProfile(profile.Out())) || !profile.Value)return false;
    auto* prior=s.Profile;s.Profile=profile.Value;
    bool registered;
    try {registered=!registerApplication || net::Register_Firewall_Application(self,api);}catch(...){s.Profile=prior;throw;}
    s.Profile=prior;
    if(!registered)return false;
    release_interfaces(s);
    s.Manager=manager.Take();s.Policy=policy.Take();s.Profile=profile.Take();return true;
}
}
bool net::Initialize_Firewall(void* self,const FirewallApi& api){return acquire_firewall(self,api,true);}
bool net::Remove_Firewall_Application(void* self,const FirewallApi& api){
    auto& s=*static_cast<FirewallState*>(self);if(!s.Registered)return true;
    if(!s.Profile && !acquire_firewall(self,api,false))return false;
    const auto path=api.ModulePath();if(path.empty())return false;
    Text filename(api,path.c_str());if(!filename.Value)return false;
    Com<INetFwAuthorizedApplications> apps;
    if(FAILED(s.Profile->get_AuthorizedApplications(apps.Out())) || !apps.Value)return false;
    const auto result=apps->Remove(filename.Value);
    if(FAILED(result) && result!=HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND))return false;
    s.Registered=0;return true;
}
bool net::Open_Firewall_Port(void* self,std::uint16_t port,const std::wstring& text,const FirewallApi& api){
    auto& s=*static_cast<FirewallState*>(self);
    for(int i=0;i<s.Ports.ActiveCount;++i)if(s.Ports.Vector[i]==port && s.Protocols.Vector[i]==text)return true;
    PortStage stage;stage.Prepare(s,port,text);
    if(!Initialize_Firewall(self,api))return false;
    Com<INetFwOpenPorts> ports;Com<INetFwOpenPort> object;
    if(FAILED(s.Profile->get_GloballyOpenPorts(ports.Out())) || !ports.Value)return false;
    if(FAILED(api.Create(__uuidof(NetFwOpenPort),nullptr,CLSCTX_INPROC_SERVER,__uuidof(INetFwOpenPort),reinterpret_cast<void**>(object.Out()))) || !object.Value)return false;
    Text name(api,Network_Friendly_Name().c_str());if(!name.Value)return false;
    if(FAILED(object->put_Port(port)) || FAILED(object->put_Protocol(protocol(text))) || FAILED(object->put_Name(name.Value)) || FAILED(object->put_Enabled(VARIANT_TRUE)) ||
       FAILED(ports->Add(object.Value)))return false;
    stage.Commit(s);return true;
}
bool net::Close_Firewall_Port(void* self,std::uint16_t port,const std::wstring& text,const FirewallApi& api){
    auto& s=*static_cast<FirewallState*>(self);
    if(!s.Profile && !acquire_firewall(self,api,false))return false;
    if(!remove_port(s,port,text))return false;
    const auto wireProtocol=protocol(text);
    // Remove all equivalent wire protocols: recovered non-TCP names map to UDP.
    for(int i=0;i<s.Ports.ActiveCount;)if(s.Ports.Vector[i]==port && protocol(s.Protocols.Vector[i])==wireProtocol)erase(s,i);else ++i;
    return true;
}
bool net::Close_Firewall_Ports(void* self,bool removeApplication,const FirewallApi& api){
    auto& s=*static_cast<FirewallState*>(self);bool success=true;
    if((s.Ports.ActiveCount || (removeApplication && s.Registered)) && !s.Profile && !acquire_firewall(self,api,false))return false;
    InterfaceRelease release{s};
    for(int i=0;i<s.Ports.ActiveCount;){
        if(remove_port(s,static_cast<std::uint16_t>(s.Ports.Vector[i]),s.Protocols.Vector[i]))erase(s,i);
        else {success=false;++i;}
    }
    if(removeApplication && !Remove_Firewall_Application(self,api))success=false;
    if(!success)return false;
    foundation::Clear_Dynamic_Array(s.Ports);foundation::Clear_Dynamic_Array(s.Protocols);return true;
}

namespace leaf {
void Initialize_Firewall_TY(void* self){static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::InitializeFirewall);}
bool Ensure_Object_50_And_Test(void* self){return static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::InitializeFirewall);}
std::uint8_t Register_Firewall_Application_TP(void* self){return static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::RegisterApplication)?1:0;}
bool Authorize_Executable_Firewall_TI(void* self){return static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::RemoveApplication);}
bool Open_Firewall_Port_UL(void* self,std::uint16_t port,const void* text){return static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::OpenFirewall,port,*static_cast<const std::wstring*>(text));}
bool Close_Firewall_Port_SO(void* self,std::uint16_t port,const void* text){return static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::CloseFirewall,port,*static_cast<const std::wstring*>(text));}
void Close_Firewall_Ports_TS(void* self,std::uint8_t removeApplication){static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::CloseFirewallPorts,0,L"",removeApplication!=0);}
void Destroy_Wide_Thread_Name_ADC(){net::Primary_Nat_Utility().Shutdown();net::Set_Network_Friendly_Name({});}
}
namespace net {void Initialize_Network_Friendly_Name(){Set_Network_Friendly_Name(L"Petroglyph");}}
REIMPL_REPLACE(0x140223a60,leaf::Initialize_Firewall_TY);
REIMPL_REPLACE(0x140223940,leaf::Ensure_Object_50_And_Test);
REIMPL_REPLACE(0x140224500,leaf::Register_Firewall_Application_TP);
REIMPL_REPLACE(0x1402247c0,leaf::Authorize_Executable_Firewall_TI);
REIMPL_REPLACE(0x1402234e0,leaf::Open_Firewall_Port_UL);
REIMPL_REPLACE(0x1402237f0,leaf::Close_Firewall_Port_SO);
REIMPL_REPLACE(0x140223b60,leaf::Close_Firewall_Ports_TS);
REIMPL_REPLACE(0x1407eda50,leaf::Destroy_Wide_Thread_Name_ADC);
REIMPL_REPLACE(0x140014ea0,net::Initialize_Network_Friendly_Name);
