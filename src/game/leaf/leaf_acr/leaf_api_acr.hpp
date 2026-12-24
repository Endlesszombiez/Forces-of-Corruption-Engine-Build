#pragma once
#include <cstdint>

namespace leaf {
void Play_Named_GUI_Sound_ACR(const char* name); // 0x140105be0
void PlanBehaviorClass_Receive_Signal_ACR(void* self, void* sender, std::int32_t signal, void* data); // 0x1405f7b00
bool Handle_Edit_IME_Mouse_ACR(void* self, std::uint32_t message, std::uintptr_t wparam, std::uintptr_t lparam); // 0x1401f6380
bool Handle_Edit_Mouse_ACR(void* self, std::uint32_t message, std::uintptr_t wparam, std::uintptr_t lparam); // 0x1401f4cb0
} // namespace leaf
