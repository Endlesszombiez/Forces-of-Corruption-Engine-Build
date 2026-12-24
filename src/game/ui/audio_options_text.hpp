#pragma once
#include <cstdint>
namespace engine::ui {
// Exact original counted names and preview asset name. Unknown addresses stay unbound.
inline const char* Audio_Options_Text(std::uintptr_t address) noexcept {
 switch(address){
 case 0x140804588:return "IDD_AUDIO_OPTIONS_DIALOG";
 case 0x1408045a8:return "IDC_SLIDER_MASTER_VOLUME";
 case 0x1408045c8:return "IDC_SLIDER_SOUND_EFFECTS_VOLUME";
 case 0x1408045e8:return "IDC_SLIDER_DIALOG_VOLUME";
 case 0x140804608:return "IDC_SLIDER_MUSIC_VOLUME";
 case 0x140804620:return "IDC_USE_MOVIE_SUBTITLES";
 case 0x140804638:return "IDC_RESTORE_DEFAULT";
 case 0x140804650:return "GUI_Audio_Options_SFX_Test";
 case 0x140804670:return "Test_Speech_ENG.MP3";
 case 0x140804688:return "IDC_AUDIO_3D_TECHNOLOGY_COMBOBOX";
 case 0x1408046b0:return "IDC_TEXT_AUDIO_3D_TECHNOLOGY";
 case 0x1407ffb28:return "IDC_DIALOG_CLOSE_BUTTON";
 default:return nullptr;
 }
}
}
