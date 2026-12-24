#pragma once
#include "game/net/packet_pool.hpp"
namespace net {
struct PacketQueueNode { PacketQueueNode* Next; PacketQueueNode* Prev; PacketClass* Packet; };
// Same two-word list ABI used by the sequencer. Initialization/destruction are
// explicit because recovered owners construct their fields in raw storage.
struct PacketQueue {
    PacketQueueNode* Head;
    std::uint64_t Count;
    void Initialize();
    void Clear() noexcept;
    void Destroy() noexcept;
    void Insert_Before(PacketQueueNode* before, PacketClass* packet);
    void Push_Back(PacketClass* packet) { Insert_Before(Head,packet); }
    void Push_Front(PacketClass* packet) { Insert_Before(Head->Next,packet); }
    void Erase(PacketQueueNode* node) noexcept; // Node must belong to this queue.
    void Pop_Front() noexcept; // Releases queue ownership, not pool ownership.
};
struct PacketChainView {
    std::uint8_t Prefix[0x20];
    PacketQueue Incoming;
    std::uint8_t Fields30[0x3c];
    std::uint32_t Expected;
    std::uint8_t Fields70[0x20];
    CRITICAL_SECTION Lock;
};
void Initialize_Packet_Queues(void* first, unsigned count);
bool Packet_Stream_Matches(const PacketChainView& chain);
bool Packet_Chain_Complete(const PacketChainView& chain);
PacketClass* Reassemble_Packet(PacketChainView& chain, bool requeue, PacketPool& pool);
std::uintptr_t Insert_Sequenced_Packet(void* chain, void* packet);
}
static_assert(sizeof(net::PacketQueueNode)==0x18);
static_assert(sizeof(net::PacketQueue)==0x10);
static_assert(offsetof(net::PacketChainView,Incoming)==0x20);
static_assert(offsetof(net::PacketChainView,Expected)==0x6c);
static_assert(offsetof(net::PacketChainView,Lock)==0x90);
