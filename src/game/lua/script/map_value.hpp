#pragma once
#include <cstdint>
namespace engine::lua {
const void* Map_Type() noexcept;
void Initialize_Map_Header(void*) noexcept;
void* New_Map_Value();
void* Delete_Map_Value(void*,std::uint32_t flags);
}
