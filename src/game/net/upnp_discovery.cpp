#include "game/net/nat_utility.hpp"
#include "game/net/upnp_discovery_windows.hpp"
#include "game/foundation/dynamic_array_stage.hpp"
#include "core/hook.hpp"
#include <cwchar>
#include <limits>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {
constexpr wchar_t kGatewayType[]=L"urn:schemas-upnp-org:device:InternetGatewayDevice:1";
constexpr wchar_t kCommonType[]=L"urn:schemas-upnp-org:service:WANCommonInterfaceConfig:1";
constexpr wchar_t kConnectionType[]=L"urn:schemas-upnp-org:service:WANIPConnection:1";
constexpr HRESULT kQueryPending=static_cast<HRESULT>(0x80040212u);
template<class T> struct Com {
    T* Value=nullptr;
    Com()=default;
    Com(const Com&)=delete;
    Com& operator=(const Com&)=delete;
    Com(Com&& other)noexcept:Value(std::exchange(other.Value,nullptr)){}
    Com& operator=(Com&& other)noexcept{if(this!=&other){if(Value)Value->Release();Value=std::exchange(other.Value,nullptr);}return *this;}
    ~Com(){if(Value)Value->Release();}
    T* operator->()const{return Value;}
    T** Out(){return &Value;}
};
struct Text {
    const net::UpnpDiscoveryApi& Api;BSTR Value=nullptr;
    explicit Text(const net::UpnpDiscoveryApi& api):Api(api){}
    Text(const net::UpnpDiscoveryApi& api,const wchar_t* value):Api(api),Value(api.AllocateString(value)){if(!Value)throw std::bad_alloc();}
    ~Text(){if(Value)Api.FreeString(Value);}
};
struct Variant {
    const net::UpnpDiscoveryApi& Api;VARIANT Value{};
    explicit Variant(const net::UpnpDiscoveryApi& api):Api(api){}
    ~Variant(){Api.ClearVariant(&Value);}
    IUnknown* Object()const{
        if(Value.vt==VT_UNKNOWN)return Value.punkVal;
        if(Value.vt==VT_DISPATCH)return Value.pdispVal;
        return nullptr;
    }
};
template<class Collection,class Consumer> bool enumerate(Collection* list,const net::UpnpDiscoveryApi& api,Consumer consume){
    if(!list)return false;
    Com<IUnknown> unknown;Com<IEnumVARIANT> iterator;
    if(FAILED(list->get__NewEnum(unknown.Out())) || !unknown.Value)return false;
    if(FAILED(unknown->QueryInterface(__uuidof(IEnumVARIANT),reinterpret_cast<void**>(iterator.Out()))) || !iterator.Value)return false;
    if(FAILED(iterator->Reset()))return false;
    for(;;){
        Variant value(api);ULONG fetched=0;const auto result=iterator->Next(1,&value.Value,&fetched);
        if(result==S_FALSE)return fetched==0;
        if(result!=S_OK || fetched!=1)return false;
        if(auto* object=value.Object();object && !consume(object))return false;
    }
}
template<class Consumer> void query(IUPnPService* service,const wchar_t* property,const net::UpnpDiscoveryApi& api,Consumer consume){
    Text name(api,property);
    for(int attempt=0;attempt<10;++attempt){
        Variant value(api);const auto result=service->QueryStateVariable(name.Value,&value.Value);
        if(SUCCEEDED(result)){consume(value.Value);return;}
        if(result==E_OUTOFMEMORY)throw std::bad_alloc();
        if(result!=kQueryPending || attempt==9)return;
        // Clear the failed attempt's value before sleeping or asking again.
        api.ClearVariant(&value.Value);value.Value={};api.Wait(100);
    }
}
bool services(net::GatewayDevice& record,IUPnPDevice* device,const net::UpnpDiscoveryApi& api){
    Com<IUPnPServices> list;
    if(FAILED(device->get_Services(list.Out())))return false;
    if(!list.Value)return true;
    return enumerate(list.Value,api,[&](IUnknown* object){
        Com<IUPnPService> service;
        const auto status=object->QueryInterface(__uuidof(IUPnPService),reinterpret_cast<void**>(service.Out()));
        if(FAILED(status))return status==E_NOINTERFACE;if(!service.Value)return false;
        Text type(api);if(FAILED(service->get_ServiceTypeIdentifier(&type.Value)) || !type.Value)return true;
        const auto text=[&](const wchar_t* property,std::wstring& output){
            query(service.Value,property,api,[&](const VARIANT& value){if(value.vt==VT_BSTR && value.bstrVal)output.assign(value.bstrVal,SysStringLen(value.bstrVal));});
        };
        const auto number=[&](const wchar_t* property,std::uint32_t& output){
            query(service.Value,property,api,[&](const VARIANT& value){
                if(value.vt==VT_UI4)output=value.ulVal;
                else if(value.vt==VT_I4 && value.lVal>=0)output=static_cast<std::uint32_t>(value.lVal);
            });
        };
        const auto flag=[&](const wchar_t* property,std::uint8_t& output){
            query(service.Value,property,api,[&](const VARIANT& value){if(value.vt==VT_BOOL)output=value.boolVal!=VARIANT_FALSE;});
        };
        if(_wcsicmp(type.Value,kCommonType)==0){
            text(L"WANAccessType",record.Access);text(L"PhysicalLinkStatus",record.Link);
            number(L"Layer1UpstreamMaxBitrate",record.Upstream);number(L"Layer1DownstreamMaxBitrate",record.Downstream);
        }
        if(_wcsicmp(type.Value,kConnectionType)==0){
            text(L"ConnectionType",record.Text[8]);text(L"ConnectionStatus",record.Text[9]);
            text(L"ExternalIPAddress",record.Text[10]);text(L"RemoteHost",record.Text[11]);
            flag(L"NATEnabled",record.Nat);flag(L"PortMappingEnabled",record.Mapping);
        }
        return true;
    });
}
bool tree(net::GatewayDevice& record,IUPnPDevice* device,bool includeRoot,const net::UpnpDiscoveryApi& api){
    std::vector<Com<IUPnPDevice>> pending;std::vector<Com<IUnknown>> identities;
    std::unordered_set<IUnknown*> visited;
    Com<IUPnPDevice> root;root.Value=device;device->AddRef();pending.push_back(std::move(root));
    bool first=true;
    while(!pending.empty()){
        auto node=std::move(pending.back());pending.pop_back();Com<IUnknown> identity;
        if(FAILED(node->QueryInterface(__uuidof(IUnknown),reinterpret_cast<void**>(identity.Out()))) || !identity.Value)return false;
        // Keep identities alive until traversal ends so an address cannot be
        // recycled and mistaken for a previously visited device. Shared/cyclic
        // provider graphs are visited once without recursion or stack growth.
        if(!visited.insert(identity.Value).second)continue;
        identities.push_back(std::move(identity));
        if((!first || includeRoot) && !services(record,node.Value,api))return false;first=false;
        VARIANT_BOOL hasChildren=VARIANT_FALSE;
        if(FAILED(node->get_HasChildren(&hasChildren)))return false;
        if(hasChildren==VARIANT_FALSE)continue;
        Com<IUPnPDevices> children;
        if(FAILED(node->get_Children(children.Out())) || !children.Value)return false;
        std::vector<Com<IUPnPDevice>> ordered;
        if(!enumerate(children.Value,api,[&](IUnknown* object){
            Com<IUPnPDevice> child;
            const auto status=object->QueryInterface(__uuidof(IUPnPDevice),reinterpret_cast<void**>(child.Out()));
            if(FAILED(status))return status==E_NOINTERFACE;if(!child.Value)return false;
            ordered.push_back(std::move(child));return true;
        }))return false;
        for(auto i=ordered.rbegin();i!=ordered.rend();++i)pending.push_back(std::move(*i));
    }
    return true;
}
void device_properties(net::GatewayDevice& record,IUPnPDevice* device,const net::UpnpDiscoveryApi& api){
    using Getter=HRESULT (STDMETHODCALLTYPE IUPnPDevice::*)(BSTR*);
    static constexpr Getter getters[]={&IUPnPDevice::get_FriendlyName,&IUPnPDevice::get_ManufacturerName,
        &IUPnPDevice::get_ModelName,&IUPnPDevice::get_ModelNumber,&IUPnPDevice::get_Description,
        &IUPnPDevice::get_SerialNumber,&IUPnPDevice::get_UniqueDeviceName,&IUPnPDevice::get_Type};
    for(std::size_t i=0;i<8;++i){Text text(api);if(SUCCEEDED((device->*getters[i])(&text.Value)) && text.Value)record.Text[i].assign(text.Value,SysStringLen(text.Value));}
}
net::GatewayDevice* selected(void* self){
    auto& state=*static_cast<net::UpnpDiscoveryState*>(self);
    if(state.CurrentIndex<0 || state.CurrentIndex>=state.Devices.ActiveCount || !state.Devices.Vector)return nullptr;
    return &state.Devices.Vector[state.CurrentIndex];
}
}
void net::GatewayDevice::Swap(GatewayDevice& other)noexcept{
    for(unsigned i=0;i<12;++i)Text[i].swap(other.Text[i]);Access.swap(other.Access);Link.swap(other.Link);
    std::swap(Nat,other.Nat);std::swap(Mapping,other.Mapping);std::swap(Upstream,other.Upstream);std::swap(Downstream,other.Downstream);
}
const net::UpnpDiscoveryApi& net::System_Upnp_Discovery_Api(){
    static const UpnpDiscoveryApi api{CoCreateInstance,SysAllocString,SysFreeString,VariantClear,Sleep};return api;
}
bool net::Discover_Upnp_Gateways(void* self,const UpnpDiscoveryApi& api){
    auto& state=*static_cast<UpnpDiscoveryState*>(self);state.Completed=0;
    Com<IUPnPDeviceFinder> finder;
    if(FAILED(api.Create(__uuidof(UPnPDeviceFinder),nullptr,CLSCTX_INPROC_SERVER,__uuidof(IUPnPDeviceFinder),reinterpret_cast<void**>(finder.Out()))) || !finder.Value)return false;
    Text type(api,kGatewayType);Com<IUPnPDevices> devices;
    if(FAILED(finder->FindByType(type.Value,0,devices.Out())) || !devices.Value)return false;
    std::vector<GatewayDevice> result;
    if(!enumerate(devices.Value,api,[&](IUnknown* object){
        Com<IUPnPDevice> device;
        const auto status=object->QueryInterface(__uuidof(IUPnPDevice),reinterpret_cast<void**>(device.Out()));
        if(FAILED(status))return status==E_NOINTERFACE;if(!device.Value)return false;
        GatewayDevice record;device_properties(record,device.Value,api);
        if(!tree(record,device.Value,true,api))return false;
        result.push_back(std::move(record));return true;
    }))return false;
    if(result.size()>static_cast<unsigned>((std::numeric_limits<int>::max)()>>1))throw std::length_error("UPnP gateway count");
    DynamicVectorClass<GatewayDevice> empty{};foundation::DynamicArrayStage<GatewayDevice> staged;
    staged.Prepare(empty,static_cast<std::uint32_t>(result.size()));
    for(std::size_t i=0;i<result.size();++i)staged.Storage.Vector[i].Swap(result[i]);
    staged.Storage.ActiveCount=static_cast<int>(result.size());staged.Commit(state.Devices);
    state.CurrentIndex=0;state.Completed=1;return true;
}
bool net::Read_Upnp_Services(void* self,IUPnPDevice* device,const UpnpDiscoveryApi& api){
    auto* current=selected(self);if(!current || !device)return false;
    auto staged=*current;if(!services(staged,device,api))return false;current->Swap(staged);return true;
}
bool net::Read_Upnp_Children(void* self,IUPnPDevice* device,const UpnpDiscoveryApi& api){
    auto* current=selected(self);if(!current || !device)return false;
    auto staged=*current;if(!tree(staged,device,false,api))return false;current->Swap(staged);return true;
}
void net::Clear_Upnp_Devices(void* self)noexcept{
    auto& state=*static_cast<UpnpDiscoveryState*>(self);foundation::Clear_Dynamic_Array(state.Devices);state.Completed=0;state.CurrentIndex=0;
}
namespace leaf {
void Discover_UPnP_Gateways(void* self){static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::Discover);}
void Read_UPnP_Service_Properties_TU(void* self,void* device){static_cast<net::NatUtility*>(self)->ReadDevice(static_cast<IUPnPDevice*>(device),false);}
void Enumerate_UPnP_Children_VL(void* self,void* device){static_cast<net::NatUtility*>(self)->ReadDevice(static_cast<IUPnPDevice*>(device),true);}
}
REIMPL_REPLACE(0x1402254e0,leaf::Discover_UPnP_Gateways);
REIMPL_REPLACE(0x140224b90,leaf::Read_UPnP_Service_Properties_TU);
REIMPL_REPLACE(0x140224990,leaf::Enumerate_UPnP_Children_VL);
