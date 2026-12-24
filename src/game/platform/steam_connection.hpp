#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::steam {
struct Connection { void* Table;void* Socket;void* Implementation; };
struct Connection_Holder { void* Table;Connection* Instance; };
static_assert(sizeof(Connection)==0x18 && offsetof(Connection,Socket)==8 && offsetof(Connection,Implementation)==0x10);
static_assert(sizeof(Connection_Holder)==0x10 && offsetof(Connection_Holder,Instance)==8);
void* Construct_Connection(void*);
void* Destroy_Connection(void*,std::uint32_t flags);
std::uintptr_t Clear_Connection_Holder(void*);
void* Destroy_Connection_Holder(void*,std::uint32_t flags);
Connection_Holder& Shared_Connection_Holder();
Connection* Get_Connection();
void Reset_Connection_Holder_Table();
// Register after SDK/network setup so late exit cleanup runs before those services.
void Arm_Connection_Exit_Cleanup();
void Disconnect_Connection(void*,std::uintptr_t rdx=0,std::uintptr_t r8=0,std::uintptr_t r9=0);
void Shutdown_Connection(void*,bool enabled,void(*release_api)());
}
