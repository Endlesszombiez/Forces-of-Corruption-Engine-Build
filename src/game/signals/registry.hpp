#pragma once
#include <cstddef>
#include "game/foundation/identity_map.hpp"
namespace engine::signals {
// Registry remains the inline0x40 map at dispatcher+8;other dispatcher fields
// and the singleton holder retain their current lifetime boundary.
struct Registry_View {void* VTable;foundation::IdentityMap Generators;};
static_assert(offsetof(Registry_View,Generators)==8 && sizeof(Registry_View)==0x48);
void Register_Generator(void* dispatcher,std::uintptr_t generator);
void Unregister_Generator(void* dispatcher,std::uint64_t generator) noexcept;
}
