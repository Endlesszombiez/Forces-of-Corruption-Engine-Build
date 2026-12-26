#pragma once
#include <cstdint>
namespace engine::ai {
void* Construct_Planet_Target_Header(void* self,void* borrowed_owner);
std::uint32_t Trace_Planet_Id(const void* target) noexcept;
// Returns the borrowed perception target for this planet, independent of registry order.
void* Find_Planet_Target(void* const* first,void* const* last,const void* planet) noexcept;
void Install_Planet_Target_Tables(void* self) noexcept;
void Install_Planet_Reachability_Table(void* self) noexcept;
void* Delete_Planet_Target_Listener(void* listener,std::uint32_t flags);
}
