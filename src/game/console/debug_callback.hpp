#pragma once
#include <cstdint>
namespace engine::console {
using Debug_Callback=std::uint32_t(*)(const char*);
Debug_Callback& Debug_Text_Callback() noexcept;
void Dispatch_Debug_Text(const char*);
}
