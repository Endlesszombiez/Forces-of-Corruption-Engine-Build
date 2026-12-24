#pragma once
#include "game/net/rate_budget.hpp"
#include "game/net/callbacks.hpp"
#include <atomic>
namespace net {
struct MutexPair { HANDLE Handle=nullptr; const char* Owner=nullptr; };
// ABI view of the existing PacketHandler storage, not a complete handler.
struct PacketSenderView {
    unsigned char Prefix[0x98]{};
    void* Transport=nullptr;
    unsigned char Reserved[0x30]{};
    MutexPair Mutex;
    RateBudget* Budget=nullptr;
    CallbackPairs Errors;
};
static_assert(offsetof(PacketSenderView,Mutex)==0xd0 && offsetof(PacketSenderView,Budget)==0xe0);
static_assert(offsetof(PacketSenderView,Errors)==0xe8);
std::atomic<std::uint8_t>& Packet_Trace_Flag() noexcept;
}
namespace leaf {
void* Create_Mutex_Handle_Pair(void* self);
void Close_Handle_Pair(void* self);
void Call_Handler_Table_With_Item(void* self,std::uint64_t address);
bool Send_Raw_Packet_SU(void* self,void* data,std::int32_t length,void* address,std::int32_t* error);
bool Send_Packet_With_Rate_Limit_BS(void* self,void* packet,std::uint8_t* would_block,std::uint8_t force);
}
