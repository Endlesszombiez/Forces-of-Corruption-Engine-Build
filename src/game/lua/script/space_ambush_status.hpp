#pragma once
#include <cstdint>
namespace engine::lua {
const void* Space_Ambush_Status_Type() noexcept;
const void* Space_Ambush_Status_Descriptor(void*);
void* Construct_Space_Ambush_Status(void*);
void* New_Space_Ambush_Status(std::int32_t type);
void* Delete_Space_Ambush_Status(void*,std::uint32_t flags);
}
