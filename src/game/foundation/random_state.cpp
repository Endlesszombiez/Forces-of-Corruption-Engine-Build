#include "random_state.hpp"
namespace foundation
{
namespace
{
// Initial .data value, before ACT supplies the process-specific seed.
std::uint32_t state = 0xf0f0f0f0u;
} // namespace
std::uint32_t &Free_Random_State() noexcept { return state; }
std::uint32_t Next_Free_Random_Sample() noexcept
{
    auto &value = Free_Random_State();
    value = value * 1103515245u + 3039u;
    return (value >> 10) & 0x7fffu;
}
std::uint32_t Hash_Cell_Value(std::uint32_t value) noexcept
{
    const std::uint32_t mul = (std::uint32_t{1103515245});
    const std::uint32_t add = (std::uint32_t{3039});
    const std::uint32_t s1 = value * mul + add;
    const std::uint32_t s2 = s1 * mul + add;
    const std::uint32_t s3 = s2 * mul + add;
    Free_Random_State() = s3;
    return (((s1 >> 8) & 0x3fcu) | (s2 & 0x3fc00u)) >> 2 | ((s3 & 0x3fc00u) << 6);
}

std::uint32_t Hash_Item_Value(std::uint32_t value) noexcept
{
    const std::uint32_t mul = (std::uint32_t{1103515245});
    const std::uint32_t add = (std::uint32_t{3039});
    const std::uint32_t s1 = value * mul + add;
    const std::uint32_t s2 = s1 * mul + add;
    const std::uint32_t s3 = s2 * mul + add;
    Free_Random_State() = s3;
    return (((s1 >> 8) & 0x3fcu) | (s2 & 0x3fc00u)) >> 2 |
           (((s3 & 0xfffffc00u) | 0xfffc0000u) << 6);
}
} // namespace foundation
