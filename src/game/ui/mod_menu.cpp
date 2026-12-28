#include "mod_menu.hpp"
#include "dialog_storage.hpp"
#include "enhancements.hpp"
#include "gui_manager_runtime.hpp"
#include "listbox.hpp"
#include "named_control.hpp"
#include "core/hook.hpp"
#include "game/application/restart.hpp"
#include "game/foundation/utf8.hpp"
#include "game/localization/database.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include <algorithm>
#include <vector>

namespace engine::ui::mods {
namespace {
int dialog = -1;
const std::string list("IDC_MODS_LIST");
// Listbox IDs reference this snapshot, never a second directory enumeration
// or a pointer into Steam's mutable callback storage.
std::vector<restart::Mod> choices;
std::size_t workshop_count = 0;

std::wstring Local_Title(const std::string& folder) {
    wchar_t text[MAX_PATH]{};
    MultiByteToWideChar(CP_ACP,0,folder.c_str(),-1,text,MAX_PATH);
    return text;
}

void Add(const wchar_t* source, restart::Mod mod) {
    Listbox_Column cells[2]{};
    for (auto& cell : cells) Construct_Listbox_Column(&cell);
    leaf::Assign_Wide_Text_TC(&cells[0].Text,source,std::wcslen(source));
    leaf::Assign_Wide_Text_TC(&cells[1].Text,mod.Title.c_str(),mod.Title.size());
    cells[0].Position = 0;
    cells[1].Position = .28f;
    game_stl::Vector<Listbox_Column> columns{cells,cells+2,cells+2};
    Add_Named_Listbox_Row(Primary_GUI_Manager(),dialog,&list,&columns,
                          static_cast<unsigned>(choices.size()),0,0,0,nullptr);
    for (auto& cell : cells) Destroy_Listbox_Column(&cell);
    choices.push_back(std::move(mod));
}

void Update_Workshop() {
    const auto& items = steam::Get_Lobby()->Workshop;
    if (items.size() == workshop_count) return;
    workshop_count = items.size();
    std::vector<restart::Mod> additions;
    for (auto* item=items.First; item!=items.Last; ++item) {
        if (!item->Foc || !item->Id) continue;
        if (std::any_of(choices.begin(),choices.end(),[&](const auto& mod){return mod.Workshop==item->Id;})) continue;
        auto title = foundation::UTF8_To_Wide({item->Title.c_str(),item->Title.Size});
        if (title.empty()) title = std::to_wstring(item->Id);
        additions.push_back({{},item->Id,std::move(title)});
    }
    std::sort(additions.begin(),additions.end(),[](const auto& a,const auto& b){
        return _wcsicmp(a.Title.c_str(),b.Title.c_str())<0;
    });
    for (auto& mod : additions) Add(L"Workshop",std::move(mod));
    Refresh_Named_Listbox(Primary_GUI_Manager(),dialog,&list);
}
}
int Dialog_Id() { return dialog; }
void Close() {
    if (dialog>=0) leaf::Disable_Entry_By_Id_BP(Primary_GUI_Manager(),dialog,1);
    dialog=-1;
    choices.clear();
    workshop_count=0;
}
void Back() {
    Close();
    leaf::Initialize_Options_Dialog_VB();
}

// Some older mod UI packs predate the picker. Their map picker has the same
// controls and geometry. Adapt only the private dialog instance.
int Create_Picker(void* gui) {
    auto create = [&](const std::string& name) {
        return Create_Named_Dialog_Signed(gui,&name,reinterpret_cast<void*>(&leaf::Mods_Dialog_Event_ABE),0,1,1.f,1);
    };
    const int native = create("IDD_SELECT_MOD_DIALOG");
    if (native>=0) return native;
    const int copy = create("IDD_SELECT_MAP_DIALOG");
    if (copy<0) return -1;
    const std::string maps("IDC_SAVED_MAPS_LIST"), load("IDC_LOAD_MAP_BUTTON"),
                      select("IDC_LOAD_MOD_BUTTON"), title("IDC_STATIC_BIG");
    auto* rows = static_cast<Gadget*>(Find_Named_Control(gui,copy,&maps));
    auto* button = static_cast<Gadget*>(Find_Named_Control(gui,copy,&load));
    if (!rows || !button || rows->Style!=11) {
        leaf::Disable_Entry_By_Id_BP(gui,copy,1);
        return -1;
    }
    leaf::Assign_String_TA(&rows->Name,list.c_str(),list.size());
    leaf::Assign_String_TA(&button->Name,select.c_str(),select.size());
    auto caption = [&](const std::string& name,const char* key) {
        leaf::Set_Gadget_Text_NY(gui,copy,&name,leaf::Find_Localized_Text_UP(localization::Master_As<void>(),key));
    };
    caption(title,"TEXT_SELECT_MOD_TITLE");
    caption(select,"TEXT_BUTTON_SELECT");
    return copy;
}

void Open() {
    if (dialog>=0) return;
    auto* gui = Primary_GUI_Manager();
    const std::string close("IDC_DIALOG_CLOSE_BUTTON");
    dialog=Create_Picker(gui);
    if (dialog<0 || !Find_Named_Control(gui,dialog,&list)) { Back(); return; }
    leaf::Set_Gadget_Visible_NY(gui,dialog,&close,0);
    Add(L"Base game",{{},0,L"Forces of Corruption"});
    std::vector<std::string> folders;
    leaf::Enumerate_Mod_Directories_CW(&folders);
    std::sort(folders.begin(),folders.end(),[](const auto& a,const auto& b){return _stricmp(a.c_str(),b.c_str())<0;});
    for (const auto& folder : folders) Add(L"Local",{folder,0,Local_Title(folder)});
    Update_Workshop();
    Refresh_Named_Listbox(gui,dialog,&list);
    std::fprintf(stderr,"Mods menu: local=%zu workshop=%zu\n",folders.size(),workshop_count);
}

bool Select() {
    if (dialog<0 || enhancements::Is_Open()) return false;
    const auto id=Selected_Named_Listbox_Row_Id(Primary_GUI_Manager(),dialog,&list);
    if (id<0 || static_cast<std::size_t>(id)>=choices.size()) return false;
    enhancements::Ask_Restart(&choices[id]);
    return true;
}

void Event(void* raw) {
    struct Event { std::int32_t Kind; std::uint32_t Padding; game_stl::String Name; };
    const auto& event=*static_cast<const Event*>(raw);
    if (dialog<0 || enhancements::Is_Open() || !leaf::Back_Entry_Has_Id(Primary_GUI_Manager(),dialog)) return;
    if (event.Kind==12) { Update_Workshop(); return; }
    const std::string_view key(event.Name.c_str(),event.Name.Size);
    if (event.Kind==0 || (event.Kind==1 && key=="IDC_LOAD_CANCEL_BUTTON")) Back();
    else if ((event.Kind==1 && key=="IDC_LOAD_MOD_BUTTON") || (event.Kind==10 && key==list))
        leaf::Launch_Selected_Mod_UL();
}
}

namespace leaf {
void Open_Mod_Selection_YC() { engine::ui::mods::Open(); }
void Mods_Dialog_Event_ABE(void* event) { engine::ui::mods::Event(event); }
bool Launch_Selected_Mod_UL() { return engine::ui::mods::Select(); }
std::uint32_t Launch_Mod_UH(const void* mod) {
    const auto& name=*static_cast<const game_stl::String*>(mod);
    return engine::restart::Choose({std::string(name.c_str(),name.Size),0,{}},true);
}
std::uint32_t Launch_Steam_Mod_UK(void* self) {
    const auto id=static_cast<engine::steam::Workshop_Item*>(self)->Id;
    return id && engine::restart::Choose({{},id,{}},true);
}
}
REIMPL_REPLACE(0x140023840,leaf::Open_Mod_Selection_YC);
REIMPL_REPLACE(0x140024260,engine::ui::mods::Close);
REIMPL_REPLACE(0x1400242a0,leaf::Mods_Dialog_Event_ABE);
REIMPL_REPLACE(0x1400245e0,leaf::Launch_Mod_UH);
REIMPL_REPLACE(0x140024750,leaf::Launch_Steam_Mod_UK);
REIMPL_REPLACE(0x1400248b0,leaf::Launch_Selected_Mod_UL);
