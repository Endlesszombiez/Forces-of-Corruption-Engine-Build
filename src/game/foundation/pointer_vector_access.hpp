#pragma once
#include <cstdint>
namespace foundation
{
// Native access to recovered pointer vectors. The index is unsigned 32 bits;
// callers supply a valid owner, independently of its Enabled flag.
void *Pointer_Vector_Element_Or_Null(void **first, void **last, std::int32_t index) noexcept;
void *Pointer_Vector_50_Element(const void *owner, std::int32_t index) noexcept;
std::int64_t Pointer_Vector_50_Size(const void *owner) noexcept;
} // namespace foundation
