#pragma once
#include <cstdint>
namespace folded {
// Shared source owner of the original linker-folded constant true routine.
bool Return_True();
// Existing native AL/EAX constant owners; declaration-only exposure.
bool Return_False();
std::uint32_t Return_Zero();
}
