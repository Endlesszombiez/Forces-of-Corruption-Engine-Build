#pragma once
#include <cstdint>
namespace engine::ui {
// Exact counted UTF16 tokens from original Video confirmation UI.
inline const wchar_t* Video_Confirmation_Text(std::uintptr_t address) noexcept {
 switch(address){
 case 0x140803080:return L"TEXT_BUTTON_NO";
 case 0x1407ff7e8:return L"";
 case 0x1408030a0:return L"TEXT_BUTTON_YES";
 case 0x140818cd0:return L"TEXT_RESOLUTION_CHANGED_CONFIRMATION";
 default:return nullptr;
 }
}
// Exact immutable original UI names. Unknown addresses remain unbound.
inline const char* Video_Options_Text(std::uintptr_t address) noexcept {
 switch(address){
 case 0x140818b30:return "IDD_VIDEO_OPTIONS_DIALOG";
 case 0x140818b50:return "IDC_WINDOWED_MODE";
 case 0x140818b68:return "IDC_VSYNC_ENABLED";
 case 0x140818b80:return "IDC_HARDWARE_MOUSE";
 case 0x140818b98:return "IDC_WIDESCREEN";
 case 0x140818ba8:return "IDC_ANTI_ALIAS_SLIDER";
 case 0x140818bc0:return "IDC_DETAIL_LEVEL_SLIDER";
 case 0x140818bd8:return "IDC_GAMMA_SLIDER";
 case 0x140818bf0:return "IDC_RESOLUTION_LIST";
 case 0x140818c08:return "IDC_GAMMA_LABEL_STATIC";
 case 0x140818c20:return "IDC_GAMMA_LOW_STATIC";
 case 0x140818c38:return "IDC_GAMMA_HIGH_STATIC";
 case 0x140818c50:return "IDC_DEVICE_DESC_STATIC";
 case 0x140818c68:return "IDC_ANTI_ALIAS_STATIC";
 case 0x140818c80:return "IDC_ANTI_ALIAS_OFF_STATIC";
 case 0x140818ca0:return "IDC_ANTI_ALIAS_MAX_STATIC";
 case 0x1407ffb28:return "IDC_DIALOG_CLOSE_BUTTON";
 case 0x140804558:return "IDC_APPLY";
 case 0x140804568:return "IDC_AUTO_DETECT";
 default:return nullptr;
 }
}
}
