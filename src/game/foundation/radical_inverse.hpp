#pragma once
#include <cstdint>
#include <stdexcept>
namespace foundation {
struct Radical_Inverse_State {std::uint32_t Base_0,Index_4;};
inline float Next_Radical_Inverse(void* self) {
    auto* state = static_cast<Radical_Inverse_State*>(self);
    const std::uint32_t base = state->Base_0;
    if(base<2)throw std::invalid_argument("Radical inverse base must be at least two");
    const std::uint32_t index = state->Index_4;
    float sum = 0.0f;
    float denominator = static_cast<float>(base);
    if (index != 0) {
        std::uint32_t quotient = index;
        do {
            const std::uint32_t digit = quotient % base;
            const float term = static_cast<float>(digit) / denominator;
            denominator = denominator * static_cast<float>(base);
            sum = sum + term;
            quotient = quotient / base;
        } while (quotient != 0);
    }
    state->Index_4 = index + 1;
    return sum;
}
}
