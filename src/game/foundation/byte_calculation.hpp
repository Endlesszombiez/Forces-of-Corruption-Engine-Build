#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::calculation {
// ModifierClass<bool> stores raw bytes, not normalized C++ bool values.
struct ByteNode { ByteNode* Next; ByteNode* Previous; std::uint8_t Value; };
static_assert(offsetof(ByteNode, Next) == 0);
static_assert(offsetof(ByteNode, Previous) == 8);
static_assert(offsetof(ByteNode, Value) == 0x10);
struct ByteCalculation {
    ByteNode* Head; std::uint64_t Size;
    std::uint8_t Minimum, Maximum, HasMinimum, HasMaximum;
};
static_assert(offsetof(ByteCalculation, Head) == 0);
static_assert(offsetof(ByteCalculation, Minimum) == 0x10);
static_assert(offsetof(ByteCalculation, Maximum) == 0x11);
static_assert(offsetof(ByteCalculation, HasMinimum) == 0x12);
static_assert(offsetof(ByteCalculation, HasMaximum) == 0x13);
// The callback consumes/returns AL. Keep the operation object a one-slot table.
using ByteOperation=std::uint8_t(*)(void*,const std::uint8_t*,const std::uint8_t*);
std::uint32_t And_Values(void* calculation);
std::uint32_t Player_Eligibility(void* player);
// Original5275f0 returns the raw reduction byte in AL.
std::uint8_t Coordinator_Eligibility(void* coordinator);
// Original4b8510 forwards the raw AL reduction byte, without bool normalization.
std::uint8_t Planet_Control_Value(void* pack);
}
namespace leaf {std::uint32_t Calculate_Clamped_Byte_MT(void*,void*);}
