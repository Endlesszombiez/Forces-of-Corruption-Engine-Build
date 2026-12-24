#pragma once
#include <cstdint>
#include <span>
namespace foundation {
struct Behavior_Registration {const char* Name;std::uintptr_t Factory_Identity;bool(*Accepts)(std::int32_t);bool(*Predicate)(void*);};
static_assert(sizeof(Behavior_Registration)==0x20);
std::span<const Behavior_Registration,117> Behavior_Registrations() noexcept;
// Factory identities never resolve through the original executable. The native
// factory body may still depend on image-backed constructors/vtables, separately inventoried.
void* Create_Registered_Behavior(const Behavior_Registration&);
bool Automatic_Starship_Combatant(void*);
}
