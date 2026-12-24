#pragma once
#include "game/net/sequencer.hpp"
#include "game/net/packet_handler.hpp"
namespace net {
inline constexpr char kConnectionHello[]="Yo!";
inline constexpr char kConnectionResponse[]="Spoot";
using ConnectionAccept=bool(*)(const void*,const char*,void*);
// ConnectionClass ABI. Lifecycle operations on one object require owner
// serialization. Service/packet operations acquire handler mutex before Lock.
// Borrowed pop/peek results require an external AddRef to outlive this owner.
class Connection {
public:
    std::uint32_t State=0,Padding04=0;
    char* LocalName=nullptr;
    char* RemoteName=nullptr;
    std::int32_t Index=-1;
    std::uint8_t Accepting=0,Padding1d[3]{};
    Sequencer* Reliable=nullptr;
    void* Handler=nullptr;
    std::uint8_t OwnsHandler=0,Padding31[3]{};
    std::uint32_t LastHello=0,StartTime=0,LastReceive=0;
    std::uint64_t Address=0;
    PacketQueue Incoming{};
    ConnectionAccept Accept=nullptr;
    void* Context=nullptr;
    NativeCriticalSection Lock;
    Connection();
    ~Connection() noexcept(false);
    Connection(const Connection&)=delete;
    bool Listen(const char* name,ConnectionAccept accept,void* context,void* handler,std::uint16_t port);
    bool Connect(const void* address,const char* name,void* handler,std::uint16_t port,const char* expectedPeer);
    void Service_At(std::uint32_t now);
    void Service();
    bool Receive(PacketClass* packet);
    bool Send(PacketClass* packet,bool reliable,std::uint8_t* blocked=nullptr);
    PacketClass* Read(bool reliable,bool pop,const void* filter);
    bool Has_Timed_Out();
    std::uint32_t State_Value();
    std::uint64_t Address_Value();
};
static_assert(sizeof(Connection)==0x90);
static_assert(offsetof(Connection,Index)==0x18 && offsetof(Connection,Reliable)==0x20);
static_assert(offsetof(Connection,Handler)==0x28 && offsetof(Connection,Address)==0x40);
static_assert(offsetof(Connection,Incoming)==0x48 && offsetof(Connection,Accept)==0x58);
static_assert(offsetof(Connection,Lock)==0x68);
Connection* Create_Connection();
void Delete_Connection(Connection*);
bool Connection_Packet_Callback(void* packet,void* connection);
}
namespace leaf {
bool Query_Connection_Reliable(void*,const void*,std::uint8_t*);
void* Pop_Connection_Reliable(void*,void*);
std::uint64_t Pop_Connection_Reliable_Value(void*,void*);
void* Peek_Connection_Reliable(const void*,void*);
}
