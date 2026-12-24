#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include <span>
namespace engine::modes {
using Ability_Factory=void*(*)();
struct Ability_Factory_Definition {const char* Name;std::uintptr_t Identity;};
std::span<const Ability_Factory_Definition> Ability_Factory_Definitions() noexcept;
Ability_Factory Existing_Ability_Factory(std::uintptr_t identity);
foundation::UInt32PointerMap* Ability_Factories();
int Initialize_Ability_Factories();
void Destroy_Ability_Factories() noexcept;
void Register_Ability_Factories();
void Register_Ability_Factory(const game_stl::String&,std::uint64_t factory);
void* Create_Named_Ability(const game_stl::String&,void* context);
}
