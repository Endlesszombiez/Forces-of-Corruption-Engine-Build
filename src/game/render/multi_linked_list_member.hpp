#pragma once
// MultiLinkedListMember (RTTI name): a 0x10-byte base subobject, vptr at +0 and
// the head of its chain at +8. The chain holds link nodes of 0x28 bytes. Each
// node sits in its owner's doubly linked ring (RingPrev at +0, RingNext at +8)
// and points at the owner (+0x20). Its own chain continues through ChainNext
// (+0x10). The owner keeps an int count at +0x30 and an int at +0x38 that the
// unlink path overwrites with 0xfffffc19.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"

// Native per-thread observation during callback delivery. No observer is installed
// outside delivery;the scope restores any previous observer during unwind.
namespace membership {
using Unlink_Observer=void(*)(void* owner) noexcept;
inline thread_local Unlink_Observer Before_Unlink=nullptr;
}

// One link between a MultiLinkedListMember chain and an owner's ring.
struct MultiLinkedListNode {
    MultiLinkedListNode* RingPrev;   // +0x00
    MultiLinkedListNode* RingNext;   // +0x08
    MultiLinkedListNode* ChainNext;  // +0x10
    void* Reserved18;                // +0x18 member object in generic-list nodes
    void* Owner;                     // +0x20
};

class MultiLinkedListMember {
public:
    static constexpr std::uintptr_t kVTable = 0x140818e68;

    // Slot 0: scalar deleting destructor. The body unlinks every node. The
    // delete flag frees the 0x10-byte object.
    MultiLinkedListMember() noexcept : Chain(nullptr) {}
    virtual ~MultiLinkedListMember();

    // 14020a820: unlinks and frees every node in the chain. Each node leaves
    // its owner's ring, the owner's count drops by one and the owner's +0x38
    // word becomes 0xfffffc19. Native virtual identity is retained.
    void Unlink_All();

    MultiLinkedListNode* Chain;   // +0x08 first link node, or null
};

static_assert(sizeof(MultiLinkedListNode) == 0x28);
static_assert(offsetof(MultiLinkedListNode, Owner) == 0x20);
static_assert(sizeof(MultiLinkedListMember) == 0x10);
static_assert(offsetof(MultiLinkedListMember, Chain) == 0x08);
