#pragma once
#include "dispatcher_resources.hpp"
namespace engine::signals {
// Serialized acquisition against the existing singleton boundary. The registry
// stores the holder address,not the instance pointer. Publication occurs only
// after construction and registration succeed. Existing instances allocate nothing.
struct Dispatcher_Holder {void* VTable;void* Instance;};
static_assert(sizeof(Dispatcher_Holder)==0x10 && offsetof(Dispatcher_Holder,Instance)==8);
std::uintptr_t Reset_Dispatcher_Holder(void* holder,Pointer_Vector& registry);
void* Acquire_Dispatcher(void*& instance,Pointer_Vector& registry,void* holder);
}
