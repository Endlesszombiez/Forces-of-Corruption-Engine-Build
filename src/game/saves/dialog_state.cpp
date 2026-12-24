#include "dialog_state.hpp"
#include "core/hook.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
namespace engine::saves {
Save_Dialog_State& Save_Dialog() noexcept {static constinit Save_Dialog_State state;return state;}
Load_Dialog_State& Load_Dialog() noexcept {static constinit Load_Dialog_State state;return state;}
game_stl::WString& Pending_Title() noexcept {static game_stl::WString title=[](){game_stl::WString s{};s.Capacity=7;return s;}();return title;}
void Clear_Pending_Title() noexcept {game_stl::Tidy(&Pending_Title());}
void Close_Save_Dialog(){auto& s=Save_Dialog();if(!s.Active)return;leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),s.Dialog,1);s.Dialog=-1;s.Active=0;}
void Close_Load_Dialog(){auto& s=Load_Dialog();if(!s.Active)return;leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),s.Dialog,1);s.Dialog=-1;s.Active=0;}
const char* Dialog_Text(std::uintptr_t va) noexcept {
 switch(va){
 case 0x140815488:return "IDD_DIALOG_BOX_SMALL";
 case 0x1408153b8:return "IDD_LOAD_GAME_DIALOG";
 case 0x1408153d0:return "IDC_CHECK_RECORDINGS";
 case 0x1407ffb88:return "IDC_LOAD_CANCEL_BUTTON";
 case 0x140815430:return "TEXT_GUI_AUTO_SAVE";
 case 0x140815448:return "TEXT_GUI_QUICK_SAVE";
 case 0x1408168f0:return "IDD_SAVE_GAME_DIALOG";
 case 0x140816908:return "IDC_SAVE_GAME_NAME_EDIT";
 case 0x1407ffb28:return "IDC_DIALOG_CLOSE_BUTTON";
 case 0x1408153e8:return "IDC_SAVE_GAME_LIST";
 case 0x140815418:return "IDC_SAVED_GAMES_TEXT";
 case 0x140816958:return "TEXT_EMPTY_SLOT";
 case 0x140816968:return "IDC_SAVE_GAME_BUTTON";
 case 0x1408169b8:return "IDC_SAVE_CANCEL_BUTTON";
 case 0x1408154d8:return "IDC_DELETE_GAME_BUTTON";
 case 0x1408054b8:return "GUI_Text_Hint_SFX";
 default:return nullptr;}
}
const wchar_t* Dialog_Wide_Text(std::uintptr_t va) noexcept {
 switch(va){
 case 0x1408154a0:return L"TEXT_SAVELOAD_LOADING_MSG";
 case 0x1408154f0:return L"TEXT_DELETE_CONFIRM";
 case 0x140802768:return L"TEXT_SAVED_OK";
 case 0x1407fff88:return L"TEXT_BUTTON_OK";
 case 0x140803080:return L"TEXT_BUTTON_NO";
 case 0x1408030a0:return L"TEXT_BUTTON_YES";
 case 0x1407ff7e8:return L"";
 case 0x140802788:return L"[AutoSave]";
 case 0x140802750:return L"[QuickSave]";
 case 0x140815460:return L" - ";
 case 0x140816980:return L"TEXT_SAVELOAD_SAVING_MSG";
 case 0x1408169d0:return L"TEXT_ENTER_SAVE_NAME";
 case 0x140816a00:return L"TEXT_SAVE_FAILED";
 case 0x140816a28:return L"TEXT_SAVE_CONFIRM";
 default:return nullptr;}
}
}
REIMPL_REPLACE(0x1400dd690,engine::saves::Close_Save_Dialog);
REIMPL_REPLACE(0x1400bc230,engine::saves::Close_Load_Dialog);

// Original 0e0aa0 is exactly RET 0; acknowledgement consumes no result.
namespace engine::saves {void Dialog_Acknowledged(std::int32_t) noexcept {}}
REIMPL_REPLACE(0x1400e0aa0,engine::saves::Dialog_Acknowledged);

// Original loading-popup acknowledgement 0bf820 is also RET 0.
REIMPL_REPLACE(0x1400bf820,engine::saves::Dialog_Acknowledged);

// The quick-save acknowledgement at 0x140057a40 is RET 0. Match the
// deferred dialog dispatcher and return a neutral result on dismissal.
namespace engine::saves {std::uintptr_t Quick_Save_Acknowledged(std::uint32_t) noexcept {return 0;}}
