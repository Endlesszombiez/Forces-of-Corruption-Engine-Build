#pragma once
#include <Windows.h>

namespace engine::ui { struct Dialog; }
namespace engine::ui::enhancements {
inline constexpr char ButtonName[] = "IDC_ENGINE_ENHANCEMENTS";
void Add_Button(Dialog& dialog);
void Open();
void Close();
bool Is_Open();
bool Handle_Input(HWND window, UINT message, WPARAM key, LPARAM point);
void Draw();
void Release_Textures() noexcept;
}
