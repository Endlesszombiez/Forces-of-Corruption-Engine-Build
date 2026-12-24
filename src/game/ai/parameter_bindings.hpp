#pragma once
#include <cstdint>
namespace engine::ai {
void Install_Parameter_Bindings_Table(void*) noexcept;
// The shared table belongs to the 0x58-byte base. Extended 0x78-byte locals
// retain their borrowed context/range fields and use nondeleting cleanup.
void* Delete_Parameter_Bindings(void*, std::uint32_t);
void Destroy_Parameter_Bindings_Map(void*);
}
