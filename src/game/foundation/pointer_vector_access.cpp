#include "pointer_vector_access.hpp"
#include "core/hook.hpp"
#include <cstddef>
namespace foundation
{
namespace
{
struct PointerVectorAt50
{
    std::uint8_t Pad0[0x50];
    void **First;
    void **Last;
};
static_assert(offsetof(PointerVectorAt50, First) == 0x50 &&
              offsetof(PointerVectorAt50, Last) == 0x58);
std::int64_t Size(void **first, void **last) noexcept
{
    // Same byte-difference/arithmetic shift as statics::Vector_Size<0x50,3>.
    return (reinterpret_cast<std::intptr_t>(last) - reinterpret_cast<std::intptr_t>(first)) >> 3;
}
} // namespace
void *Pointer_Vector_Element_Or_Null(void **first, void **last, std::int32_t index) noexcept
{
    const auto position = static_cast<std::uint64_t>(static_cast<std::uint32_t>(index));
    if (position >= static_cast<std::uint64_t>(Size(first, last)))
        return nullptr;
    return first[position];
}
void *Pointer_Vector_50_Element(const void *owner, std::int32_t index) noexcept
{
    const auto *vector = static_cast<const PointerVectorAt50 *>(owner);
    return Pointer_Vector_Element_Or_Null(vector->First, vector->Last, index);
}
std::int64_t Pointer_Vector_50_Size(const void *owner) noexcept
{
    const auto *vector = static_cast<const PointerVectorAt50 *>(owner);
    return Size(vector->First, vector->Last);
}
} // namespace foundation
REIMPL_REPLACE(0x1402d1fb0, foundation::Pointer_Vector_50_Element);
REIMPL_REPLACE(0x1402d1fd0, foundation::Pointer_Vector_50_Size);
