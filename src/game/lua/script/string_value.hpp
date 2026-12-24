#pragma once
#include <cstdint>
namespace engine::lua {
// Original type addresses are identity tokens here; native string/root records
// never resolve them against an image. Other descriptors remain explicit boundaries.
const void* String_Type() noexcept;
const void* Root_Type() noexcept;
bool Type_Matches(const void* record,std::uintptr_t original_type) noexcept;
// Set only the header, preserving caller-controlled payload construction order.
void Initialize_String_Header(void* storage) noexcept;
void* Delete_String_Value(void* value,std::uint32_t flags);
// Allocate/copy using the engine allocator, reclaiming storage if the copy throws.
void* New_String_Copy(const void* source);
}
