#pragma once
#include <cstdint>
namespace events {
// Original globals are descriptor identities only: no original bytes are read.
void Initialize_Static_Factory(std::uintptr_t identity);
void Destroy_Static_Factory(std::uintptr_t identity);
template<std::uintptr_t Identity> void Initialize_Static_Factory_Entry() {
    Initialize_Static_Factory(Identity);
}
template<std::uintptr_t Identity> void Destroy_Static_Factory_Entry() {
    Destroy_Static_Factory(Identity);
}
}
