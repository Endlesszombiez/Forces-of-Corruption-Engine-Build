#pragma once
#include "game/net/packet.hpp"
#include <windows.h>
#include <span>
namespace net {
// Recovered GenericMultiLinkedList layout. RingPrev is the original next link
// (+0); RingNext is previous (+8). Member::Chain is separate from the list ring.
struct MembershipListLayout {
    void* VTable;
    MultiLinkedListNode Sentinel;
    std::uint32_t Count, Growth;
    std::int32_t Cache;
    std::uint32_t Padding;
    void* Tail;
};
bool Attach_Membership(void* list, void* member, bool unique);
void* Detach_Membership(void* list, void* member) noexcept;
void* Take_Membership(void* list, void** removed);

class PacketReferenceList {
public:
    PacketReferenceList() noexcept;
    virtual ~PacketReferenceList();
    PacketReferenceList(const PacketReferenceList&) = delete;
    PacketReferenceList& operator=(const PacketReferenceList&) = delete;
    bool Add(PacketClass* packet);
    bool Remove(PacketClass* packet) noexcept;
    PacketClass* First() const noexcept;
    void Clear() noexcept;
    MultiLinkedListNode Sentinel;
    std::uint32_t Count, Growth;
    std::int32_t Cache;
    std::uint32_t Padding;
    void* Tail;
private:
    friend class PacketPool;
    void Transfer_From(PacketReferenceList& source) noexcept;
    void Append_From(PacketReferenceList& source) noexcept;
};
class PacketPool {
public:
    PacketPool();
    ~PacketPool();
    PacketPool(const PacketPool&) = delete;
    PacketPool& operator=(const PacketPool&) = delete;
    void Resize(std::uint32_t count, int bytes);
    PacketClass* Acquire(int bytes = 0);
    void Return(PacketClass* packet);
    // Prepare every membership before commit. Caller must hold queue ownership;
    // commit cannot allocate, throw or expose packets to concurrent pool users.
    void Return_Batch(std::span<PacketClass* const> packets, void (*commit)(void*) noexcept = nullptr, void* context = nullptr);
    // Abandon an acquired packet without allocating a free-list membership.
    void Discard_Acquired(PacketClass* packet) noexcept;
    void Clear();
    std::int32_t PacketSize;
    std::uint32_t Padding;
    PacketReferenceList Free, All;
    std::uint8_t* Storage;
    CRITICAL_SECTION Lock;
};
PacketPool* Primary_Packet_Pool();
void Return_Packet(void* pool, void* packet);
int Initialize_Primary_Packet_Pool();
void Shutdown_Primary_Packet_Pool();
}
static_assert(sizeof(net::MembershipListLayout) == 0x48);
static_assert(sizeof(net::PacketReferenceList) == 0x48);
static_assert(offsetof(net::PacketReferenceList, Sentinel) == 8);
static_assert(offsetof(net::PacketReferenceList, Count) == 0x30);
static_assert(offsetof(net::PacketReferenceList, Cache) == 0x38);
static_assert(offsetof(net::PacketPool, Free) == 8);
static_assert(offsetof(net::PacketPool, All) == 0x50);
static_assert(offsetof(net::PacketPool, Storage) == 0x98);
static_assert(offsetof(net::PacketPool, Lock) == 0xa0);
static_assert(sizeof(net::PacketPool) == 0xc8);
