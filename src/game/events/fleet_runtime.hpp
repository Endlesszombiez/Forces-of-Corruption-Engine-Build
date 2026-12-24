#pragma once
#include <cstdint>
#include "game/io/dynamic_vector.hpp"
class FleetManagementEventClass;
namespace events {
std::int32_t Initialize_Static_Fleet_Event();
FleetManagementEventClass* Peek_Static_Fleet_Event() noexcept;
void Shutdown_Static_Fleet_Event() noexcept;
// Shared pending landing IDs, formerly the original global at 0x140a172b0.
DynamicVectorClass<std::int32_t>* Pending_Landing_Unit_Ids() noexcept;
void Clear_Pending_Landing_Unit_Ids();
// Supply the pending ID to synchronous landing callbacks only for an accepted order.
// A paired landing keeps the source fleet until surface admission succeeds.
using Release_Company = bool (*)(void* fleet, void* unit);
bool Land_Company(void* transport, void* unit, void* planet, void* fleet = nullptr, Release_Company release = nullptr);
// AI and Lua issue the two halves of a surface transfer synchronously.
// Returns true only after the company has landed and signal 8 has fired.
bool Try_Land_From_Fleet(std::int32_t planet, std::int32_t fleet, std::int32_t unit, std::int32_t player);
const void* Fleet_Result_Type() noexcept;
void Install_Fleet_Result(void*) noexcept;
void* Delete_Fleet_Result(void*,std::uint32_t) noexcept;
std::uint32_t& Fleet_Name_Sequence() noexcept;
using Fleet_Notification=void(*)(void*);
Fleet_Notification& Fleet_Changed_Callback() noexcept;
}
