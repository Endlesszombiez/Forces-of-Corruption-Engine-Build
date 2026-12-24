#pragma once
#include <cstdint>
#include <type_traits>
namespace foundation
{
// Shared free (nondeterministic) stream. ACT seeds this from the performance
// counter; all consumers retain a stable address. Simulation uses its separate
// stream, whose held ship-name consumer still requires its original storage.
std::uint32_t &Free_Random_State() noexcept;
// Advances the free LCG and returns bits10..24 for effects/particles.
std::uint32_t Next_Free_Random_Sample() noexcept;
// Grid hashes intentionally replace the shared free stream with their third step.
std::uint32_t Hash_Cell_Value(std::uint32_t value) noexcept;
std::uint32_t Hash_Item_Value(std::uint32_t value) noexcept;
template <class T = std::uint32_t> T *Free_Random_State_Field() noexcept
{
    if constexpr (!std::is_void_v<T>)
        static_assert(sizeof(T) <= sizeof(std::uint32_t));
    return reinterpret_cast<T *>(&Free_Random_State());
}
} // namespace foundation
