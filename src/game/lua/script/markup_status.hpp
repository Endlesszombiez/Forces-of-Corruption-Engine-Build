#pragma once
#include <cstdint>
namespace engine::lua {
const void* Markup_Status_Type() noexcept;
const void* Markup_Status_Descriptor(void*);
void* New_Markup_Status(std::uint32_t);
void* Delete_Markup_Status(void*,std::uint32_t);
}
