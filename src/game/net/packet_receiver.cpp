#include "game/net/async_socket.hpp"
#include "game/net/packet_receiver.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/network_statistics.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>
namespace {
template<class Fn> Fn slot(void* transport,unsigned index) { return reinterpret_cast<Fn>((*static_cast<void***>(transport))[index]); }
void report(const char* operation,DWORD error) noexcept {
    char detail[512]{},message[768]{};
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,nullptr,error,0,detail,sizeof(detail),nullptr);
    std::snprintf(message,sizeof(message),"PacketHandler: %s (%lu): %s\n",operation,error,detail);
    OutputDebugStringA(message);std::fputs(message,stderr);
}
void trace(const char* event,const net::Endpoint& address) noexcept {
    if(!net::Packet_Trace_Flag())return;
    char message[180];std::snprintf(message,sizeof(message),"PacketHandler: %s from %u.%u.%u.%u:%u\n",event,address.Host>>24,(address.Host>>16)&255,(address.Host>>8)&255,address.Host&255,address.Port);
    OutputDebugStringA(message);std::fputs(message,stderr);
}
struct MutexGuard {
    net::MutexPair& Pair;
    ~MutexGuard(){Pair.Owner=nullptr;if(!ReleaseMutex(Pair.Handle))report("release receive mutex",GetLastError());}
};
struct CriticalGuard {
    CRITICAL_SECTION& Lock;
    explicit CriticalGuard(CRITICAL_SECTION& lock):Lock(lock){EnterCriticalSection(&Lock);}
    ~CriticalGuard(){LeaveCriticalSection(&Lock);}
};
struct Acquired {
    net::PacketPool& Pool;PacketClass* Packet;
    ~Acquired(){if(Packet)Pool.Discard_Acquired(Packet);}
    void Return(){Pool.Return(Packet);Packet=nullptr;}
    void Publish() noexcept {Packet=nullptr;}
};
struct ClearError {void* Socket;~ClearError(){slot<void(*)(void*)>(Socket,5)(Socket);}};
}
bool net::Packet_Is_Recognized(PacketClass& packet) {
    if(packet.Kind==2 || packet.Kind==3)return true;
    if(packet.Kind!=0 && packet.Kind!=1)return false;
    const auto saved=packet.Read_Position;
    if(saved<0 || saved>=packet.Read_Limit)return false;
    // Read_Bits uses a strict limit; the final bit is its boundary sentinel.
    const auto count=(std::min)(packet.Read_Limit-saved-1,32);
    if(count<=0)return false;
    const auto bits=packet.Read_Bits(count);packet.Read_Position=saved;
    return Any_Packet_Filter_Matches(bits,count);
}
namespace leaf {
bool Peek_Bits_Match_Record_Mask(void* self){return net::Packet_Is_Recognized(*static_cast<PacketClass*>(self));}
void Service_Packets_SM(void* self) {
    auto& h=*static_cast<net::PacketReceiverView*>(self);
    const auto wait=WaitForSingleObject(h.Mutex.Handle,10000);
    if(wait!=WAIT_OBJECT_0 && wait!=WAIT_ABANDONED){report("acquire receive mutex",wait==WAIT_TIMEOUT?ERROR_TIMEOUT:GetLastError());return;}
    MutexGuard guard{h.Mutex};h.Mutex.Owner="PacketHandler::Service";
    if(wait==WAIT_ABANDONED)report("abandoned receive mutex",ERROR_ABANDONED_WAIT_0);
    auto* socket=h.Transport;if(!socket)return;
    std::uint64_t available=0;
    if(!slot<bool(*)(void*,std::uint64_t*)>(socket,6)(socket,&available) || !available)return;
    auto& pool=*net::Primary_Packet_Pool();
    for(unsigned i=0;i<net::kReceiveBatchLimit;++i){
        Acquired owned{pool,pool.Acquire()};auto& p=*owned.Packet;p.Reset();p.Read_Position=0;
        net::Endpoint address{};std::uint64_t bytes=0;
        if(!slot<bool(*)(void*,void*,std::int64_t,std::uint64_t*,void*)>(socket,7)(socket,p.Storage,p.BufferBytes,&bytes,&address)){
            const auto error=slot<std::int32_t(*)(void*)>(socket,9)(socket);
            if(error==WSAEWOULDBLOCK){owned.Return();break;}
            ClearError clear{socket};report("recvfrom",static_cast<DWORD>(error));
            if(error==WSAECONNRESET)h.Errors.Dispatch_Error(self,&address);
            owned.Return();continue;
        }
        if(!bytes){owned.Return();break;}
        if(bytes>static_cast<std::uint64_t>(p.BufferBytes))throw std::runtime_error("Socket received length exceeds packet capacity");
        net::Primary_Network_Statistics().Add(&address,1,static_cast<std::uint32_t>(bytes));
        p.Length=static_cast<std::int32_t>(bytes);
        // A reused packet's unused buffer tail must never classify a datagram.
        p.Read_Limit=p.Length*8;
        if(p.Read_Header()){
            std::memcpy(&p.TagValue,&address,sizeof(address));trace("well formed packet",address);
            if(net::Packet_Is_Recognized(p)){
                if(!h.Packets.Dispatch_Packet(&p)){CriticalGuard lock(h.Critical);h.Incoming.Push_Back(&p);}
                // Callback/queue owns delivery; pool All retains the borrowed packet.
                owned.Publish();continue;
            }
        }else if(h.Raw.Dispatch_Raw(p.Storage,static_cast<std::uint32_t>(bytes),&address))trace("processed raw packet",address);
        else trace("unrecognized raw packet",address);
        owned.Return();
    }
}
void Drain_Keyed_Queue_OU(void* self){
    auto& h=*static_cast<net::PacketReceiverView*>(self);CriticalGuard guard(h.Critical);
    auto& pool=*net::Primary_Packet_Pool();
    while(h.Incoming.Count){
        PacketClass* packet=h.Incoming.Head->Next->Packet;
        pool.Return_Batch(std::span<PacketClass* const>(&packet,1),[](void* context) noexcept {static_cast<net::PacketQueue*>(context)->Pop_Front();},&h.Incoming);
    }
}
}
REIMPL_REPLACE(0x140206940,leaf::Service_Packets_SM);
REIMPL_REPLACE(0x140205d20,leaf::Drain_Keyed_Queue_OU);
REIMPL_REPLACE(0x14023c150,leaf::Peek_Bits_Match_Record_Mask);
