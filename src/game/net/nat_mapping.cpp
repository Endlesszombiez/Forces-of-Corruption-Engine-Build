#include "game/net/nat_utility.hpp"
#include "game/net/local_addresses.hpp"
#include "game/net/nat_mapping.hpp"
#include "game/net/firewall.hpp"
#include "game/foundation/dynamic_array_stage.hpp"
#include "core/hook.hpp"
#include <limits>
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
    const net::NatMappingApi& Api; BSTR Value;
    Text(const net::NatMappingApi& api,const wchar_t* text):Api(api),Value(api.AllocateString(text)){}
    ~Text(){if(Value)Api.FreeString(Value);}
};
std::vector<std::wstring> clients(){
    // Reuse native hostname resolution and its scoped Winsock lease, retaining
    // the actual host IPv4 ordering. One external port/protocol can identify
    // only one internal client; stop after the first accepted candidate.
    net::Refresh_Local_Addresses();std::vector<std::wstring> values;
    for(const auto& a:net::Local_Address_Snapshot()){
        auto h=a.Host;
        values.push_back(std::to_wstring(h>>24)+L"."+std::to_wstring((h>>16)&255)+L"."+
                         std::to_wstring((h>>8)&255)+L"."+std::to_wstring(h&255));
    }
    return values;
}
void validate(const net::NatMappingState& s){
    if(s.Ports.ActiveCount<0 || s.Ports.ActiveCount!=s.Protocols.ActiveCount || s.Ports.ActiveCount!=s.Mappings.ActiveCount ||
       s.Ports.ActiveCount>s.Ports.VectorMax || s.Protocols.ActiveCount>s.Protocols.VectorMax || s.Mappings.ActiveCount>s.Mappings.VectorMax ||
       (s.Ports.ActiveCount && (!s.Ports.Vector || !s.Protocols.Vector || !s.Mappings.Vector)))throw std::logic_error("Mismatched NAT mapping ownership");
}
bool collection(net::NatMappingState& s,const net::NatMappingApi& api){
    if(s.Collection)return true;
    Com<IUPnPNAT> nat;Com<IStaticPortMappingCollection> mappings;
    if(FAILED(api.Create(__uuidof(UPnPNAT),nullptr,CLSCTX_INPROC_SERVER,__uuidof(IUPnPNAT),reinterpret_cast<void**>(nat.Out()))) || !nat.Value)return false;
    if(FAILED(nat->get_StaticPortMappingCollection(mappings.Out())) || !mappings.Value)return false;
    s.Collection=mappings.Take();return true;
}
struct Stage {
    foundation::DynamicArrayStage<IStaticPortMapping*> Mappings;
    foundation::DynamicArrayStage<std::uint32_t> Ports;
    foundation::DynamicArrayStage<std::wstring> Protocols;
    void Prepare(const net::NatMappingState& s,std::uint16_t port,const std::wstring& text){
        validate(s);const auto count=static_cast<unsigned>(s.Ports.ActiveCount);
        if(count>=static_cast<unsigned>((std::numeric_limits<int>::max)()>>1))throw std::length_error("NAT mapping capacity");
        Mappings.Prepare(s.Mappings,count+1);Ports.Prepare(s.Ports,count+1);Protocols.Prepare(s.Protocols,count+1);
        Ports.Storage.Vector[count]=port;Protocols.Storage.Vector[count]=text;
        Ports.Storage.ActiveCount=Protocols.Storage.ActiveCount=Mappings.Storage.ActiveCount=static_cast<int>(count+1);
    }
    void Commit(net::NatMappingState& s,IStaticPortMapping* mapping)noexcept{
        Mappings.Storage.Vector[Mappings.Storage.ActiveCount-1]=mapping;
        Mappings.Commit(s.Mappings);Ports.Commit(s.Ports);Protocols.Commit(s.Protocols);
    }
};
void erase(net::NatMappingState& s,int index)noexcept{
    if(s.Mappings.Vector[index])s.Mappings.Vector[index]->Release();
    for(int i=index;i+1<s.Ports.ActiveCount;++i){
        s.Mappings.Vector[i]=s.Mappings.Vector[i+1];s.Ports.Vector[i]=s.Ports.Vector[i+1];s.Protocols.Vector[i].swap(s.Protocols.Vector[i+1]);
    }
    --s.Ports.ActiveCount;--s.Protocols.ActiveCount;--s.Mappings.ActiveCount;
    s.Mappings.Vector[s.Mappings.ActiveCount]=nullptr;std::wstring{}.swap(s.Protocols.Vector[s.Protocols.ActiveCount]);
}
void release_interfaces(net::NatMappingState& s)noexcept{
    for(int i=0;i<s.Mappings.ActiveCount;++i){if(s.Mappings.Vector[i])s.Mappings.Vector[i]->Release();s.Mappings.Vector[i]=nullptr;}
    if(s.Collection)s.Collection->Release();s.Collection=nullptr;
}
struct Release {net::NatMappingState& State;~Release(){release_interfaces(State);}};
bool absent(HRESULT result){return result==HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND) || result==HRESULT_FROM_WIN32(ERROR_NOT_FOUND);}
bool remove(net::NatMappingState& s,std::uint16_t port,BSTR protocol,const net::NatMappingApi& api){
    // A disconnected cached collection is retired and reacquired once, matching
    // creation retry without discarding the actual retry result.
    for(int attempt=0;attempt<2;++attempt){
        if(!collection(s,api))return false;
        const auto result=s.Collection->Remove(port,protocol);
        if(SUCCEEDED(result) || absent(result))return true;
        if(result!=CO_E_OBJNOTCONNECTED || attempt)return false;
        s.Collection->Release();s.Collection=nullptr;
    }
    return false;
}
}
const net::NatMappingApi& net::System_Nat_Mapping_Api(){
    static const NatMappingApi api{CoCreateInstance,SysAllocString,SysFreeString,clients};return api;
}
bool net::Open_Nat_Mapping(void* self,std::uint16_t port,const std::wstring& text,bool retried,const NatMappingApi& api){
    auto& s=*static_cast<NatMappingState*>(self);validate(s);
    for(int i=0;i<s.Ports.ActiveCount;++i)if(s.Ports.Vector[i]==port && s.Protocols.Vector[i]==text)return true;
    Stage stage;stage.Prepare(s,port,text);
    const auto addresses=api.Clients();if(addresses.empty())return false;
    Text protocol(api,text.c_str()),description(api,Network_Friendly_Name().c_str());
    if(!protocol.Value || !description.Value)return false;
    // Stage every BSTR before the first Add. Failure never opens an untracked
    // mapping, even when a later candidate requires an allocation.
    struct Strings {
        const NatMappingApi& Api;std::vector<BSTR> Values;
        ~Strings(){for(auto p:Values)if(p)Api.FreeString(p);}
    } names{api,{}};
    names.Values.reserve(addresses.size());
    for(const auto& address:addresses){
        Text value(api,address.c_str());if(!value.Value)return false;
        names.Values.push_back(value.Value);value.Value=nullptr;
    }
    for(int attempt=retried?1:0;attempt<2;++attempt){
        if(!collection(s,api))return false;
        bool disconnected=false;
        for(auto client:names.Values){
            Com<IStaticPortMapping> mapping;
            const auto result=s.Collection->Add(port,protocol.Value,port,client,VARIANT_TRUE,description.Value,mapping.Out());
            if(SUCCEEDED(result)){
                // Even anomalous S_OK/null has changed the router. Retain its
                // key for cleanup rather than losing ownership of that change.
                stage.Commit(s,mapping.Take());return true;
            }
            if(result==CO_E_OBJNOTCONNECTED){disconnected=true;break;}
        }
        if(!disconnected || attempt)return false;
        s.Collection->Release();s.Collection=nullptr;
    }
    return false;
}
bool net::Remove_Nat_Mapping(void* self,std::uint16_t port,const std::wstring& text,const NatMappingApi& api){
    auto& s=*static_cast<NatMappingState*>(self);validate(s);
    for(int i=0;i<s.Ports.ActiveCount;++i){
        if(s.Ports.Vector[i]!=port || s.Protocols.Vector[i]!=text)continue;
        Text protocol(api,text.c_str());if(!protocol.Value)return false;
        if(!remove(s,port,protocol.Value,api))return false;
        erase(s,i);return true;
    }
    return true;
}
bool net::Close_Nat_Mappings(void* self,const NatMappingApi& api){
    auto& s=*static_cast<NatMappingState*>(self);validate(s);Release release{s};bool success=true;
    for(int i=0;i<s.Ports.ActiveCount;){
        Text protocol(api,s.Protocols.Vector[i].c_str());
        if(protocol.Value && remove(s,static_cast<std::uint16_t>(s.Ports.Vector[i]),protocol.Value,api))erase(s,i);
        else {success=false;++i;}
    }
    if(!success)return false;
    foundation::Clear_Dynamic_Array(s.Mappings);foundation::Clear_Dynamic_Array(s.Ports);foundation::Clear_Dynamic_Array(s.Protocols);return true;
}
namespace leaf {
bool Open_UPnP_Port_VM(void* self,std::uint16_t port,const void* text,std::uint8_t retried){return static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::OpenMapping,port,*static_cast<const std::wstring*>(text),retried!=0);}
void Remove_NAT_Mapping_UL(void* self,std::uint16_t port,const void* text){static_cast<net::NatUtility*>(self)->Execute(net::NatOperation::RemoveMapping,port,*static_cast<const std::wstring*>(text));}
}
REIMPL_REPLACE(0x140223eb0,leaf::Open_UPnP_Port_VM);
REIMPL_REPLACE(0x140224370,leaf::Remove_NAT_Mapping_UL);
