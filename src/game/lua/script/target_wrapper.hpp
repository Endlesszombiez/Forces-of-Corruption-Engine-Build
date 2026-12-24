#pragma once
#include "game/lua/script/game_object_wrapper.hpp"
namespace engine::lua {
const void* Target_Wrapper_Type() noexcept;
Object_Wrapper_Cache& Target_Wrapper_Cache();
Object_Wrapper_Cache* Peek_Target_Wrapper_Cache() noexcept;
void Destroy_Target_Wrapper_Cache() noexcept;
void Remove_Target_Wrapper_Token(void*) noexcept;
void* New_Target_Wrapper(std::uint32_t type);
void* Delete_Target_Wrapper(void*,std::uint32_t flags);
void* Wrap_Target(void* target,void* script,std::uint8_t flag);
std::uintptr_t Invalidate_Target_Wrapper(void* listener,void* generator);
bool Target_Wrapper_Equals(void*,void*);
}
