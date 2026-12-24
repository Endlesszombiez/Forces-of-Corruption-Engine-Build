#pragma once
#include <cstdint>
namespace engine::graphics {
struct Texture_References {void* Methods;void** Data;std::int32_t Count;std::uint32_t Flags;};
static_assert(sizeof(Texture_References)==0x18);
void Install_Texture_Reference_Table(void*) noexcept;
void Initialize_Texture_References(Texture_References&) noexcept;
std::uintptr_t Tidy_Texture_References(void*);
void Resize_Texture_References(void*,std::int32_t,std::uint8_t set_count,std::uint8_t copy_old);
void* Delete_Texture_References(void*,std::uint32_t);
}
