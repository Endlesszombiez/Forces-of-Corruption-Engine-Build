#pragma once
#include "game_object_wrapper.hpp"
namespace engine::lua {
Object_Wrapper_Cache& Signal_Wrapper_Cache();
Object_Wrapper_Cache* Peek_Signal_Wrapper_Cache() noexcept;
void Destroy_Signal_Wrapper_Cache() noexcept;
void Remove_Signal_Wrapper_Token(void*) noexcept;
}
