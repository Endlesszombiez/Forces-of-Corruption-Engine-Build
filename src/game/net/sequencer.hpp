#pragma once
#include "game/net/packet_chain.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
namespace net {
inline constexpr std::uint32_t kConnectionTimeout=90000;
class NativeCriticalSection {
public:
    CRITICAL_SECTION Value;
    NativeCriticalSection();
    ~NativeCriticalSection();
    NativeCriticalSection(const NativeCriticalSection&)=delete;
};
// Complete recovered PacketSequencerClass storage and network services.
class Sequencer {
public:
    std::uint64_t Address=0;
    void* Handler=nullptr;
    PacketQueue Pending{},Incoming{},Acks{};
    std::uint32_t Average=500,Timeout=kConnectionTimeout,Resend=1000,Sum=0,Samples=0,LastSample=0;
    std::uint32_t Outstanding=0,RetryCount=0,Now=0,LastState=0,NextSequence=0,Expected=0,LastReceive=0,Padding74=0;
    foundation::OwnedTrivialVector<std::uint32_t> Values;
    NativeCriticalSection IncomingLock,PendingLock,AckLock;
    std::uint8_t (*Callback)(std::uint32_t,void*)=nullptr;
    void* Context=nullptr;
    std::uint8_t TimedOut=0,Stopped=0;
    Sequencer(const void* address,void* handler);
    // Owner must quiesce service/dispatch first. Queued packets belong to the
    // primary pool; destruction abandons their acquired handles without
    // allocating. External users must retain their own PacketClass reference.
    ~Sequencer();
    Sequencer(const Sequencer&)=delete;
    bool Receive(PacketClass* packet);
    bool Send_Ack(PacketClass* packet);
    bool Send_Code(std::uint32_t sequence);
    bool Queue_Ack(PacketClass* packet);
    bool Clear_Send_Time(PacketClass* packet);
    std::uint32_t Queue_Reliable(PacketClass* packet,std::uint8_t* would_block);
    std::uint32_t Send_Fragmented(PacketClass* source,std::uint8_t* would_block);
    void Service_At(std::uint32_t now);
    void Service();
    void Unreachable(void* handler,const void* address);
};
static_assert(sizeof(NativeCriticalSection)==40);
static_assert(sizeof(Sequencer)==0x120);
static_assert(offsetof(Sequencer,Pending)==0x10 && offsetof(Sequencer,Incoming)==0x20 && offsetof(Sequencer,Acks)==0x30);
static_assert(offsetof(Sequencer,Average)==0x40 && offsetof(Sequencer,NextSequence)==0x68 && offsetof(Sequencer,Expected)==0x6c);
static_assert(offsetof(Sequencer,Values)==0x78 && offsetof(Sequencer,IncomingLock)==0x90 && offsetof(Sequencer,PendingLock)==0xb8 && offsetof(Sequencer,AckLock)==0xe0);
static_assert(offsetof(Sequencer,Callback)==0x108 && offsetof(Sequencer,Context)==0x110 && offsetof(Sequencer,TimedOut)==0x118);
}
namespace leaf {
void* Construct_Packet_Sequencer_SZ(void*,const void*,void*);
void Destroy_Callback_Owner_OZ(void*);
bool Receive_Optional_Packet_TB(void*,void*);
bool Receive_Sequenced_Packet_SP(void*,void*);
void Handle_Peer_Stop_SZ(void*,void*,const void*);
void Unreachable_Port_Callback_SU(void*,void*,const void*);
std::uint32_t Queue_Reliable_Packet_SU(void*,void*,std::uint8_t*);
std::uint32_t Send_Reliable_Fragmented_SR(void*,void*,std::uint8_t*);
void Service_Packets_SH(void*);
bool Send_Connection_Packet_SJ(void*,void*);
bool Send_Code_Packet_SQ(void*,std::uint32_t);
bool Queue_Completed_Packet_MW(void*,void*);
bool Clear_Record_Time_MN(void*,void*);
void Set_Pointer_Pair_SD(void*,void*,void*);
std::int32_t Remaining_Count_60_64(void*);
}
