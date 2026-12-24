#pragma once
#include <cstdint>
namespace gameobject {
using Removal_Callback=void(*)(void*);
// Original callback-vector layout; callbacks and their targets are borrowed.
struct Removal_Callback_State {void* Table;Removal_Callback* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Removal_Callback_State)==0x18);
Removal_Callback_State& Removal_Callbacks();
void Destroy_Removal_Callback_Vector(void*);
void* Delete_Removal_Callback_Vector(void*,std::uint32_t);
void Shutdown_Removal_Callbacks() noexcept;
void Dispatch_Removal_Callbacks(void*);
Removal_Callback Gameplay_UI_Removal_Callback() noexcept;
}
