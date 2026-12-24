#include "game/net/packet_publication.hpp"
#include "game/net/sequencer.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/packet_fragments.hpp"
#include "game/net/packet_filter.hpp"
#include "game/timing/clock.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdio>
#include <cstring>
#include <system_error>
namespace {
struct Lock { CRITICAL_SECTION& Value;explicit Lock(net::NativeCriticalSection& section):Value(section.Value){EnterCriticalSection(&Value);}~Lock(){LeaveCriticalSection(&Value);} };
struct Acquired {
    net::PacketPool& Pool;PacketClass* Packet;
    ~Acquired(){if(Packet) Pool.Discard_Acquired(Packet);}
    void Return(){Pool.Return(Packet);Packet=nullptr;}
};
void Diagnostic(const net::Sequencer& s,const char* operation) noexcept {
    std::uint32_t host;std::uint16_t port;std::memcpy(&host,&s.Address,4);std::memcpy(&port,reinterpret_cast<const char*>(&s.Address)+4,2);
    char text[256];std::snprintf(text,sizeof(text),"PacketSequencer: %s on %u.%u.%u.%u:%u\n",operation,host>>24,(host>>16)&255,(host>>8)&255,host&255,port);OutputDebugStringA(text);std::fputs(text,stderr);
}
bool Key_Equals(const void* a,const void* b) { if(!a || !b) return false;std::uint64_t x,y;std::memcpy(&x,a,8);std::memcpy(&y,b,8);return x==y; }
}
namespace net {
NativeCriticalSection::NativeCriticalSection() { if(!InitializeCriticalSectionAndSpinCount(&Value,4000)) throw std::system_error(static_cast<int>(GetLastError()),std::system_category(),"Initialize sequencer lock"); }
NativeCriticalSection::~NativeCriticalSection(){DeleteCriticalSection(&Value);}
Sequencer::Sequencer(const void* address,void* handler) {
    if(address) std::memcpy(&Address,address,8);Handler=handler;Now=engine::timing::Clock_Elapsed();
    Initialize_Packet_Queues(&Pending,3);
    try {
        if(Handler) {
            Packet_Callbacks(Handler).Add(reinterpret_cast<void*>(leaf::Receive_Optional_Packet_TB),this);
            Error_Callbacks(Handler).Add(reinterpret_cast<void*>(leaf::Handle_Peer_Stop_SZ),this);
        }
    } catch(...) {
        if(Handler) Packet_Callbacks(Handler).Remove(reinterpret_cast<void*>(leaf::Receive_Optional_Packet_TB),this);
        Acks.Destroy();Incoming.Destroy();Pending.Destroy();throw;
    }
}
Sequencer::~Sequencer() {
    // The connection owner must stop service/dispatch before destroying a sequencer.
    if(Handler) {
        Packet_Callbacks(Handler).Remove(reinterpret_cast<void*>(leaf::Receive_Optional_Packet_TB),this);
        Error_Callbacks(Handler).Remove(reinterpret_cast<void*>(leaf::Handle_Peer_Stop_SZ),this);
    }
    // These are acquired primary-pool packets, retained independently by queues.
    // Detach every pool membership before releasing any queue reference. A
    // packet can appear in more than one queue; all queue refs remain alive
    // throughout this first pass, so duplicate pointers cannot dangle. Do not
    // publish to the free list while another queue still retains that pointer.
    // Final destruction must also work during persistent allocation failure.
    for(auto* queue : {&Acks,&Incoming,&Pending})
        for(auto* n=queue->Head->Next;n!=queue->Head;n=n->Next)
            Primary_Packet_Pool()->Discard_Acquired(n->Packet);
    Acks.Destroy();Incoming.Destroy();Pending.Destroy();
}
bool Sequencer::Send_Ack(PacketClass* packet) {
    if(!packet || !Handler) return false;
    auto& pool=*Primary_Packet_Pool();Acquired ack{pool,pool.Acquire()};
    ack.Packet->Reset();ack.Packet->Kind=2;ack.Packet->Sequence=packet->Sequence;std::memcpy(&ack.Packet->TagValue,&Address,8);
    if(packet->Flag) ++ack.Packet->Flag;
    std::uint8_t blocked=0;leaf::Send_Packet_With_Rate_Limit_BS(Handler,ack.Packet,&blocked,1);ack.Return();return true;
}
bool Sequencer::Send_Code(std::uint32_t sequence) {
    if(!Handler) return false;
    auto& pool=*Primary_Packet_Pool();Acquired packet{pool,pool.Acquire()};packet.Packet->Reset();packet.Packet->Kind=3;packet.Packet->Sequence=sequence;std::memcpy(&packet.Packet->TagValue,&Address,8);
    std::uint8_t blocked=0;leaf::Send_Packet_With_Rate_Limit_BS(Handler,packet.Packet,&blocked,1);packet.Return();return true;
}
bool Sequencer::Queue_Ack(PacketClass* packet) {
    if(!packet) return true;
    Lock guard(AckLock);Acks.Push_Front(packet);packet->CompletedAt=engine::timing::Clock_Elapsed();return true;
}
bool Sequencer::Clear_Send_Time(PacketClass* packet) {
    if(packet) { Lock guard(PendingLock);for(auto* n=Pending.Head->Next;n!=Pending.Head;n=n->Next) if(n->Packet->Sequence==packet->Sequence){n->Packet->Field8c=0;break;} }
    return true;
}
bool Sequencer::Receive(PacketClass* packet) {
    if(!packet || !Key_Equals(&packet->TagValue,&Address)) return false;
    LastState=Now;if(Peek_Packet_Filter(Packet_Filter(PacketFilterId::Handshake1),packet)) return false;
    LastReceive=engine::timing::Clock_Elapsed();
    if(packet->Kind==0) { Insert_Sequenced_Packet(this,packet);Send_Ack(packet);return true; }
    if(packet->Kind==2) return Queue_Ack(packet);
    if(packet->Kind==3) return Clear_Send_Time(packet);
    return false;
}
std::uint32_t Fragment_Tracked(Sequencer&,PacketClass*,std::uint8_t*,bool&);
std::uint32_t Queue_Reliable_Tracked(Sequencer& self,PacketClass* packet,std::uint8_t* would_block,bool& consumed) {
    consumed=false;
    auto& TimedOut=self.TimedOut;auto& Stopped=self.Stopped;auto& Handler=self.Handler;
    auto& PendingLock=self.PendingLock;auto& Pending=self.Pending;auto& NextSequence=self.NextSequence;auto& Address=self.Address;
    *would_block=0;if(TimedOut || Stopped || !packet || !Handler) return 0;
    if(std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(packet->Write_Position)+7U)>=0x24a8) return Fragment_Tracked(self,packet,would_block,consumed);
    Lock guard(PendingLock);
    // Allocate the queue node before changing the source or sequence counter.
    Pending.Push_Back(packet);consumed=true;packet->Sequence=NextSequence++;packet->Kind=0;packet->Flag=0;std::memcpy(&packet->TagValue,&Address,8);
    std::uint8_t blocked=0;
    if(leaf::Send_Packet_With_Rate_Limit_BS(Handler,packet,&blocked,0)) packet->Field88=packet->Field8c=engine::timing::Clock_Elapsed();
    else {packet->Field88=packet->Field8c=0;*would_block=blocked;}
    return 1;
}
std::uint32_t Fragment_Tracked(Sequencer& self,PacketClass* source,std::uint8_t* would_block,bool& consumed) {
    consumed=false;
    auto& PendingLock=self.PendingLock;auto& Pending=self.Pending;auto& NextSequence=self.NextSequence;auto& Address=self.Address;auto& Handler=self.Handler;
    *would_block=0;Lock guard(PendingLock);auto& pool=*Primary_Packet_Pool();
    auto batch=Build_Fragment_Packets(pool,*source,Address,NextSequence);batch.Validate_Append(Pending);
    auto* first=batch.Packets.Head->Next;const auto count=static_cast<std::uint32_t>(batch.Packets.Count),now=engine::timing::Clock_Elapsed();
    struct Commit { Sequencer& Owner;FragmentBatch& Batch;std::uint32_t Count;bool& Consumed; } commit{self,batch,count,consumed};
    const std::array<PacketClass*,1> returned{source};
    pool.Return_Batch(returned,[](void* opaque) noexcept {auto& c=*static_cast<Commit*>(opaque);c.Batch.Append_Prepared(c.Owner.Pending);c.Owner.NextSequence+=c.Count;c.Consumed=true;},&commit);
    bool header=true;
    for(auto* n=first;n!=Pending.Head;n=n->Next) {
        auto* packet=n->Packet;std::uint8_t blocked=0;
        if(leaf::Send_Packet_With_Rate_Limit_BS(Handler,packet,&blocked,0)) packet->Field88=packet->Field8c=now;
        else {packet->Field88=packet->Field8c=0;if(header) *would_block=blocked;else if(blocked) *would_block=1;}
        header=false;
    }
    return 1;
}
std::uint32_t Sequencer::Queue_Reliable(PacketClass* packet,std::uint8_t* blocked) {
    bool consumed;return Queue_Reliable_Tracked(*this,packet,blocked,consumed);
}
std::uint32_t Sequencer::Send_Fragmented(PacketClass* packet,std::uint8_t* blocked) {
    bool consumed;return Fragment_Tracked(*this,packet,blocked,consumed);
}
void Sequencer::Unreachable(void* handler,const void* address) {
    if(handler && handler==Handler && Key_Equals(address,&Address)) {
        Diagnostic(*this,"ICMP port unreachable");if(!Callback || Callback(1,Context)!=1) Stopped=1;
    }
}
void Sequencer::Service(){Service_At(engine::timing::Clock_Elapsed());}
void Sequencer::Service_At(std::uint32_t now) {
    if(!Handler || TimedOut || Stopped) return;
    const auto timeout=Timeout;Now=now;Lock pendingGuard(PendingLock);
    {
        Lock ackGuard(AckLock);
        while(Acks.Count) {
            auto* ack=Acks.Head->Next->Packet;PacketQueueNode* matched=nullptr;
            for(auto* n=Pending.Head->Next;n!=Pending.Head;n=n->Next) if(n->Packet->Sequence==ack->Sequence){matched=n;break;}
            const auto received=ack->CompletedAt;
            const bool sample=matched && !ack->Flag;
            const auto elapsed=sample?received-matched->Packet->Field88:0;
            std::array<PacketClass*,2> returned{ack,matched?matched->Packet:nullptr};
            struct Commit { Sequencer& Owner;PacketQueueNode* Matched; } commit{*this,matched};
            Primary_Packet_Pool()->Return_Batch(returned,[](void* opaque) noexcept {auto& c=*static_cast<Commit*>(opaque);c.Owner.Acks.Pop_Front();if(c.Matched)c.Owner.Pending.Erase(c.Matched);},&commit);
            if(sample) {
                Sum+=elapsed;++Samples;
                if(Samples && (Samples>20 || received-LastSample>10000)) {
                    LastSample=received;Average=Sum/Samples;Sum=Samples=0;
                    Resend=(std::min)((std::max)((Average*7U)>>2,100U),5000U);
                }
            }
        }
    }
    Outstanding=0;
    for(auto* n=Pending.Head->Next;n!=Pending.Head;n=n->Next) {
        auto* packet=n->Packet;
        if(timeout && packet->Field88 && now-packet->Field88>timeout) {
            if(Callback){Diagnostic(*this,"connection timed out");Callback(0,Context);}TimedOut=1;break;
        }
        bool send=true;
        if(packet->Field8c) {
            const auto factor=static_cast<std::uint32_t>(packet->Flag/2+1);
            const auto delay=(std::max)(25U,(std::min)(factor*Resend,5000U));
            if(now-packet->Field8c<=delay) send=false;else ++RetryCount;
        }
        if(send) {
            std::uint8_t blocked=0;
            if(leaf::Send_Packet_With_Rate_Limit_BS(Handler,packet,&blocked,0)) {
                packet->Flag=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(packet->Flag)+1U);packet->Field8c=now;if(!packet->Field88)packet->Field88=now;
            } else if(blocked) break;
        }
        if(packet->Flag>0) ++Outstanding;
    }
}
}
namespace leaf {
void* Construct_Packet_Sequencer_SZ(void* self,const void* address,void* handler){return ::new(self) net::Sequencer(address,handler);}
void Destroy_Callback_Owner_OZ(void* self){static_cast<net::Sequencer*>(self)->~Sequencer();}
bool Receive_Optional_Packet_TB(void* packet,void* self){return self?static_cast<net::Sequencer*>(self)->Receive(static_cast<PacketClass*>(packet)):false;}
bool Receive_Sequenced_Packet_SP(void* self,void* packet){return static_cast<net::Sequencer*>(self)->Receive(static_cast<PacketClass*>(packet));}
void Handle_Peer_Stop_SZ(void* handler,void* self,const void* address){if(self)static_cast<net::Sequencer*>(self)->Unreachable(handler,address);}
void Unreachable_Port_Callback_SU(void* self,void* handler,const void* address){static_cast<net::Sequencer*>(self)->Unreachable(handler,address);}
std::uint32_t Queue_Reliable_Packet_SU(void* self,void* packet,std::uint8_t* blocked){return static_cast<net::Sequencer*>(self)->Queue_Reliable(static_cast<PacketClass*>(packet),blocked);}
std::uint32_t Send_Reliable_Fragmented_SR(void* self,void* packet,std::uint8_t* blocked){return static_cast<net::Sequencer*>(self)->Send_Fragmented(static_cast<PacketClass*>(packet),blocked);}
void Service_Packets_SH(void* self){static_cast<net::Sequencer*>(self)->Service();}
bool Send_Connection_Packet_SJ(void* self,void* packet){return static_cast<net::Sequencer*>(self)->Send_Ack(static_cast<PacketClass*>(packet));}
bool Send_Code_Packet_SQ(void* self,std::uint32_t sequence){return static_cast<net::Sequencer*>(self)->Send_Code(sequence);}
bool Queue_Completed_Packet_MW(void* self,void* packet){return static_cast<net::Sequencer*>(self)->Queue_Ack(static_cast<PacketClass*>(packet));}
bool Clear_Record_Time_MN(void* self,void* packet){return static_cast<net::Sequencer*>(self)->Clear_Send_Time(static_cast<PacketClass*>(packet));}
void Set_Pointer_Pair_SD(void* self,void* callback,void* context){auto& s=*static_cast<net::Sequencer*>(self);s.Callback=reinterpret_cast<std::uint8_t(*)(std::uint32_t,void*)>(callback);s.Context=context;}
std::int32_t Remaining_Count_60_64(void* self){auto& s=*static_cast<net::Sequencer*>(self);return s.Now && s.LastState?std::bit_cast<std::int32_t>(s.Now-s.LastState):0;}
}
namespace { std::uint32_t Timeout(void* self){return static_cast<net::Sequencer*>(self)->Timeout;} }
REIMPL_REPLACE(0x14023c430,leaf::Construct_Packet_Sequencer_SZ);
REIMPL_REPLACE(0x14023c5a0,leaf::Destroy_Callback_Owner_OZ);
REIMPL_REPLACE(0x14023c630,leaf::Receive_Optional_Packet_TB);
REIMPL_REPLACE(0x14023c650,leaf::Receive_Sequenced_Packet_SP);
REIMPL_REPLACE(0x14023c8a0,leaf::Handle_Peer_Stop_SZ);
REIMPL_REPLACE(0x14023c910,leaf::Unreachable_Port_Callback_SU);
REIMPL_REPLACE(0x14023c9a0,leaf::Queue_Reliable_Packet_SU);
REIMPL_REPLACE(0x14023d370,leaf::Send_Reliable_Fragmented_SR);
REIMPL_REPLACE(0x14023ccc0,leaf::Service_Packets_SH);
REIMPL_REPLACE(0x14023d060,leaf::Send_Connection_Packet_SJ);
REIMPL_REPLACE(0x14023d110,leaf::Send_Code_Packet_SQ);
REIMPL_REPLACE(0x14023d1b0,leaf::Queue_Completed_Packet_MW);
REIMPL_REPLACE(0x14023d290,leaf::Clear_Record_Time_MN);
REIMPL_REPLACE(0x14023c980,leaf::Set_Pointer_Pair_SD);
REIMPL_REPLACE(0x14023d030,Timeout);
REIMPL_REPLACE(0x14023d040,leaf::Remaining_Count_60_64);
