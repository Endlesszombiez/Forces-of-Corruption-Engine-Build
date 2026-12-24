#include "game/net/packet_chain.hpp"
#include "game/net/packet_filter.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <climits>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>
namespace {
struct FreeNode { void operator()(net::PacketQueueNode* p) const noexcept { foundation::Deallocate(p); } };
using NodeOwner=std::unique_ptr<net::PacketQueueNode,FreeNode>;
NodeOwner node() { return NodeOwner(static_cast<net::PacketQueueNode*>(foundation::Allocate(sizeof(net::PacketQueueNode)))); }
class Lock {
    CRITICAL_SECTION& Value;
public:
    explicit Lock(CRITICAL_SECTION& value):Value(value) { EnterCriticalSection(&Value); }
    ~Lock() { LeaveCriticalSection(&Value); }
};
bool readable(const PacketClass* packet) {
    return packet && packet->Storage && packet->Buffer==packet->Storage && packet->Length>=0 &&
        packet->Length<=packet->BufferBytes && packet->BufferBytes<=INT_MAX/8 &&
        packet->Read_Position>=0 && packet->Read_Position<packet->Length*8 &&
        packet->Read_Position<packet->Read_Limit;
}
// A bounded read view leaves source cursors and their FIFO saved queues intact.
// Received length bounds every read even when the original stream limit is capacity.
void read_view(BitStreamClass& stream,const PacketClass& packet) {
    stream.Read_Position=packet.Read_Position;
    // Read_Bits uses an exclusive endpoint. +1 permits an exact received-byte
    // endpoint, while retaining any stricter limit supplied by the stream.
    stream.Read_Limit=(std::min)(packet.Read_Limit,packet.Length*8+1);
}
bool prefix(BitStreamClass& stream,unsigned subtype) {
    return stream.Can_Read_Bits(40) &&
        net::Consume_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Fragment),&stream) && stream.Read_Bits(8)==subtype;
}
struct Piece { PacketClass* Packet; int Cursor; int Bytes; };
struct Plan { PacketClass* First=nullptr; std::uint32_t Last=0,Bytes=0; std::vector<Piece> Pieces; };
bool plan(const net::PacketChainView& chain,Plan& result) {
    const auto& queue=chain.Incoming;
    if (!queue.Head || !queue.Count || queue.Head->Next==queue.Head) return false;
    auto* firstNode=queue.Head->Next;
    auto* first=firstNode->Packet;
    if (!readable(first) || first->Sequence!=chain.Expected) return false;
    BitStreamClass header(first->Storage,0); read_view(header,*first);
    if (!prefix(header,0) || !header.Can_Read_Bits(96)) return false;
    const auto last=header.Read_Bits(32), bytes=header.Read_Bits(32), sourceBits=header.Read_Bits(32);
    // Sequence rollover is not implemented by the recovered sender/receiver.
    if (last<=first->Sequence || std::uint64_t(last)-first->Sequence>=queue.Count ||
        bytes>static_cast<unsigned>(INT_MAX/8-32) ||
        (std::uint64_t(sourceBits)+7)/8!=bytes || sourceBits<static_cast<unsigned>(first->Read_Position)) return false;
    std::uint64_t total=0;
    auto* previous=firstNode;
    auto* part=firstNode->Next;
    for (std::uint64_t sequence=std::uint64_t(first->Sequence)+1;sequence<=last;++sequence) {
        if (!part || part==queue.Head || part->Prev!=previous || !readable(part->Packet) || part->Packet->Sequence!=sequence) return false;
        auto* packet=part->Packet; BitStreamClass view(packet->Storage,0); read_view(view,*packet);
        if (!prefix(view,1)) return false;
        const int partBytes=(packet->Length*8-view.Read_Position)/8;
        if (!view.Can_Read_Bits(partBytes*8) || total+partBytes>bytes) return false;
        result.Pieces.push_back({packet,view.Read_Position,partBytes});
        total+=partBytes; previous=part; part=part->Next;
    }
    if (total!=bytes || !part || part->Prev!=previous) return false;
    result.First=first; result.Last=last; result.Bytes=bytes; return true;
}
void link(net::PacketQueue& queue,net::PacketQueueNode* before,net::PacketQueueNode* value,PacketClass* packet) noexcept {
    value->Packet=packet; packet->AddRef();
    value->Next=before; value->Prev=before->Prev;
    before->Prev->Next=value; before->Prev=value; ++queue.Count;
}
}
void net::PacketQueue::Initialize() {
    auto value=node(); value->Next=value->Prev=value.get(); value->Packet=nullptr;
    Head=value.release(); Count=0;
}
void net::PacketQueue::Insert_Before(PacketQueueNode* before,PacketClass* packet) {
    if (!Head || !before || !packet) throw std::invalid_argument("Null packet queue insertion");
    if (Count>=SIZE_MAX/sizeof(PacketQueueNode)) throw std::length_error("Packet queue capacity exceeded");
    auto value=node(); link(*this,before,value.get(),packet); value.release();
}
void net::PacketQueue::Pop_Front() noexcept {
    if (!Head || Head->Next==Head) return;
    Erase(Head->Next);
}
void net::PacketQueue::Erase(PacketQueueNode* old) noexcept {
    old->Prev->Next=old->Next;old->Next->Prev=old->Prev;--Count;
    if (old->Packet) old->Packet->Release(); foundation::Deallocate(old);
}
void net::PacketQueue::Clear() noexcept { if (Head) while (Head->Next!=Head) Pop_Front(); Count=0; }
void net::PacketQueue::Destroy() noexcept { Clear(); foundation::Deallocate(Head); Head=nullptr; }
void net::Initialize_Packet_Queues(void* first,unsigned count) {
    auto* queues=static_cast<PacketQueue*>(first); unsigned initialized=0;
    try { for (;initialized<count;++initialized) queues[initialized].Initialize(); }
    catch (...) { while (initialized) queues[--initialized].Destroy(); throw; }
}
bool net::Packet_Stream_Matches(const PacketChainView& chain) {
    const auto& queue=chain.Incoming;
    if (!queue.Head || !queue.Count || queue.Head->Next==queue.Head) return false;
    auto* packet=queue.Head->Next->Packet;
    if (!readable(packet) || packet->Sequence!=chain.Expected) return false;
    BitStreamClass view(packet->Storage,0); read_view(view,*packet);
    return Peek_Packet_Filter(Packet_Filter(PacketFilterId::Fragment),&view);
}
bool net::Packet_Chain_Complete(const PacketChainView& chain) { Plan value; return plan(chain,value); }
PacketClass* net::Reassemble_Packet(PacketChainView& chain,bool requeue,PacketPool& pool) {
    Plan value; if (!plan(chain,value)) return nullptr;
    // All input validation and requeue-node allocation precede queue changes.
    NodeOwner queued=requeue?node():NodeOwner{};
    auto* output=pool.Acquire(static_cast<int>(value.Bytes)+32);
    try {
        output->Reset(); output->Kind=0; output->Sequence=value.First->Sequence;
        output->Field94=value.First->Field94;
        std::memcpy(&output->TagValue,&value.First->TagValue,8);
        output->Length=static_cast<int>(value.Bytes); output->Read_Position=value.First->Read_Position;
        int offset=0;
        for (const auto& piece:value.Pieces) {
            BitStreamClass view(piece.Packet->Storage,0); read_view(view,*piece.Packet); view.Read_Position=piece.Cursor;
            view.Read_Bit_Block(output->Storage+offset,piece.Bytes*8); offset+=piece.Bytes;
        }
        std::vector<PacketClass*> inputs; inputs.reserve(value.Pieces.size()+1);
        inputs.push_back(value.First); for (const auto& piece:value.Pieces) inputs.push_back(piece.Packet);
        struct Commit { PacketChainView& Chain; PacketClass* Output; NodeOwner& Queued; std::size_t Count; bool Requeue; };
        Commit context{chain,output,queued,inputs.size(),requeue};
        pool.Return_Batch(inputs,[](void* opaque) noexcept {
            auto& c=*static_cast<Commit*>(opaque);
            for (std::size_t i=0;i<c.Count;++i) { c.Chain.Incoming.Pop_Front(); ++c.Chain.Expected; }
            if (c.Requeue) {
                --c.Chain.Expected; c.Output->Sequence=c.Chain.Expected;
                link(c.Chain.Incoming,c.Chain.Incoming.Head->Next,c.Queued.get(),c.Output); c.Queued.release();
            }
        },&context);
        return output; // Borrowed from the pool; requeue also retains one reference.
    } catch (...) {
        // Return_Batch cannot fail after invoking its nonallocating commit.
        pool.Discard_Acquired(output);
        throw;
    }
}
std::uintptr_t net::Insert_Sequenced_Packet(void* object,void* packet) {
    auto& chain=*static_cast<PacketChainView*>(object); Lock guard(chain.Lock);
    auto* value=static_cast<PacketClass*>(packet);
    if (!value || value->Sequence<chain.Expected) return 0;
    auto* head=chain.Incoming.Head; auto* before=head->Next;
    for (;before!=head;before=before->Next) {
        if (before->Packet->Sequence==value->Sequence) return 0;
        if (before->Packet->Sequence>value->Sequence) break;
    }
    chain.Incoming.Insert_Before(before,value); return 0;
}
namespace {
PacketClass* deliver(net::PacketChainView& chain,bool peek) {
    Lock guard(chain.Lock);
    auto& queue=chain.Incoming;
    if (!queue.Head || !queue.Count || queue.Head->Next==queue.Head) return nullptr;
    auto* first=queue.Head->Next->Packet;
    if (!first || first->Sequence!=chain.Expected) return nullptr;
    // An incomplete fragment header must remain queued until its body arrives.
    // It cannot be delivered as a normal gameplay packet.
    if (net::Packet_Stream_Matches(chain))
        return net::Reassemble_Packet(chain,peek,*net::Primary_Packet_Pool());
    if (!peek) { ++chain.Expected; queue.Pop_Front(); }
    return first; // Production receive packets retain their primary-pool reference.
}
}
namespace leaf {
void* Pop_Sequenced_Packet_BW(void* self) { return deliver(*static_cast<net::PacketChainView*>(self),false); }
void* Peek_Complete_Packet_SX(void* self) { return deliver(*static_cast<net::PacketChainView*>(self),true); }
bool Packet_Stream_Matches_LT(void* self) { return net::Packet_Stream_Matches(*static_cast<net::PacketChainView*>(self)); }
bool Packet_Chain_Complete_KQ(void* self) { return net::Packet_Chain_Complete(*static_cast<net::PacketChainView*>(self)); }
void* Reassemble_Packet_SS(void* self,std::uint8_t requeue) { return net::Reassemble_Packet(*static_cast<net::PacketChainView*>(self),requeue!=0,*net::Primary_Packet_Pool()); }
std::uintptr_t Insert_Sequenced_Packet_OH(void* self,void* packet) { return net::Insert_Sequenced_Packet(self,packet); }
void Pop_Packet_List_ML(void* self) { static_cast<net::PacketQueue*>(self)->Pop_Front(); }
}
REIMPL_REPLACE(0x14023d950,leaf::Packet_Stream_Matches_LT);
REIMPL_REPLACE(0x14023d9a0,leaf::Packet_Chain_Complete_KQ);
REIMPL_REPLACE(0x14023dab0,leaf::Reassemble_Packet_SS);
REIMPL_REPLACE(0x14023de60,leaf::Insert_Sequenced_Packet_OH);
REIMPL_REPLACE(0x14023e030,leaf::Pop_Packet_List_ML);
REIMPL_REPLACE(0x14023cb40,leaf::Pop_Sequenced_Packet_BW);
REIMPL_REPLACE(0x14023cc10,leaf::Peek_Complete_Packet_SX);
