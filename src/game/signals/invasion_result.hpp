#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::signals {
// InvasionResultClass, original table85b9b8/typea2bf50; raw result byte at+8.
struct Invasion_Result {const void* Table;std::uint8_t Won,Padding[7];};
static_assert(sizeof(Invasion_Result)==0x10&&offsetof(Invasion_Result,Won)==8);
const void* Invasion_Result_Type() noexcept;
const void* Invasion_Result_Descriptor(void*) noexcept;
void Install_Invasion_Result(void*) noexcept;
}
