#pragma once
#include "game/lua/script/game_object_wrapper.hpp"
namespace engine::lua {
Object_Wrapper_Cache& Player_Wrapper_Cache();
Object_Wrapper_Cache* Peek_Player_Wrapper_Cache() noexcept;
void Destroy_Player_Wrapper_Cache() noexcept;
const void* Player_Wrapper_Type() noexcept;
bool Player_Wrapper_Equals(void*,void*);
void* Construct_Player_Wrapper(void*);
void* New_Player_Wrapper(std::uint32_t type);
void* Delete_Player_Wrapper(void*,std::uint32_t flags);
void* Wrap_Player(void* type,void* script);
}

namespace leaf {std::uint32_t Player_Enable_As_Actor_HX(void*,void*);}
