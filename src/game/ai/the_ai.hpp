#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::ai {
using The_AI_Delete=void*(*)(void*,std::uint32_t);
struct The_AI_State {const The_AI_Delete* Table;std::uint8_t Flags[4];std::int32_t State;};
struct The_AI_Holder_Table {std::uintptr_t(*Release)(void*);The_AI_Delete Destroy;};
struct The_AI_Holder {const The_AI_Holder_Table* Table;The_AI_State* Instance;};
static_assert(sizeof(The_AI_State)==0x10 && offsetof(The_AI_State,Flags)==8 && offsetof(The_AI_State,State)==0xc);
static_assert(sizeof(The_AI_Holder)==0x10 && offsetof(The_AI_Holder,Instance)==8);
const The_AI_Delete* The_AI_Table() noexcept;
// Thin AF wrapper: allocation and direct native adapter share its original body.
void* Construct_The_AI(void*);
void* Delete_The_AI(void*,std::uint32_t);
void* Delete_The_AI_Holder(void*,std::uint32_t);
The_AI_State* Get_The_AI();
The_AI_State* Peek_The_AI() noexcept;
The_AI_Holder& Shared_The_AI_Holder() noexcept;
void Reset_The_AI_Holder() noexcept;
void Destroy_The_AI();
std::int32_t Register_The_AI_Exit();
std::int32_t Register_The_AI_Holder_Exit();
std::uint32_t The_AI_Mode_Enabled(const void*,std::int32_t);
}
