#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
using Singleton_Registry_Vector=game_stl::Vector<void*>;
// Borrowed holder addresses, not owned instances. Storage cleanup does not call
// holder release methods. Explicit shutdown retains its individual call order.
Singleton_Registry_Vector& Singleton_Registry();
const Singleton_Registry_Vector& Peek_Singleton_Registry() noexcept;
void Destroy_Singleton_Registry() noexcept;
std::int32_t Register_Singleton_Registry_Exit();
void* Append_Singleton_Registration(Singleton_Registry_Vector& registry,void* holder);
void* Append_Singleton_Holder(void* holder);
bool Remove_Singleton_Registration(Singleton_Registry_Vector& registry,void* holder) noexcept;
bool Remove_Singleton_Holder(void* holder) noexcept;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Observe_Singleton_Registration_Allocation(void(*observer)()) noexcept;}
#endif
}
