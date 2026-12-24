#include "game/net/packet_fragments.hpp"
#include "game/net/packet_filter.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>
net::FragmentBatch::FragmentBatch(PacketPool& pool):Pool(&pool) { Packets.Initialize(); }
net::FragmentBatch::FragmentBatch(FragmentBatch&& other) noexcept:Packets(other.Packets),Pool(other.Pool) { other.Packets={}; }
net::FragmentBatch::~FragmentBatch() {
    if (Packets.Head) {
        for (auto* n=Packets.Head->Next;n!=Packets.Head;n=n->Next) Pool->Discard_Acquired(n->Packet);
        Packets.Destroy();
    }
}
PacketClass* net::FragmentBatch::Acquire() {
    auto* result=Pool->Acquire();
    try { Packets.Push_Back(result); }
    catch (...) { Pool->Discard_Acquired(result); throw; }
    return result;
}
void net::FragmentBatch::Append_To(PacketQueue& outgoing) { Validate_Append(outgoing);Append_Prepared(outgoing); }
void net::FragmentBatch::Validate_Append(const PacketQueue& outgoing) const {
    if (!outgoing.Head) throw std::invalid_argument("Uninitialized outgoing packet queue");
    if (Packets.Count>(std::numeric_limits<std::uint64_t>::max)()-outgoing.Count)
        throw std::length_error("Outgoing packet count overflow");
}
void net::FragmentBatch::Append_Prepared(PacketQueue& outgoing) noexcept {
    if (!Packets.Count) return;
    auto* first=Packets.Head->Next; auto* last=Packets.Head->Prev;
    outgoing.Head->Prev->Next=first; first->Prev=outgoing.Head->Prev;
    last->Next=outgoing.Head; outgoing.Head->Prev=last; outgoing.Count+=Packets.Count;
    Packets.Head->Next=Packets.Head->Prev=Packets.Head; Packets.Count=0;
}
net::FragmentBatch net::Build_Fragment_Packets(PacketPool& pool,const PacketClass& source,std::uint64_t destination,std::uint32_t sequence) {
    if (!source.Storage || source.Buffer!=source.Storage || source.BufferBytes<0 ||
        source.BufferBytes>(std::numeric_limits<int>::max)()/8 || source.Write_Position<kPacketHeaderBits ||
        source.Write_Position>source.BufferBytes*8) throw std::invalid_argument("Invalid fragment source");
    FragmentBatch batch(pool);
    const int total=(source.Write_Position+7)/8;
    auto create=[&]() {
        if (sequence>=kPacketSequenceSentinel) throw std::out_of_range("Fragment sequence rollover requires sequencer reset");
        auto* packet=batch.Acquire(); packet->Reset(); packet->Kind=0; packet->Sequence=sequence++;
        std::memcpy(&packet->TagValue,&destination,8);
        if (!Write_Packet_Filter(Packet_Filter(PacketFilterId::Fragment),packet)) throw std::length_error("Packet too small for fragment prefix");
        return packet;
    };
    auto* header=create();
    if (!header->Can_Write_Bits(104)) throw std::length_error("Packet too small for fragment header");
    int offset=0;
    while (offset<total) {
        auto* body=create();
        if (!body->Write_Bits(1,8)) throw std::length_error("Packet too small for fragment subtype");
        const int bytes=(std::min)(total-offset,(body->Write_Limit-body->Write_Position-1)/8);
        if (bytes<=0) throw std::length_error("Packet has no fragment payload capacity");
        if (!body->Write_Bit_Block(source.Storage+offset,bytes*8)) throw std::length_error("Fragment payload does not fit");
        offset+=bytes; body->Length=(body->Write_Position+7)/8;
    }
    header->Write_Bits(0,8); header->Write_Bits(sequence-1,32);
    header->Write_Bits(static_cast<unsigned>(total),32); header->Write_Bits(static_cast<unsigned>(source.Write_Position),32);
    header->Length=(header->Write_Position+7)/8;
    return batch;
}
