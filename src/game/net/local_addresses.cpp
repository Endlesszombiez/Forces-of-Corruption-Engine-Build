#include "game/net/local_addresses.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "core/hook.hpp"
#include <ws2tcpip.h>
#include <mutex>
#include <system_error>
namespace {
struct Addresses {std::mutex Lock;foundation::OwnedTrivialVector<net::Endpoint> Values;};
Addresses& addresses(){static Addresses a;return a;}
struct Lease {Lease(){WSADATA data{};const auto error=WSAStartup(MAKEWORD(2,2),&data);if(error)throw std::system_error(error,std::system_category(),"address discovery Winsock");}~Lease(){WSACleanup();}};
struct Result {addrinfo* Value=nullptr;~Result(){if(Value)freeaddrinfo(Value);}};
}
bool net::Is_Private_Host(std::uint32_t h) noexcept{return (h&0xff000000)==0x0a000000 || (h&0xfff00000)==0xac100000 || (h&0xffff0000)==0xc0a80000;}
void net::Refresh_Local_Addresses(){
    Lease lease;char name[272]{};if(gethostname(name,sizeof(name)))throw std::system_error(WSAGetLastError(),std::system_category(),"local hostname");
    addrinfo hints{};hints.ai_family=AF_INET;hints.ai_socktype=SOCK_DGRAM;Result result;
    const auto error=getaddrinfo(name,nullptr,&hints,&result.Value);if(error)throw std::system_error(error,std::system_category(),"resolve local IPv4 addresses");
    foundation::OwnedTrivialVector<Endpoint> staged;
    for(auto* p=result.Value;p;p=p->ai_next){if(p->ai_family!=AF_INET || p->ai_addrlen<sizeof(sockaddr_in))continue;const auto host=ntohl(reinterpret_cast<sockaddr_in*>(p->ai_addr)->sin_addr.s_addr);bool duplicate=false;for(int i=0;i<staged.Count();++i)if(staged[i].Host==host)duplicate=true;if(!duplicate)staged.Append({host,0,0});}
    auto& a=addresses();std::lock_guard lock(a.Lock);
    std::swap(a.Values.Vector,staged.Vector);std::swap(a.Values.ActiveCount,staged.ActiveCount);
    const int capacity=a.Values.VectorMax,allocated=a.Values.IsAllocated;a.Values.VectorMax=staged.VectorMax;a.Values.IsAllocated=staged.IsAllocated;staged.VectorMax=capacity;staged.IsAllocated=allocated;
}
void net::Clear_Local_Addresses(){auto& a=addresses();std::lock_guard lock(a.Lock);a.Values.Clear();}
bool net::Is_Local_Host(std::uint32_t host){if(host==0x7f000001)return true;auto& a=addresses();std::lock_guard lock(a.Lock);for(int i=0;i<a.Values.Count();++i)if(a.Values[i].Host==host)return true;return false;}
std::vector<net::Endpoint> net::Local_Address_Snapshot(){auto& a=addresses();std::lock_guard lock(a.Lock);if(!a.Values.Count())return {};return {a.Values.Vector,a.Values.Vector+a.Values.Count()};}
std::uint32_t net::First_Private_Address(){bool empty;{auto& a=addresses();std::lock_guard lock(a.Lock);empty=!a.Values.Count();}if(empty)Refresh_Local_Addresses();auto& a=addresses();std::lock_guard lock(a.Lock);for(int i=0;i<a.Values.Count();++i)if(Is_Private_Host(a.Values[i].Host))return a.Values[i].Host;return 0;}
namespace leaf {void Discover_Local_Addresses_SK(){net::Refresh_Local_Addresses();}std::uint32_t Find_First_Private_Address(){return net::First_Private_Address();}}
REIMPL_REPLACE(0x140208bd0,leaf::Discover_Local_Addresses_SK);
REIMPL_REPLACE(0x140208b10,leaf::Find_First_Private_Address);
REIMPL_REPLACE(0x1407ed200,net::Clear_Local_Addresses);
