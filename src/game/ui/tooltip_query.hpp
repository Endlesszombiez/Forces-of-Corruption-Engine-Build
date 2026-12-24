#pragma once
#include <cstdint>
namespace engine::ui {
// Existing getter copies sequentially, then reads the final result dword.
std::uint32_t Query_Tooltip(void* self,void* window,void* control,void* text);
}
