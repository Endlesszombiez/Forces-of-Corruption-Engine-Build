#include "game/net/async_socket.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/network_statistics.hpp"
#include "game/net/packet.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstdio>
#include <cstring>
namespace net {
std::atomic<std::uint8_t>& Packet_Trace_Flag() noexcept { static std::atomic<std::uint8_t> enabled{0};return enabled; }
}
namespace {
void Report(const char* operation,DWORD error) noexcept {
    char message[512]{},text[768]{};
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,nullptr,error,0,message,sizeof(message),nullptr);
    std::snprintf(text,sizeof(text),"PacketHandler: %s failed (%lu): %s\n",operation,error,message);
    OutputDebugStringA(text);std::fputs(text,stderr);
}
template<class Fn> Fn Slot(void* transport,unsigned index) { return reinterpret_cast<Fn>((*static_cast<void***>(transport))[index]); }
struct MutexGuard {
    net::MutexPair& Pair;
    ~MutexGuard() { Pair.Owner=nullptr;if(!ReleaseMutex(Pair.Handle)) Report("ReleaseMutex",GetLastError()); }
};
struct ClearError {
    net::PacketSenderView& Handler;
    ~ClearError() { if(auto* transport=Handler.Transport) Slot<void(*)(void*)>(transport,5)(transport); }
};
}
namespace leaf {
void* Create_Mutex_Handle_Pair(void* self) { auto* pair=static_cast<net::MutexPair*>(self);pair->Owner=nullptr;pair->Handle=CreateMutexA(nullptr,FALSE,nullptr);return self; }
void Close_Handle_Pair(void* self) { auto* pair=static_cast<net::MutexPair*>(self);if(pair->Handle){CloseHandle(pair->Handle);pair->Handle=nullptr;pair->Owner=nullptr;} }
void Call_Handler_Table_With_Item(void* self,std::uint64_t address) { net::Error_Callbacks(self).Dispatch_Error(self,reinterpret_cast<void*>(address)); }
bool Send_Raw_Packet_SU(void* self,void* data,std::int32_t length,void* address,std::int32_t* error) {
    auto& handler=*static_cast<net::PacketSenderView*>(self);
    *error=0;
    const auto wait=WaitForSingleObject(handler.Mutex.Handle,10000);
    if(wait!=WAIT_OBJECT_0 && wait!=WAIT_ABANDONED) {
        *error=static_cast<std::int32_t>(wait==WAIT_TIMEOUT?ERROR_TIMEOUT:GetLastError());
        Report("acquire send mutex",static_cast<DWORD>(*error));return false;
    }
    MutexGuard guard{handler.Mutex};handler.Mutex.Owner="PacketHandler::Send_Raw_Packet";
    if(wait==WAIT_ABANDONED) Report("abandoned send mutex",ERROR_ABANDONED_WAIT_0);
    if(!handler.Transport || !data || length<=0 || !address) return false;
    if(net::Packet_Trace_Flag()) {
        net::Endpoint endpoint;std::memcpy(&endpoint,address,sizeof(endpoint));char message[160];
        std::snprintf(message,sizeof(message),"PacketHandler: sending %d bytes to %u.%u.%u.%u:%u\n",length,endpoint.Host>>24,(endpoint.Host>>16)&255,(endpoint.Host>>8)&255,endpoint.Host&255,endpoint.Port);
        OutputDebugStringA(message);std::fputs(message,stderr);
    }
    // Statistics count attempted datagrams, including socket failures.
    net::Primary_Network_Statistics().Add(address,2,static_cast<std::uint32_t>(length));
    void* transport=handler.Transport;std::uint64_t sent=0;
    if(Slot<bool(*)(void*,void*,std::int64_t,std::uint64_t*,void*)>(transport,8)(transport,data,length,&sent,address)) return true;
    transport=handler.Transport;
    *error=Slot<std::int32_t(*)(void*)>(transport,9)(transport);
    ClearError clear{handler};
    if(*error!=WSAEWOULDBLOCK) Report("sendto",static_cast<DWORD>(*error));
    if(*error==WSAECONNRESET) Call_Handler_Table_With_Item(self,reinterpret_cast<std::uint64_t>(address));
    return false;
}
bool Send_Packet_With_Rate_Limit_BS(void* self,void* value,std::uint8_t* would_block,std::uint8_t force) {
    auto& handler=*static_cast<net::PacketSenderView*>(self);auto* packet=static_cast<PacketClass*>(value);*would_block=0;
    if(!packet) return true;
    if(!handler.Transport) return false;
    const auto bytes=[packet] { return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(packet->Write_Position)+7U)/8; };
    if(handler.Budget && !handler.Budget->Reserve(static_cast<std::uint32_t>(bytes()),force!=0) && !force) return true;
    packet->Write_Header();std::int32_t error=0;
    if(Send_Raw_Packet_SU(self,packet->Storage,bytes(),&packet->TagValue,&error)) return true;
    if(error==WSAEWOULDBLOCK) *would_block=1;
    return false;
}
}
REIMPL_REPLACE(0x140206120,leaf::Send_Packet_With_Rate_Limit_BS);
REIMPL_REPLACE(0x1402062b0,leaf::Send_Raw_Packet_SU);
REIMPL_REPLACE(0x140206d90,leaf::Call_Handler_Table_With_Item);
REIMPL_REPLACE(0x14023c2a0,leaf::Create_Mutex_Handle_Pair);
REIMPL_REPLACE(0x14023c2e0,leaf::Close_Handle_Pair);
