#pragma once
#include "acquisition.hpp"
#include "runtime.hpp"
namespace engine::signals {
// Native engine-wide registry;holder addresses are borrowed.
// Dispatcher holder,instance and both virtual tables are also native.
Pointer_Vector& Singleton_Registration_Vector();
Dispatcher_Holder& Signal_Dispatcher_Holder() noexcept;
std::uintptr_t Release_Dispatcher_Holder(void* holder);
void* Delete_Dispatcher_Holder(void* holder,std::uint32_t flags) noexcept;
// Recovered CRT exit restores the holder table only. Instance release is separate.
void Restore_Dispatcher_Holder_Table() noexcept;
std::int32_t Register_Dispatcher_Holder_Exit();
}
