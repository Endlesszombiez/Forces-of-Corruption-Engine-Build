#pragma once
#include "game/lua/script/game_object_wrapper.hpp"
namespace engine::lua {
Object_Wrapper_Cache& Type_Wrapper_Cache();
Object_Wrapper_Cache* Peek_Type_Wrapper_Cache() noexcept;
void Destroy_Type_Wrapper_Cache() noexcept;
const void* Type_Wrapper_Type() noexcept;
bool Type_Wrapper_Equals(void*,void*);
void* Construct_Type_Wrapper(void*);
void* New_Type_Wrapper(std::uint32_t type);
void* Delete_Type_Wrapper(void*,std::uint32_t flags);
void* Wrap_Type(void* type,void* script);
}
