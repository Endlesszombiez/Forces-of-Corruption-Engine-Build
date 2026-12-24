#pragma once
#include <array>
#include <cstdint>
namespace engine::ui {
// ABY argument order p4..p34. AAB retains its recovered callback permutation.
const std::array<std::uintptr_t,31>& Command_Callbacks() noexcept;
}
namespace leaf {
void Command_Phase_Update_Callback();
void* Command_Global_Pair_Callback();
std::uint32_t Command_Store_Dword_Callback(std::uintptr_t);
bool Command_Selection_Span_Callback();
bool Command_Global_Flags_Callback();
}
