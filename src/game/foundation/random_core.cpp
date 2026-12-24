#include "core/hook.hpp"
#include "game/foundation/random_hash.hpp"
namespace foundation
{
namespace
{

// One LCG step; returns the new state.
std::uint32_t Step(std::uint32_t &state)
{
    state = state * 0x41c64e6du + 0xbdfu;
    return state;
}

// Fraction in [0, 1] from a state value (single precision, as the original).
float Fraction(std::uint32_t value)
{
    return static_cast<float>((value >> 10) & 0x7fff) / 32767.0f;
}

} // namespace

float random_range(std::uint32_t *state, float left, float right)
{
    float low = left;
    float high = right;
    if (left > right)
    {
        low = right;
        high = left;
    }
    const float width = high - low;
    return width * Fraction(Step(*state)) + low;
}
REIMPL_REPLACE(0x1401ffbb0, random_range);

std::int32_t random_integer(std::uint32_t *state, std::int32_t left, std::int32_t right)
{
    std::int32_t low = left;
    std::int32_t high = right;
    if (left > right)
    {
        low = right;
        high = left;
    }
    if (low == high)
        return low;

    // Smallest power-of-two mask covering the span (span capped at 0x7ffe).
    std::uint32_t span = static_cast<std::uint32_t>(high) - static_cast<std::uint32_t>(low);
    std::uint32_t bit = 0x4000;
    if (span < 0x7fff)
    {
        while ((span & bit) == 0)
            bit >>= 1;
    }
    else
    {
        span = 0x7ffe;
    }
    std::uint32_t sample;
    do
    {
        sample = ((Step(*state) >> 10) & 0x7fff) & (bit * 2 - 1);
    } while (static_cast<std::int32_t>(span) < static_cast<std::int32_t>(sample));
    return static_cast<std::int32_t>(sample + static_cast<std::uint32_t>(low));
}
REIMPL_REPLACE(0x1401ffb40, random_integer);

float random_symmetric_average(std::uint32_t *state, std::uint32_t count)
{
    if (count == 0)
        return 0.0f;
    // The original unrolls by four; the additions stay in sequential order.
    float sum = 0.0f;
    for (std::uint32_t i = 0; i < count; ++i)
    {
        sum = sum + Fraction(Step(*state));
    }
    const float half = static_cast<float>(count) * 0.5f;
    return (sum - half) / half;
}
REIMPL_REPLACE(0x1401ffc00, random_symmetric_average);

} // namespace foundation
