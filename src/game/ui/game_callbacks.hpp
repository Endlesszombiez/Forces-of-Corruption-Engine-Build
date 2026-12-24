#pragma once
#include <cstdint>
#include <type_traits>
namespace engine::ui {
// Original slot addresses are stable identifiers only; no executable image is read.
// b15488 shares the existing native ModeManager +a8 field.
void*& Game_Callback_Slot(std::uintptr_t originalSlot);
template<class T>T* Game_Callback_Field(std::uintptr_t originalSlot) {
    static_assert(std::is_pointer_v<T> && sizeof(T)==sizeof(void*));
    return reinterpret_cast<T*>(&Game_Callback_Slot(originalSlot));
}
bool Game_Callback_Blocks(std::uintptr_t originalSlot);
void Notify_Space_Battle_Callback(std::uintptr_t originalSlot);
void Install_Land_Battle_Callbacks();
void Install_Space_Battle_Callbacks();
void Install_Auto_Resolve_Vote_Callbacks();
void Install_Story_Payload_Callbacks();
void Install_Story_Summary_Callbacks();
void Install_Battle_Load_Callbacks();
void Install_Battle_Result_Callbacks();
}
