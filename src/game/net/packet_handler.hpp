#pragma once
#include "game/net/packet_receiver.hpp"
#include "game/threading/thread.hpp"
namespace net {
std::atomic<std::uint8_t>& Network_Pause_Flag() noexcept;
void Set_Handler_Budget(void* self,RateBudget* budget);
inline engine::threading::Thread& Handler_Thread(void* self){return *static_cast<engine::threading::Thread*>(self);}
}
namespace leaf {
void* Construct_Packet_Handler_PN(void*,const char*);
void* Destroy_Packet_Handler_TJ(void*);
void Shutdown_Packet_Handler_TY(void*);
void* Pop_Received_Packet_MO(void*);
std::uint32_t Initialize_Packet_Handler_ST(void*,std::uint16_t,std::uint8_t);
bool Rebind_Packet_Handler_TN(void*,std::uint16_t);
bool Rebind_Packet_Handler_TH(void*,void**);
std::uint32_t Packet_Thread_Loop_SS(void*);
}
