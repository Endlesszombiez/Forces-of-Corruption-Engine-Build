#pragma once
#include "game/net/packet_sender.hpp"
#include "game/net/packet_chain.hpp"
namespace net {
// Receive-side ABI view; thread construction/start/stop are still separate.
struct PacketReceiverView {
    unsigned char Thread[0x28]{};
    CallbackPairs Raw, Packets;
    PacketQueue Incoming{};
    void* Transport=nullptr;
    std::uint64_t State=0;
    CRITICAL_SECTION Critical{};
    MutexPair Mutex;
    RateBudget* Budget=nullptr;
    CallbackPairs Errors;
};
static_assert(offsetof(PacketReceiverView,Incoming)==0x88);
static_assert(offsetof(PacketReceiverView,Transport)==0x98);
static_assert(offsetof(PacketReceiverView,Critical)==0xa8);
static_assert(offsetof(PacketReceiverView,Mutex)==0xd0);
static_assert(offsetof(PacketReceiverView,Errors)==0xe8 && sizeof(PacketReceiverView)==0x118);
inline constexpr unsigned kReceiveBatchLimit=1000;
bool Packet_Is_Recognized(PacketClass& packet);
}
namespace leaf {
void Service_Packets_SM(void* self);
void Drain_Keyed_Queue_OU(void* self);
bool Peek_Bits_Match_Record_Mask(void* self);
}
