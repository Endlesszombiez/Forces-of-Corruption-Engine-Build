#include "game/core/folded_stubs.hpp"
// Trivial functions the linker folded into one copy (identical COMDAT
// folding), so a single address serves as a virtual method for hundreds of
// unrelated classes. They are replaced once here under generic names; each
// class's own source declares its method separately.
#include <cstdint>

#include "core/hook.hpp"

namespace folded {

// xor al, al: 1,483 vtable slots.
bool Return_False() { return false; }
REIMPL_REPLACE(0x14013b7d0, Return_False);
extern "C" void* Owned_Component_Method_14013b7d0() noexcept { return reinterpret_cast<void*>(&Return_False); }

// mov al, 1: 1,190 vtable slots.
bool Return_True() { return true; }
REIMPL_REPLACE(0x14017dc70, Return_True);
extern "C" void* Owned_Component_Method_14017dc70() noexcept { return reinterpret_cast<void*>(&Return_True); }

// xor eax, eax: 1,159 vtable slots (also RAMFileClass::Get_Date_Time).
std::uint32_t Return_Zero() { return 0; }
REIMPL_REPLACE(0x14017d070, Return_Zero);
extern "C" void* Owned_Component_Method_14017d070() noexcept { return reinterpret_cast<void*>(&Return_Zero); }

// mov eax, 0x18: vertex stride and Steam callback sizes.
std::uint32_t Return_24() { return 0x18; }
REIMPL_REPLACE(0x14007c050, Return_24);

// mov eax, 0x20.
std::uint32_t Return_32() { return 0x20; }
REIMPL_REPLACE(0x14007c060, Return_32);

// mov eax, 4.
std::uint32_t Return_4() { return 4; }
REIMPL_REPLACE(0x14001fc30, Return_4);

// mov eax, 0x10.
std::uint32_t Return_16() { return 0x10; }
REIMPL_REPLACE(0x14007c040, Return_16);

// mov eax, 0x1e: the update period of 10 behaviors, among others.
std::uint32_t Return_30() { return 0x1e; }
REIMPL_REPLACE(0x140436050, Return_30);

// mov eax, 0x3c.
std::uint32_t Return_60() { return 0x3c; }
REIMPL_REPLACE(0x14017d300, Return_60);

}  // namespace folded
