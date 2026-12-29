#include "game/simulation/type_index.hpp"
#include "game/modes/threat_cells.hpp"
#include "game/net/packet_pool.hpp"
#include "game/net/packet_backing.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <cstdlib>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>

namespace {
using Node = MultiLinkedListNode;
PacketClass* packet_from_member(void* member) noexcept {
    return member ? reinterpret_cast<PacketClass*>(static_cast<unsigned char*>(member) - 0x50) : nullptr;
}
void validate_size(int bytes) {
    if (bytes < 0 || bytes > (std::numeric_limits<int>::max)() / 8)
        throw std::invalid_argument("Invalid packet pool buffer size");
}
class PoolLock {
    CRITICAL_SECTION* Lock;
public:
    explicit PoolLock(CRITICAL_SECTION& lock) noexcept : Lock(&lock) { EnterCriticalSection(Lock); }
    ~PoolLock() { LeaveCriticalSection(Lock); }
};
void reset_for_return(PacketClass& packet) noexcept {
    packet.Write_Position = 0; packet.Read_Position = 0;
    // Receive narrows the readable region to wire bytes; reuse restores capacity.
    packet.Read_Limit = packet.BufferBytes * 8;
    packet.Length = 0; packet.Kind = 1; packet.Field7c = 0;
    packet.Sequence = net::kPacketSequenceSentinel; packet.Flag = 0;
    packet.Field88 = 0; packet.Field8c = 0; packet.Field94 = 0; packet.Checksum = 0;
    // CompletedAt, tags, saved cursors and payload bytes survive the recovered reset.
}
}
bool net::Attach_Membership(void* list, void* object, bool unique) {
    if (!list || !object) throw std::invalid_argument("Null membership owner or member");
    auto& owner = *static_cast<MembershipListLayout*>(list);
    auto& member = *static_cast<MultiLinkedListMember*>(object);
    if (unique) for (auto* node = member.Chain; node; node = node->ChainNext)
        if (node->Owner == list) return false;
    if (owner.Count == (std::numeric_limits<std::uint32_t>::max)()) throw std::length_error("Membership count overflow");
    auto* node = static_cast<Node*>(foundation::Allocate(sizeof(Node)));
    node->Reserved18 = object; node->ChainNext = member.Chain; node->Owner = list;
    engine::modes::Threat_Cells::Invalidate(list);
    engine::simulation::Membership_Changed(list);
    node->RingPrev = &owner.Sentinel; node->RingNext = owner.Sentinel.RingNext;
    node->RingNext->RingPrev = node; owner.Sentinel.RingNext = node;
    member.Chain = node; ++owner.Count; owner.Cache = -999;
    return true;
}
void* net::Detach_Membership(void* list, void* object) noexcept {
    if (!list || !object) return nullptr;
    auto& member = *static_cast<MultiLinkedListMember*>(object);
    auto** slot = &member.Chain;
    while (*slot && (*slot)->Owner != list) slot = &(*slot)->ChainNext;
    if (!*slot) return nullptr;
    auto* node = *slot;
    if(membership::Before_Unlink)membership::Before_Unlink(node->Owner);
    engine::modes::Threat_Cells::Invalidate(list);
    engine::simulation::Membership_Changed(list);
    *slot = node->ChainNext;
    node->RingPrev->RingNext = node->RingNext;
    node->RingNext->RingPrev = node->RingPrev;
    auto& owner = *static_cast<MembershipListLayout*>(list);
    --owner.Count; owner.Cache = -999;
    const auto token = reinterpret_cast<std::uintptr_t>(node);
    foundation::Deallocate(node);
    return reinterpret_cast<void*>(token); // Recovered success token; never dereference.
}
void* net::Take_Membership(void* list, void** removed) {
    auto& owner = *static_cast<MembershipListLayout*>(list);
    auto* node = owner.Sentinel.RingNext;
    if (node == &owner.Sentinel) return nullptr;
    auto* member = node->Reserved18;
    *removed = Detach_Membership(list, member);
    return member;
}
net::PacketReferenceList::PacketReferenceList() noexcept
    : Sentinel{}, Count(0), Growth(1), Cache(-999), Padding(0), Tail(nullptr) {
    Sentinel.RingPrev = Sentinel.RingNext = &Sentinel;
}
net::PacketReferenceList::~PacketReferenceList() { Clear(); }
bool net::PacketReferenceList::Add(PacketClass* packet) {
    if (!Attach_Membership(this, static_cast<MultiLinkedListMember*>(packet), true)) return false;
    packet->AddRef(); return true;
}
bool net::PacketReferenceList::Remove(PacketClass* packet) noexcept {
    if (!Detach_Membership(this, static_cast<MultiLinkedListMember*>(packet))) return false;
    packet->Release(); return true;
}
PacketClass* net::PacketReferenceList::First() const noexcept {
    return Sentinel.RingNext == &Sentinel ? nullptr : packet_from_member(Sentinel.RingNext->Reserved18);
}
void net::PacketReferenceList::Clear() noexcept {
    while (Count) { auto* packet = First(); Remove(packet); }
}
void net::PacketReferenceList::Transfer_From(PacketReferenceList& source) noexcept {
    if (!source.Count) return;
    // Destination is empty after pool Clear. Keep member chains and node addresses.
    Sentinel.RingPrev = source.Sentinel.RingPrev; Sentinel.RingNext = source.Sentinel.RingNext;
    Sentinel.RingPrev->RingNext = &Sentinel; Sentinel.RingNext->RingPrev = &Sentinel;
    for (auto* node = Sentinel.RingPrev; node != &Sentinel; node = node->RingPrev) node->Owner = this;
    Count = source.Count; Cache = -999;
    source.Sentinel.RingPrev = source.Sentinel.RingNext = &source.Sentinel;
    source.Count = 0; source.Cache = -999;
}
void net::PacketReferenceList::Append_From(PacketReferenceList& source) noexcept {
    if (!source.Count) return;
    if (!Count) { Transfer_From(source); return; }
    for (auto* node=source.Sentinel.RingPrev;node!=&source.Sentinel;node=node->RingPrev) node->Owner=this;
    auto* first=source.Sentinel.RingPrev; auto* last=source.Sentinel.RingNext;
    Sentinel.RingNext->RingPrev=first; first->RingNext=Sentinel.RingNext;
    last->RingPrev=&Sentinel; Sentinel.RingNext=last;
    Count+=source.Count; Cache=-999;
    source.Sentinel.RingPrev=source.Sentinel.RingNext=&source.Sentinel; source.Count=0; source.Cache=-999;
}
net::PacketPool::PacketPool() : PacketSize(0), Padding(0), Storage(nullptr) {
    // Register the backing service before this pool's lifetime, including static
    // pools. Pool's registry slot remains allocated across Clear/Resize.
    Bind_Packet_Backing(this, {});
    if (!InitializeCriticalSectionAndSpinCount(&Lock, 4000)) {
        Release_Packet_Backing(this); throw std::bad_alloc();
    }
}
net::PacketPool::~PacketPool() {
    Clear(); DeleteCriticalSection(&Lock); Release_Packet_Backing(this);
}
void net::PacketPool::Clear() {
    PoolLock guard(Lock);
    Free.Clear(); All.Clear(); Storage = nullptr;
    Reset_Packet_Backing(this);
}
void net::PacketPool::Resize(std::uint32_t count, int bytes) {
    validate_size(bytes);
    if (count > static_cast<unsigned>((std::numeric_limits<int>::max)())) throw std::length_error("Packet count exceeds signed range");
    const auto total = static_cast<std::size_t>(count) * static_cast<std::size_t>(bytes);
    PoolLock guard(Lock);
    auto backing = std::make_shared<PacketBacking>(total);
    PacketReferenceList staged_free, staged_all;
    for (std::uint32_t i = 0; i < count; ++i) {
        auto packet = std::unique_ptr<PacketClass>(new PacketClass(bytes, backing->Data + static_cast<std::size_t>(i) * bytes));
        Bind_Packet_Backing(packet.get(), backing);
        staged_all.Add(packet.get());
        auto* value = packet.release(); // staged_all owns the first reference.
        staged_free.Add(value);
    }
    // Everything that can allocate is complete. Clearing drops pool references;
    // external packet references retain the old slab through their backing records.
    Clear(); Bind_Packet_Backing(this, backing);
    Storage = backing->Data; PacketSize = bytes;
    Free.Transfer_From(staged_free); All.Transfer_From(staged_all);
}
PacketClass* net::PacketPool::Acquire(int bytes) {
    validate_size(bytes); PoolLock guard(Lock);
    if (bytes || !Free.Count) {
        auto packet = std::unique_ptr<PacketClass>(new PacketClass(bytes ? bytes : PacketSize));
        All.Add(packet.get()); auto* value = packet.release();
        try { Free.Add(value); }
        catch (...) { All.Remove(value); throw; }
    }
    auto* result = Free.First();
    Free.Remove(result); // All retains ownership; caller receives a borrowed handle.
    return result;
}
void net::PacketPool::Return(PacketClass* packet) {
    PoolLock guard(Lock);
    if (!packet) return;
    // A surviving same-sized packet can rejoin after resize. Retain it in both
    // lists so a free-list reference never becomes its only pool ownership.
    bool tracked = false;
    for (auto* node = packet->Chain; node; node = node->ChainNext) if (node->Owner == &All) { tracked = true; break; }
    if (packet->BufferBytes == PacketSize) {
        if (!tracked) All.Add(packet);
        try { Free.Add(packet); }
        catch (...) { if (!tracked) All.Remove(packet); throw; }
        reset_for_return(*packet);
    }
    else All.Remove(packet);
}
void net::PacketPool::Return_Batch(std::span<PacketClass* const> packets,void (*commit)(void*) noexcept,void* context) {
    PoolLock guard(Lock);
    PacketReferenceList keep, stagedAll, stagedFree;
    auto contains=[](const PacketReferenceList& list,PacketClass* packet) {
        for (auto* node=packet->Chain;node;node=node->ChainNext) if (node->Owner==&list) return true;
        return false;
    };
    for (auto* packet:packets) {
        if (!packet || !keep.Add(packet)) continue;
        if (packet->BufferBytes!=PacketSize) continue;
        if (!contains(All,packet)) stagedAll.Add(packet);
        if (!contains(Free,packet)) stagedFree.Add(packet);
    }
    const auto maximum=(std::numeric_limits<std::uint32_t>::max)();
    if (stagedAll.Count>maximum-All.Count || stagedFree.Count>maximum-Free.Count)
        throw std::length_error("Packet batch membership count overflow");
    // From here through queue commit, publication and release, nothing allocates.
    // keep retains queue-only/custom packets while the callback drops queue refs.
    if (commit) commit(context);
    All.Append_From(stagedAll); Free.Append_From(stagedFree);
    for (auto* packet:packets) if (packet) {
        if (packet->BufferBytes==PacketSize) reset_for_return(*packet);
        else All.Remove(packet);
    }
}
void net::PacketPool::Discard_Acquired(PacketClass* packet) noexcept {
    if (!packet) return;
    PoolLock guard(Lock); packet->AddRef();
    Free.Remove(packet); All.Remove(packet); packet->Release();
}
net::PacketPool* net::Primary_Packet_Pool() { static PacketPool pool; return &pool; }
void net::Return_Packet(void* pool, void* packet) { static_cast<PacketPool*>(pool)->Return(static_cast<PacketClass*>(packet)); }
void net::Shutdown_Primary_Packet_Pool() { Primary_Packet_Pool()->Clear(); }
int net::Initialize_Primary_Packet_Pool() { Primary_Packet_Pool(); return std::atexit(Shutdown_Primary_Packet_Pool); }

namespace leaf {
bool Attach_Intrusive_Membership_BP(void* list, void* member, std::uint8_t unique) { return net::Attach_Membership(list, member, unique != 0); }
void* Detach_Intrusive_Membership_BP(void* list, void* member) { return net::Detach_Membership(list, member); }
void* Take_First_Membership(void* list, void** removed) { return net::Take_Membership(list, removed); }
void* Construct_Packet_Queue_MB(void* self) { return ::new (self) net::PacketPool; }
void* Destroy_Packet_Owner_TY(void* self) { static_cast<net::PacketPool*>(self)->~PacketPool(); return self; }
void Resize_Packet_Pool_NU(void* self, std::uint32_t count, std::int32_t bytes) { static_cast<net::PacketPool*>(self)->Resize(count, bytes); }
void Clear_Packet_Pool_PF(void* self) { static_cast<net::PacketPool*>(self)->Clear(); }
void* Acquire_Packet_PO(void* self, std::int32_t bytes) { return static_cast<net::PacketPool*>(self)->Acquire(bytes); }
void* Destroy_Packet_Reference_List_ST(void* self) { static_cast<net::PacketReferenceList*>(self)->~PacketReferenceList(); return self; }
void Destroy_Packet_Lists_ADD() { net::Shutdown_Primary_Packet_Pool(); }
void Init_Object_Fields_70(void* self) { reset_for_return(*static_cast<PacketClass*>(self)); }
}
namespace leaf_f {
void Remove_Keyed_Member(KeyedMemberOwner* pool, KeyedMemberObject* packet) { net::Return_Packet(pool, packet); }
}
namespace {
void* Delete_Packet_List(void* self, unsigned flags) {
    leaf::Destroy_Packet_Reference_List_ST(self); if (flags & 1) foundation::Deallocate(self); return self;
}
void* First_Packet(void* self) { return static_cast<net::PacketReferenceList*>(self)->First(); }
}
REIMPL_REPLACE(0x14020a9b0, leaf::Attach_Intrusive_Membership_BP);
REIMPL_REPLACE(0x14020abe0, leaf::Detach_Intrusive_Membership_BP);
REIMPL_REPLACE(0x14020ac80, leaf::Take_First_Membership);
REIMPL_REPLACE(0x140208ff0, leaf::Construct_Packet_Queue_MB);
REIMPL_REPLACE(0x1402090b0, leaf::Destroy_Packet_Owner_TY);
REIMPL_REPLACE(0x1402090f0, leaf::Resize_Packet_Pool_NU);
REIMPL_REPLACE(0x1402092c0, leaf::Clear_Packet_Pool_PF);
REIMPL_REPLACE(0x1402093c0, leaf::Acquire_Packet_PO);
REIMPL_REPLACE(0x140209540, leaf_f::Remove_Keyed_Member);
REIMPL_REPLACE(0x1402095d0, leaf::Destroy_Packet_Reference_List_ST);
REIMPL_REPLACE(0x140209630, Delete_Packet_List);
REIMPL_REPLACE(0x140209670, First_Packet);
REIMPL_REPLACE(0x14023be00, leaf::Init_Object_Fields_70);
REIMPL_REPLACE(0x140014b60, net::Initialize_Primary_Packet_Pool);
REIMPL_REPLACE(0x1407ed270, leaf::Destroy_Packet_Lists_ADD);
