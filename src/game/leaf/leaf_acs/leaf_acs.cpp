#include "game/render/texture_wrapper.hpp"
#include "game/render/texture.hpp"
#include "game/render/texture_loading.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/ui/staging_options.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
#include "game/ui/control_notification.hpp"
#include "game/ui/staging_menu.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/ui/battle_summary.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/ui/menu_background.hpp"
#include "game/players/deferred_players.hpp"
#include "game/ui/menu_state.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/maps/catalog.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/control_images.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/runtime.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
// Original names unknown; recovered UI map-selection and lobby routines.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_acs/leaf_api_acs.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace {
using U8 = std::uint8_t;
using U32 = std::uint32_t;
using I32 = std::int32_t;
using U64 = std::uint64_t;
using String = game_stl::String;
using WString = game_stl::WString;
#define ACS_FIELD(t, f, o) static_assert(offsetof(t, f) == o)
// 1400fbab8 / 1400fbc25: map name, player count and hidden-map flag.
struct Map_Record_ACS {
    String Name;
    U8 Pad20[4];
    I32 Players;
    U8 Pad28[0x238];
    U8 Hidden;
};
ACS_FIELD(Map_Record_ACS, Name, 0); ACS_FIELD(Map_Record_ACS, Players, 0x24); ACS_FIELD(Map_Record_ACS, Hidden, 0x260);
// Named list entry copied at 1400fbb4c..1400fbb98; full local is 0x58 bytes.
struct List_Entry_ACS {
    WString Text;
    U64 Value;
    U32 Flags;
    float Color[4];
    float SelectedColor[4];
    U8 Enabled;
    U8 Selected;
    U8 Pad4e[2];
    float Scale;
    U32 Style;
};
ACS_FIELD(List_Entry_ACS, Text, 0); ACS_FIELD(List_Entry_ACS, Value, 0x20); ACS_FIELD(List_Entry_ACS, Flags, 0x28);
ACS_FIELD(List_Entry_ACS, Color, 0x2c); ACS_FIELD(List_Entry_ACS, SelectedColor, 0x3c);
ACS_FIELD(List_Entry_ACS, Enabled, 0x4c); ACS_FIELD(List_Entry_ACS, Selected, 0x4d);
ACS_FIELD(List_Entry_ACS, Scale, 0x50); ACS_FIELD(List_Entry_ACS, Style, 0x54); static_assert(sizeof(List_Entry_ACS) == 0x58);
struct Named_Map_ACS { U8 Pad00[0x40]; WString DisplayName; };
ACS_FIELD(Named_Map_ACS, DisplayName, 0x40);
// DynamicVectorClass specializations: count and capacity share the final qword.
struct Map_Vector_ACS { void* Vtable; Map_Record_ACS** Data; I32 Count; U32 CapacityFlags; };
struct Name_Vector_ACS { void* Vtable; String* Data; I32 Count; U32 CapacityFlags; };
ACS_FIELD(Map_Vector_ACS, Data, 8); ACS_FIELD(Map_Vector_ACS, Count, 0x10); ACS_FIELD(Map_Vector_ACS, CapacityFlags, 0x14);
ACS_FIELD(Name_Vector_ACS, Data, 8); ACS_FIELD(Name_Vector_ACS, Count, 0x10); ACS_FIELD(Name_Vector_ACS, CapacityFlags, 0x14);
const std::string* Text_ACS(const String* s) { return reinterpret_cast<const std::string*>(s); }
void Empty_ACS(String* s) { s->Pointer = nullptr; s->Size = 0; s->Capacity = 15; }
void Assign_ACS(String* s, const char* text) { leaf::Assign_String_TA(s, text, std::strlen(text)); }
void Copy_ACS(String* s, const String* source) { if (s != source) leaf::Assign_String_TA(s, source->c_str(), source->Size); }
void* Dialog_Manager_ACS() { return engine::ui::Primary_GUI_Field<void,0>(); }
void Clear_Control_ACS(I32 dialog, const char* name, U8 flag) {
    String key; Empty_ACS(&key); Assign_ACS(&key, name);
    engine::ui::Clear_Named_Listbox_Rows(Dialog_Manager_ACS(), dialog, Text_ACS(&key), flag);
    game_stl::Tidy(&key);
}
void Select_Control_ACS(I32 dialog, const char* name, I32 index) {
    String key; Empty_ACS(&key); Assign_ACS(&key, name);
    engine::ui::Select_Named_Listbox_Id(Dialog_Manager_ACS(), dialog, Text_ACS(&key), index);
    game_stl::Tidy(&key);
}
void Finish_Map_Control_ACS(I32 dialog, const char* name) {
    String key; Empty_ACS(&key); Assign_ACS(&key, name);
    leaf::Sort_Dialog_Control_Preserve_Selection_XV(Dialog_Manager_ACS(), dialog, Text_ACS(&key), reimpl::at<void>(0x140104510), 0);
    game_stl::Tidy(&key);
    Empty_ACS(&key); Assign_ACS(&key, name);
    engine::ui::Refresh_Named_Listbox(Dialog_Manager_ACS(), dialog, Text_ACS(&key));
    game_stl::Tidy(&key);
}
void Destroy_Colors_ACS(List_Entry_ACS* row) {


    leaf::Tidy_WString_Member_Entry(&row->Text);
}
}
namespace leaf {
void* Populate_Map_Choices_ACS(void* output, I32 dialog_id, I32 mode, const char* control_name, U8 selected) {
    auto* result = static_cast<String*>(output);
    Empty_ACS(result);
    if (mode == 1) {
        String current; Empty_ACS(&current);
        Copy_ACS(&current, player_profile::Field<String>(selected ? &PlayerProfileClass::LastInternetMapCampaign : &PlayerProfileClass::LastScenarioMap));
        auto* currentMap = static_cast<Map_Record_ACS*>(Lookup_Uppercase_Name_CA(engine::resources::Campaigns(), Text_ACS(&current)));
        if (!currentMap) {
            currentMap = static_cast<Map_Record_ACS*>(First_Filtered_Map_Value_KL(engine::resources::Campaigns(), 1, 1));
            current.Size = 0; const_cast<char*>(current.c_str())[0] = 0;
        }
        game_stl::Vector<Map_Record_ACS*> maps{};
        I32 count = static_cast<I32>(Collect_Selected_Objects_UC(engine::resources::Campaigns(), &maps, selected, 1));
        I32 index = 0, selection = -1;
        if (count > 0) {
            auto* displayed = reimpl::at<Map_Vector_ACS>(0x140a12130);
            displayed->Count = 0;
            for (std::int64_t i = 0; i < count; ++i) {
                auto* map = maps.First[i];
                if (map->Hidden) continue;
                if (map == currentMap) { selection = index; Copy_ACS(&current, &map->Name); }
                String key; Empty_ACS(&key); Assign_ACS(&key, control_name);
                auto* source = static_cast<List_Entry_ACS*>(Find_Override_Record_KW(Dialog_Manager_ACS(), engine::ui::Current_UI_Dialog(), Text_ACS(&key), 11));
                List_Entry_ACS row;
                Copy_Construct_WString(&row.Text, &source->Text);
                row.Value = source->Value; row.Flags = source->Flags;
                Copy_Float4(row.Color, source->Color); Copy_Float4(row.SelectedColor, source->SelectedColor);
                row.Enabled = source->Enabled; row.Selected = source->Selected; row.Scale = source->Scale; row.Style = source->Style;
                game_stl::Tidy(&key);
                Empty_ACS(&key); Assign_ACS(&key, control_name);
                WString label;
                void* value = Get_Localized_Name_VV(map, &label);
                Dispatch_Named_Dialog_Entry_Thunk(Dialog_Manager_ACS(), dialog_id, Text_ACS(&key), value, static_cast<U32>(index), row.Color, row.SelectedColor, static_cast<U32>(map->Players), 0, 0, 0);
                ++index;
                game_stl::Tidy(&label); game_stl::Tidy(&key);
                // Signed capacity is sign-extended from its low 31 bits, as shl/sar in the original.
                I32 capacity = static_cast<I32>(displayed->CapacityFlags * 2) >> 1;
                if (displayed->Count >= capacity) {
                    I32 growth = capacity / 10; if (growth < 10) growth = 10;
                    Resize_Pointer_Vector_BV(displayed, static_cast<U32>(capacity + growth), 0, 1);
                }
                displayed->Data[displayed->Count] = map; ++displayed->Count;
                Destroy_Colors_ACS(&row);
            }
            if (selection != -1) Select_Control_ACS(dialog_id, control_name, selection);
        }
        Finish_Map_Control_ACS(dialog_id, control_name);
        held::Update_Map_Preview_HELD(current.c_str(), 3, dialog_id);
        Copy_ACS(result, &current);
        if (maps.First) game_stl::Free_Storage(&maps);
        game_stl::Tidy(&current);
        return result;
    }
    String current; Empty_ACS(&current);
    Copy_ACS(&current, player_profile::Field<String>(*reimpl::at<I32>(0x140a11f8c) == 3 ? &PlayerProfileClass::LastInternetMapSpace : &PlayerProfileClass::LastInternetMapLand));
    Copy_ACS(result, static_cast<String*>(Find_Named_Record_Or_Default_KL(engine::maps::Get(), &current)));
    String preferred; Empty_ACS(&preferred);
    auto* names = reimpl::at<Name_Vector_ACS>(0x140a12118);
    if (names->Data) {
        if ((names->CapacityFlags & 0x80000000) == 0) Delete_Strings_KO(names->Data, 3);
        else {
            // IAT slots checked against the PE imports: GetProcessHeap / HeapFree.
            void* heap = (*reimpl::at<void* (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<I32 (*)(void*, U32, void*)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, names->Data);
        }
        names->CapacityFlags &= 0x80000000; names->Data = nullptr; names->Count = 0;
    }
    Select_Filtered_Record_UH(engine::maps::Get(), *reimpl::at<U32>(0x140a11f8c), 0xffffffff, -1, 0, 2, &preferred, names, *reimpl::at<U8>(0x140a62282), 0, 0);
    Clear_Control_ACS(dialog_id, control_name, 0);
    I32 selection = -1;
    for (I32 i = 0; i < names->Count; ++i) {
        String* name = names->Data + i;
        char path[272]; std::strcpy(path, name->c_str());
        if (selection == -1) {
            if (!result->Size) { selection = i; Copy_ACS(result, name); }
            else if (foundation::Compare_Case_Insensitive(path, result->c_str()) == 0) selection = i;
        }
        String key; Empty_ACS(&key); Assign_ACS(&key, path);
        WString wide, label;
        auto* converted = static_cast<WString*>(Construct_Wide_From_UTF8_BP(&wide, Text_ACS(&key)));
        Construct_Short_Map_Name_TZ(&label, converted->c_str(), 0);
        game_stl::Tidy(&wide); game_stl::Tidy(&key);
        Empty_ACS(&key); Assign_ACS(&key, path);
        auto* record = static_cast<Named_Map_ACS*>(Find_Named_Record_KL(engine::maps::Get(), &key));
        game_stl::Tidy(&key);
        if (record && record->DisplayName.Size && &label != &record->DisplayName) Assign_Wide_Text_TC(&label, record->DisplayName.c_str(), record->DisplayName.Size);
        Empty_ACS(&key); Assign_ACS(&key, control_name);
        engine::ui::Add_Named_Listbox_Text_Row(Dialog_Manager_ACS(), dialog_id, Text_ACS(&key), &label, static_cast<U32>(i), nullptr, nullptr, 0, 0, 0, 0);
        game_stl::Tidy(&key); game_stl::Tidy(&label);
    }
    if (selection == -1) selection = 0;
    if (selection != -1) Select_Control_ACS(dialog_id, control_name, selection);
    Finish_Map_Control_ACS(dialog_id, control_name);
    held::Update_Map_Preview_HELD(result->c_str(), 3, dialog_id);
    game_stl::Tidy(&preferred); game_stl::Tidy(&current);
    return result;
}
REIMPL_REPLACE(0x1400fb950, leaf::Populate_Map_Choices_ACS);
}
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
namespace {
// Literal constructors in these routines allocate 32 bytes, including for names
// whose stored size includes their first terminator. Preserve those exact sizes.
void Literal32_ACS(String* out, const char* text, U64 size) {
    out->Pointer=static_cast<char*>(game_stl::Game_New(32));out->Size=size;out->Capacity=31;
    std::memcpy(out->Pointer,text,static_cast<std::size_t>(size));out->Pointer[size]=0;
}
void Literal32_ACS(String* out, std::uintptr_t va, U64 size) {
    out->Pointer = static_cast<char*>(game_stl::Game_New(32));
    out->Size = size; out->Capacity = 31;
    std::memcpy(out->Pointer, reimpl::at<const char>(va), static_cast<std::size_t>(size));
    out->Pointer[size] = 0;
}
void* Lobby_ACS() { return static_cast<void*>(engine::steam::Get_Lobby()); }
}
namespace leaf {
// Rule 15: both paths finish in string destruction, leaving only residual RAX.
void Refresh_Staging_Map_ACS() {
    String populated, map;
    Populate_Map_Choices_ACS(&populated, *reimpl::at<I32>(0x1409cf0b8), *reimpl::at<I32>(0x1409cf0bc), reimpl::at<const char>(0x1408000f0), 1);
    Copy_String_Construct(&map, &populated);
    if (*reimpl::at<I32>(0x140a60dbc)) {
        String key; Literal32_ACS(&key, 0x1408000f0, 0x14);
        I32 index = engine::ui::Selected_Named_Listbox_Row_Id(Dialog_Manager_ACS(), *reimpl::at<I32>(0x1409cf0b8), Text_ACS(&key));
        game_stl::Tidy(&key);
        auto* names = reimpl::at<Name_Vector_ACS>(0x140a12118);
        if (index >= 0 && index < names->Count) Copy_ACS(&map, names->Data + index);
        Set_Lobby_Map_UL(Lobby_ACS(), &map);
        held::Update_Map_Preview_HELD(map.c_str(), 4, -1);
        if (*reimpl::at<U8>(0x140a62283)) Clamp_Lobby_Record_Keys_CW(Lobby_ACS(), *reimpl::at<I32>(0x140a62290));
    } else Set_Lobby_Map_UL(Lobby_ACS(), &map);
    game_stl::Tidy(&map); game_stl::Tidy(&populated);
}
REIMPL_REPLACE(0x14002bf10, leaf::Refresh_Staging_Map_ACS);
// Rule 15: dialog setup returns no deliberate value.
void Open_Save_Replay_Dialog_ACS() {
    if (*reimpl::at<U8>(0x140a62158) == 1) return;
    if (*engine::application::Startup_Field<U8 >(&engine::application::Startup().Recording_Enabled)) {
        Write_Demo_Recording_TO(events::Scheduled_Field<void,0x0>(), *engine::simulation::Synchronizer_Field<U32,0x0>(), engine::application::Startup_Field<void >(&engine::application::Startup().Recording_Path));
        *engine::application::Startup_Field<U8 >(&engine::application::Startup().Recording_Enabled) = 0;
    }
    String key; Literal32_ACS(&key, 0x140816a50, 0x16);
    *reimpl::at<U32>(0x140a11c00) = Create_Named_Dialog_UZ(Dialog_Manager_ACS(), &key, reimpl::at<void>(0x1400e0f20), 0, 1, ::engine::constants::Scalar_One, 1);
    game_stl::Tidy(&key);
    held::Refresh_Save_Replay_List_HELD();
    Literal32_ACS(&key, 0x140816a68, 0x14);
    engine::ui::Select_Named_Listbox_Id(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11c00), Text_ACS(&key), 0);
    game_stl::Tidy(&key);
    Literal32_ACS(&key, 0x140816a80, 0x19);
    engine::ui::Set_Named_Control_Text_Limit(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11c00), Text_ACS(&key), 63);
    game_stl::Tidy(&key);
    Literal32_ACS(&key, 0x140816a80, 0x19);
    engine::ui::Set_Named_Editbox_Scrolling(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11c00), Text_ACS(&key), 0);
    game_stl::Tidy(&key);
    Literal32_ACS(&key, 0x1407ffb28, 0x17);
    Set_Gadget_Visible_NY(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11c00), Text_ACS(&key), 0);
    game_stl::Tidy(&key);
    *reimpl::at<I32>(0x140a11c04) = 0; *reimpl::at<I32>(0x140a11c08) = 0;
    Literal32_ACS(&key, 0x140816a80, 0x19);
    Select_Named_Gadget_PC(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11c00), &key, 1);
    game_stl::Tidy(&key);
    *reimpl::at<U8>(0x140a62158) = 1;
}
REIMPL_REPLACE(0x1400e0ab0, leaf::Open_Save_Replay_Dialog_ACS);
}
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_xg/leaf_api_xg.hpp"
namespace engine::ui {
void* Skirmish_Faction(int ordinal) {
    return reimpl::original<void*(*)(void*, int)>(0x140331d10)(&engine::factions::Primary(), ordinal);
}
void Skirmish_Roster::Clear() {
    if (Data) leaf::Delete_Internet_Player_PC(Data, 3);
    Data = nullptr;
    Count = Capacity = 0;
}
Skirmish_Roster::~Skirmish_Roster() { Clear(); }
}
namespace leaf { void Process_Skirmish_Event_ACS(void* event); }
namespace {
struct Staging_Event_ACS {
    I32 Kind; U8 Pad04[4]; String Control; U8 Flag28; U8 Pad29[3];
    I32 Value; I32 Index; U8 Pad34[0xc]; WString Text; U64 Value60, Value68;
};
ACS_FIELD(Staging_Event_ACS, Kind, 0); ACS_FIELD(Staging_Event_ACS, Control, 8); ACS_FIELD(Staging_Event_ACS, Flag28, 0x28);
ACS_FIELD(Staging_Event_ACS, Value, 0x2c); ACS_FIELD(Staging_Event_ACS, Index, 0x30); ACS_FIELD(Staging_Event_ACS, Text, 0x40);
ACS_FIELD(Staging_Event_ACS, Value60, 0x60); ACS_FIELD(Staging_Event_ACS, Value68, 0x68); static_assert(sizeof(Staging_Event_ACS) == 0x70);
struct Faction_ACS { U8 Pad00[0x68]; WString Name; U8 Pad88[0x2020]; U8 Enabled; };
ACS_FIELD(Faction_ACS, Name, 0x68); ACS_FIELD(Faction_ACS, Enabled, 0x20a8);
void Empty_ACS(WString* s) { s->Pointer = nullptr; s->Size = 0; s->Capacity = 7; }
void Save_Profile_ACS() { (&player_profile::Global())->PlayerProfileClass::Save(); }
bool Is_Control_ACS(const Staging_Event_ACS* event, const char* name, U64 length) {
    return event->Control.Size == length && std::memcmp(event->Control.c_str(), name, static_cast<std::size_t>(length)) == 0;
}
bool Is_Control_ACS(const Staging_Event_ACS* event, std::uintptr_t va, U64 length) { return Is_Control_ACS(event, reimpl::at<const char>(va), length); }
}
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/players/color_lookup.hpp"
#include <algorithm>
#include <cwchar>
namespace {
using engine::ui::Skirmish;
using engine::ui::Skirmish_Player;
constexpr int Max_Slots = 8;
std::string Player_Key(const char* field, int slot) {
    return "IDC_PLAYER_" + std::string(field) + "_" + std::to_string(slot);
}
void Combo_Item(const std::string& key, const void* text, int id, const void* tint = nullptr) {
    auto* gui = Dialog_Manager_ACS();
    auto* style = static_cast<engine::ui::Dialog_Style*>(leaf::Find_Override_Record_KW(gui, Skirmish().Dialog, &key, 12));
    engine::ui::Add_Named_Combobox_Item(gui, Skirmish().Dialog, &key, text, id,
        tint ? tint : style->Foreground, tint ? tint : style->Background, 0, 0);
}
void Enable_Choice(const std::string& key, bool enabled) {
    if (enabled) leaf::Named_Control_Slot11_RA(Dialog_Manager_ACS(), Skirmish().Dialog, &key);
    else leaf::Invoke_Named_Control_Slot12_RD(Dialog_Manager_ACS(), Skirmish().Dialog, &key);
}
// Skirmish player records store the ordinal among playable factions (0x140331d10).
Faction_ACS* Playable_Faction(int id) {
    return static_cast<Faction_ACS*>(engine::ui::Skirmish_Faction(id));
}
int Choose_Faction(int preferred) {
    return Playable_Faction(preferred) ? preferred : 0;
}
WString* Label(const char* name) {
    return static_cast<WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(), name));
}
void Set_Opponent(int slot, int difficulty) {
    auto& roster = Skirmish().Players;
    auto& ai = roster.Data[slot];
    if (slot == roster.Count) {
        ++roster.Count;
        ai.Slot = slot;
        ai.Color = slot;
        for (int attempt = 0; attempt < 9; ++attempt) {
            bool taken = false;
            for (int i = 0; i < slot; ++i) taken |= roster.Data[i].Color == ai.Color;
            if (!taken) break;
            ai.Color = (ai.Color + 1) % 9;
        }
        ai.Faction = Choose_Faction(roster.Data[0].Faction ^ 1);
        ai.Team = slot & 1;
        ai.Ready = ai.Computer = 1;
        ai.Local = 0;
    }
    ai.Difficulty = difficulty;
    constexpr const char* labels[]{"TEXT_AI_EASY_PLAYER_NAME", "TEXT_AI_MEDIUM_PLAYER_NAME", "TEXT_AI_HARD_PLAYER_NAME"};
    auto name = std::wstring(Label(labels[difficulty])->c_str()) + std::to_wstring(slot);
    leaf::Assign_Wide_Text_TC(&ai.Name, name.c_str(), name.size());
}
void Setup_Local_Players() {
    auto& menu = Skirmish();
    auto& roster = menu.Players;
    roster.Clear();
    leaf::Resize_Internet_Players_UP(&roster, Max_Slots, 0, 0);
    auto& human = roster.Data[0];
    const auto* name = player_profile::Field<WString>(&PlayerProfileClass::Name);
    leaf::Assign_Wide_Text_TC(&human.Name, name->c_str(), name->Size);
    human.Color = std::clamp(*player_profile::Field<int>(&PlayerProfileClass::Color), 0, 8);
    human.Faction = Choose_Faction(*player_profile::Field<int>(&PlayerProfileClass::Faction));
    human.Ready = human.Local = 1;
    human.Computer = 0;
    human.Slot = human.Team = 0;
    roster.Count = 1;
    Set_Opponent(1, 0);
    const std::wstring color(1, L'\xfe');
    for (int slot = 0; slot < Max_Slots; ++slot) {
        const auto player = Player_Key("NAME", slot);
        if (!slot) Combo_Item(player, &human.Name, 0);
        else {
            int id = 1;
            for (auto* key : {"TEXT_OPEN_PLAYER", "TEXT_EASY_AI_PLAYER", "TEXT_MEDIUM_AI_PLAYER", "TEXT_HARD_AI_PLAYER"})
                Combo_Item(player, Label(key), id++);
        }
        for (int i = 0; i < engine::factions::Primary().Objects.ActiveCount; ++i)
            if (auto* faction = Playable_Faction(i)) Combo_Item(Player_Key("FACTION", slot), &faction->Name, i);
        for (int i = 0; i < 9; ++i) Combo_Item(Player_Key("COLOR", slot), &color, i, players::Lookup_Color(i));
        for (int i = 0; i < *engine::config::Game_Constants_Field<I32,0x11e68>(); ++i) {
            auto team = std::wstring(Label("TEXT_MP_TEAM_NUMBER")->c_str()) + L" " + std::to_wstring(i+1);
            Combo_Item(Player_Key("TEAM", slot), &team, i);
        }
    }
}
void Refresh_Local_Players() {
    auto& menu = Skirmish();
    auto& roster = menu.Players;
    auto* gui = Dialog_Manager_ACS();
    for (int slot = 0; slot < Max_Slots; ++slot) {
        const bool used = slot < roster.Count && slot < menu.Slots;
        const auto& player = roster.Data[slot];
        auto select = [&](const char* field, int id, bool enabled) {
            auto key = Player_Key(field, slot);
            leaf::Set_Gadget_Visible_NY(gui, menu.Dialog, &key, slot < menu.Slots);
            Enable_Choice(key, enabled);
            if (id >= 0) engine::ui::Select_Named_Combobox_Item(gui, menu.Dialog, &key, id);
            else engine::ui::Reset_Named_Combobox_Selection(gui, menu.Dialog, &key);
        };
        select("NAME", slot == 0 ? 0 : used ? player.Difficulty + 2 : 1, slot > 0);
        select("FACTION", used ? player.Faction : -1, used);
        select("COLOR", used ? player.Color : -1, used);
        select("TEAM", used ? player.Team : -1, used);
    }
    if (menu.Selected && menu.Selected->Early) {
        engine::ui::Skirmish_Roster empty;
        leaf::Rebuild_Minimap_Markers_TJ(menu.Selected, menu.Dialog, "IDC_IMAGE", &roster, &empty);
    }
}
void Preview_Skirmish_Map(const engine::maps::Record& map) {
    // 0x1400facb0 prefers the map's texture, then its embedded thumbnail.
    auto& menu = Skirmish();
    auto* gui = Dialog_Manager_ACS();
    const std::string image("IDC_IMAGE");
    std::string name(map.Filename.c_str());
    name.erase(0, name.find_last_of("/\\") + 1);
    if (auto dot = name.rfind('.'); dot != std::string::npos) name.erase(dot);
    name += ".tga";
    const float tint[]{1,1,1,1};
    auto* texture = static_cast<TextureClass*>(leaf::Load_Texture_Wrapper_BT(name.c_str(), 0, 0));
    if (!texture && map.Data && map.DataSize > 0) {
        RAMFileClass thumbnail("temp_map_preview_texture");
        if (thumbnail.Open(FILE_ACCESS_WRITE, false) &&
            thumbnail.Write(map.Data, map.DataSize) == map.DataSize && thumbnail.Close()) {
            if (auto* resource = engine::graphics::Load_Texture_Stream(thumbnail, false, true))
                texture = new TextureClass(resource);
        }
    }
    if (texture) {
        texture->AddRef();
        menu.Preview = texture;
        engine::ui::Set_Named_Custom_Image(gui, menu.Dialog, &image, texture, tint, 2, 1);
    } else {
        const std::string fallback(menu.Mode == 3 ? "Generic_Space.tga" : "Generic_Land.tga");
        leaf::Set_Gadget_Image_By_Name_BS(gui, menu.Dialog, &image, &fallback, tint, 2, 1);
    }
    if (map.Early) leaf::Label_Object_Points_UF(&map, menu.Dialog, image.c_str());
}
void Select_Skirmish_Map() {
    auto& menu = Skirmish();
    auto* gui = Dialog_Manager_ACS();
    const std::string list("IDC_STAGING_MAP_LIST"), image("IDC_IMAGE"), description("IDC_SCENARIO_DESCRIPTION_TEXT_BOX");
    int id = engine::ui::Selected_Named_Listbox_Row_Id(gui, menu.Dialog, &list);
    auto* map = menu.Selected = id >= 0 && static_cast<size_t>(id) < menu.Maps.size() ? menu.Maps[id] : nullptr;
    menu.Slots = map ? std::min(Max_Slots, static_cast<int>(map->Players)) : 0;
    Enable_Choice("IDC_SKIRMISH_START_GAME_BUTTON", map != nullptr);
    leaf::Set_Gadget_Visible_NY(gui, menu.Dialog, &image, map != nullptr);
    leaf::Set_Gadget_Visible_NY(gui, menu.Dialog, &description, 0);
    leaf::Clear_Global_Texture_Rectangles_PA();
    leaf::Clear_Global_Draw_Text_OU();
    leaf::Release_Preview_Texture_LZ();
    if (map) {
        menu.Players.Count = std::min(menu.Players.Count, menu.Slots);
        Copy_ACS(player_profile::Field<String>(menu.Mode == 3 ? &PlayerProfileClass::LastInternetMapSpace :
                                               &PlayerProfileClass::LastInternetMapLand), &map->Filename);
        Save_Profile_ACS();
        Preview_Skirmish_Map(*map);
    }
    Refresh_Local_Players();
}
void Populate_Skirmish_Maps() {
    auto& menu = Skirmish();
    auto* gui = Dialog_Manager_ACS();
    const std::string list("IDC_STAGING_MAP_LIST");
    engine::ui::Clear_Named_Listbox_Rows(gui, menu.Dialog, &list, 0);
    menu.Maps.clear();
    const auto* preferred = player_profile::Field<String>(menu.Mode == 3 ? &PlayerProfileClass::LastInternetMapSpace :
                                                           &PlayerProfileClass::LastInternetMapLand);
    auto* catalog = engine::maps::Get();
    int chosen = -1;
    for (int i = 0; i < catalog->Count; ++i) {
        auto& record = catalog->Records[i];
        if (record.Type != (menu.Mode == 3 ? 2u : 1u) || record.Flags == 0x7fffffff ||
            static_cast<int>(record.Version) < 0 || record.Players < 2 || bool(record.HasData) != menu.Custom ||
            (menu.Mode == 4 && !std::wcsstr(record.UpperName.c_str(), L"CONTROL"))) continue;
        int id = static_cast<int>(menu.Maps.size());
        menu.Maps.push_back(&record);
        if (!_stricmp(record.Filename.c_str(), preferred->c_str())) chosen = id;
        auto* label = record.DisplayName.Size ? &record.DisplayName : &record.Name;
        engine::ui::Add_Named_Listbox_Text_Row(gui, menu.Dialog, &list, label, id, nullptr, nullptr, 0, 0, 0, 0);
    }
    leaf::Sort_Dialog_Control_Preserve_Selection_XV(gui, menu.Dialog, &list,
        reinterpret_cast<void*>(&leaf::Compare_Ranked_Wide_Names_KO), 1);
    if (chosen >= 0) engine::ui::Select_Named_Listbox_Id(gui, menu.Dialog, &list, chosen);
    else if (!menu.Maps.empty()) engine::ui::Select_Named_Listbox_Row(gui, menu.Dialog, &list, 0);
    Select_Skirmish_Map();
}
void Update_Player_Choice(const std::string& key) {
    auto& menu = Skirmish();
    auto& roster = menu.Players;
    const int value = engine::ui::Named_Control_Selection_Index_Signed(Dialog_Manager_ACS(), menu.Dialog, &key);
    if (value < 0) return;
    for (int slot = 0; slot < menu.Slots; ++slot) {
        if (slot && key == Player_Key("NAME", slot)) {
            if (value == 1 && slot < roster.Count) {
                for (int i = slot; i + 1 < roster.Count; ++i) {
                    leaf::Assign_Configuration_TR(roster.Data+i, roster.Data+i+1);
                    roster.Data[i].Slot = i;
                }
                --roster.Count;
            } else if (value >= 2 && value <= 4) Set_Opponent(std::min(slot, roster.Count), value-2);
        } else if (slot < roster.Count) {
            auto& player = roster.Data[slot];
            if (key == Player_Key("FACTION", slot) && Playable_Faction(value)) player.Faction = value;
            else if (key == Player_Key("TEAM", slot)) player.Team = value;
            else if (key == Player_Key("COLOR", slot)) {
                for (int i = 0; i < roster.Count; ++i)
                    if (roster.Data[i].Color == value) roster.Data[i].Color = player.Color;
                player.Color = value;
            } else continue;
            if (!slot) {
                *player_profile::Field<int>(&PlayerProfileClass::Faction) = player.Faction;
                *player_profile::Field<int>(&PlayerProfileClass::Color) = player.Color;
                *player_profile::Field<int>(&PlayerProfileClass::Team) = player.Team;
                Save_Profile_ACS();
            }
        } else continue;
        Refresh_Local_Players();
        return;
    }
}
void Skirmish_Message_ACS(const std::wstring& message) {
    const std::wstring ok(L"TEXT_BUTTON_OK"), empty;
    leaf::Show_Dialog_Box_VC(0, &message, &ok, &empty, &empty, nullptr, nullptr, nullptr, nullptr, 0);
}
void Launch_Skirmish() {
    auto& menu = Skirmish();
    auto& roster = menu.Players;
    if (!menu.Selected || roster.Count > menu.Slots) return;
    if (roster.Count < 2) return Skirmish_Message_ACS(L"TEXT_LAN_HOST_MIN_PLAYERS");
    bool team0 = false, team1 = false;
    for (int i = 0; i < roster.Count; ++i) {
        auto& player = roster.Data[i];
        if (!Playable_Faction(player.Faction)) return;
        team0 |= player.Team == 0;
        team1 |= player.Team == 1;
    }
    if (menu.Selected->Early) {
        engine::ui::Skirmish_Roster empty;
        for (int i = 0; i < roster.Count; ++i) {
            int team = roster.Data[i].Team;
            if (leaf::Query_Common_Lobby_Record_Value_CW(team, &roster, &empty) < 0)
                return Skirmish_Message_ACS(L"TEXT_LAN_HOST_MISMATCHED_FACTIONS");
        }
        if (!team0 || !team1) return Skirmish_Message_ACS(L"TEXT_LAN_HOST_NOT_ENOUGH_TEAMS");
    } else if (!team0 || !team1) return Skirmish_Message_ACS(L"TEXT_LAN_HOST_MISMATCHED_TEAMS");
    engine::ui::Close_Skirmish();
    std::memcpy(engine::modes::Manager_Field<void,0xbc>(), &menu.Options, sizeof(menu.Options));
    *engine::modes::Manager_Field<I32,0x20>() = menu.Mode;
    menu.Space = menu.Mode == 3;
    leaf::Restart_Campaign_Battle_ABA();
}
}
namespace leaf {
void Process_Skirmish_Event_ACS(void* argument) {
    auto& menu = Skirmish();
    const auto& event = *static_cast<Staging_Event_ACS*>(argument);
    const std::string key(event.Control.c_str(), event.Control.Size);
    if (event.Kind == 0 || (event.Kind == 1 && key == "IDC_CANCEL_BUTTON")) {
        engine::ui::Close_Skirmish();
        menu.Players.Clear();
        if (menu.From_Single) Initialize_Single_Player_Menu_VD(); else Show_Main_Menu_AAY();
    } else if (event.Kind == 11 && key == "IDC_GAME_TYPE_LIST") {
        int mode = engine::ui::Selected_Named_Listbox_Row_Id(Dialog_Manager_ACS(), menu.Dialog, &key);
        if (mode < 2 || mode > 4 || menu.Mode == mode) return;
        menu.Mode = mode;
        *player_profile::Field<int>(&PlayerProfileClass::LastInternetGameType) = mode-1;
        engine::config::Apply_Multiplayer_Overrides(&menu.Options, mode, 1);
        reimpl::original<void(*)(void*, int)>(0x1404ad000)(&menu.Options, mode);
        Populate_Skirmish_Maps();
    } else if (event.Kind == 11 && key == "IDC_STAGING_MAP_LIST") Select_Skirmish_Map();
    else if (event.Kind == 7) Update_Player_Choice(key);
    else if (event.Kind == 1) {
        if (key == "IDC_SELECT_OPTIONS") engine::ui::Open_Staging_Options(menu.Mode);
        else if (key == "IDC_SELECT_OFFICIAL_MAPS" || key == "IDC_SELECT_CUSTOM_MAPS") {
            menu.Custom = key == "IDC_SELECT_CUSTOM_MAPS";
            Populate_Skirmish_Maps();
        } else if (key == "IDC_SKIRMISH_START_GAME_BUTTON") Launch_Skirmish();
    }
}
REIMPL_REPLACE(0x1400f2690, leaf::Process_Skirmish_Event_ACS);

void Open_Skirmish_Staging_ACS(U8 parent) {
    auto& menu = Skirmish();
    if (menu.Dialog != -1) return;
    if (*engine::config::Game_Constants_Field<U8,0x11e2c>() == 1 && !*engine::application::Demo_Field<U8,0xc>())
        Setup_Main_Menu_AAP();
    auto* gui = Dialog_Manager_ACS();
    const std::string dialog("IDD_SKIRMISH_STAGING_DIALOG"), close("IDC_DIALOG_CLOSE_BUTTON"),
                      types("IDC_GAME_TYPE_LIST"), music("Main_Menu_Music_Event");
    menu.Dialog = Create_Named_Dialog_UZ(gui, &dialog, reinterpret_cast<void*>(&Process_Skirmish_Event_ACS), 0, 1, 1.0f, 1);
    if (menu.Dialog == -1) { Initialize_Single_Player_Menu_VD(); return; }
    menu.From_Single = parent != 0;
    menu.Custom = false;
    Set_Gadget_Visible_NY(gui, menu.Dialog, &close, 0);
    const auto profile = *player_profile::Field<int>(&PlayerProfileClass::LastInternetGameType);
    menu.Mode = profile >= 1 && profile <= 3 ? profile+1 : 2;
    engine::config::Snapshot_Multiplayer_Options(&menu.Options);
    engine::config::Apply_Multiplayer_Overrides(&menu.Options, menu.Mode, 0);
    auto credits = *player_profile::Field<int>(&PlayerProfileClass::LastInternetCredits);
    if (credits != -1) menu.Options.Credits = std::clamp(credits,
        *engine::config::Game_Constants_Field<int,0x1172c>(), *engine::config::Game_Constants_Field<int,0x11730>());
    menu.Options.Game_Timer = *player_profile::Field<U32>(&PlayerProfileClass::LastInternetGameTimer);
    reimpl::original<void(*)(void*, int)>(0x1404ad000)(&menu.Options, menu.Mode);
    Setup_Local_Players();
    auto* style = static_cast<engine::ui::Dialog_Style*>(Find_Override_Record_KW(gui, menu.Dialog, &types, 11));
    int id = 2;
    for (auto* key : {"TEXT_GAME_TYPE_TEAM_LAND", "TEXT_GAME_TYPE_TEAM_SPACE", "TEXT_GAME_TYPE_CAPTURE_CONTROL_POINTS"})
        Dispatch_Named_Dialog_Entry_Thunk(gui, menu.Dialog, &types, Label(key), id++, style->Foreground,
                                          style->Background, 0, 0, 1, 0);
    engine::ui::Select_Named_Listbox_Id(gui, menu.Dialog, &types, menu.Mode);
    Populate_Skirmish_Maps();
    Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(), &music, 13, 0, 0);
}
REIMPL_REPLACE(0x1400f1230, leaf::Open_Skirmish_Staging_ACS);
}
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
namespace {
// Battle-mode receiver at 140088745; story member is passed at 140088aa7.
struct Battle_Mode_ACS { void** Vtable; U8 Pad08[4]; I32 Kind; U8 Pad10[8]; void* Objects; U8 Pad20[0x80]; U8 Story[1]; };
ACS_FIELD(Battle_Mode_ACS, Vtable, 0); ACS_FIELD(Battle_Mode_ACS, Kind, 0xc); ACS_FIELD(Battle_Mode_ACS, Objects, 0x18); ACS_FIELD(Battle_Mode_ACS, Story, 0xa0);
struct Object_Vector_ACS { void* Vtable; void** Data; I32 Count; U32 CapacityFlags; };
ACS_FIELD(Object_Vector_ACS, Data, 8); ACS_FIELD(Object_Vector_ACS, Count, 0x10); ACS_FIELD(Object_Vector_ACS, CapacityFlags, 0x14);
void Destroy_Objects_ACS(Object_Vector_ACS* objects) {
    reimpl::use_original_vtable(objects, 0x140800488);
    if (objects->Data) {
        if (objects->CapacityFlags & 0x80000000) {
            void* heap = (*reimpl::at<void* (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<I32 (*)(void*, U32, void*)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, objects->Data);
        } else game_stl::Game_Delete(objects->Data, 0);
    }
}
}
namespace leaf {
// Rule 15: the close handler has no deliberate return value.
void Close_Battle_End_ACS() {
    if (!engine::ui::Dialog_Activity().Battle_End) return;
    *engine::application::Startup_Field<U8 >(&engine::application::Startup().Recording_Auxiliary) = 0;
    ::tiny::Store_Byte_Field<0x44, 0x0>(engine::ui::Battle_Result_Votes());
    Disable_Entry_By_Id_BP(Dialog_Manager_ACS(), engine::ui::Battle_End().Dialog, 1);
    engine::ui::Dialog_Activity().Battle_End = 0; engine::ui::Battle_End().Dialog = -1; *audio::Saved_Music_Kind_Field<I32>() = -1;
    *audio::Saved_Music_Event_Field<U64>() = 0; *engine::modes::Manager_Field<U8,0x1e1>() = 0;
    if (engine::ui::Battle_End().Forced) {
        I32 kind = engine::ui::Battle_End().Mode;
        if (kind == 1) { Initialize_Lan_Lobby_WE(); return; }
        if (kind == 4) {
            auto** lobby = reimpl::at<void*>(0x1409cf0b0);
            if (!*lobby) {
                void* memory = game_stl::Game_New(16);
                *lobby = memory ? reimpl::original<void* (*)(void*)>(0x140025b30)(memory) : nullptr;
                void* instance = reimpl::at<void>(0x1409cf0a8);
                auto* entries = &foundation::Singleton_Registry();
                if (entries->Last != entries->End) *entries->Last++ = instance;
                else foundation::Append_Singleton_Holder(instance);
            }
            Open_Internet_Lobby_WN(*lobby); return;
        }
        if (*engine::tutorial::Field<void*>(0x80)) return;
        if (kind != 3) { Show_Main_Menu_AAY(); return; }
        Setup_Main_Menu_AAP(); Open_Skirmish_Staging_ACS(1); return;
    }
    if (Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            I32 id = Current_Pointer_Field_4C(::players::Primary_Field<void>());
            auto* ids = &::players::Deferred_Players().Vector;
            bool found = false;
            if (*ids && ::players::Deferred_Players().ActiveCount > 0) {
                for (I32 i = 0; i < ::players::Deferred_Players().ActiveCount; ++i) if ((*ids)[i] == id) { found = i != -1; break; }
            }
            if (!found) { id = Current_Pointer_Field_4C(::players::Primary_Field<void>()); ::players::Append_Deferred_Player(id); }
            Process_Leaving_Players_ABX(1); return;
        }
        Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
        Clear_All_Game_Modes_WP(engine::modes::Manager_Field<void,0x0>());
        Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
        Clear_Link_SB(engine::ui::HUD_Field<void,0x0>()); Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
        engine::ui::Close_All_Dialogs(Dialog_Manager_ACS());
        Setup_Main_Menu_AAP(); Open_Skirmish_Staging_ACS(1); return;
    }
    auto* battle = *engine::modes::Manager_Field<Battle_Mode_ACS*,0x38>();
    // Signature from call site 140088752: RCX receiver only; AL tested.
    if (reinterpret_cast<U8 (*)(void*)>(battle->Vtable[9])(battle)) {
        // Signature from call site 14008875f: RCX receiver only; return ignored.
        reinterpret_cast<void (*)(void*)>(battle->Vtable[8])(battle);
    }
    if (battle->Kind != 0) return;
    void* registry = battle->Objects;
    if (engine::ui::Battle_Summary_Lists().Invade && engine::ui::Battle_Summary_Lists().Target) {
        Object_Vector_ACS objects; reimpl::use_original_vtable(&objects, 0x140800488);
        objects.Data = nullptr; objects.Count = 0; objects.CapacityFlags = 0;
        auto* ids = &engine::ui::Battle_Summary_Lists().Invaders;
        if (ids->Last - ids->First != 0) {
            U32 i = 0;
            do {
                void* object = ::collision::Find_Object_By_Id(registry, static_cast<std::uint32_t>(ids->First[i]));
                if (object) {
                    I32 capacity = static_cast<I32>(objects.CapacityFlags * 2) >> 1;
                    if (objects.Count >= capacity) {
                        I32 growth = capacity / 10; if (growth < 10) growth = 10;
                        Resize_Pointer_Vector_BV(&objects, static_cast<U32>(capacity + growth), 0, 1);
                    }
                    objects.Data[objects.Count++] = object;
                }
                ++i;
            } while (static_cast<U64>(i) < static_cast<U64>(ids->Last - ids->First));
            if (objects.Count > 0) {
                void* memory = game_stl::Game_New(0x250);
                void* event = memory ? Construct_Invade_Event_QQ(memory) : nullptr;
                Copy_Values_Into_Table_Record_Entry(event, &objects, engine::ui::Battle_Summary_Lists().Target, -1, 1);
                Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
            }
        }
        Destroy_Objects_ACS(&objects);
    }
    if (!engine::ui::Battle_End().Continue_Vote) {
        while (*engine::modes::Manager_Field<I32,0x2c>() > 0 && !reimpl::original<bool (*)(void*)>(0x14028af00)(engine::modes::Manager_Field<void,0x0>())) Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(), 1);
        Queue_Player_Playback_US(engine::modes::Manager_Field<void,0x0>(), 0);
    }
    Cancel_Active_Story_Speech_ABC((*engine::modes::Manager_Field<Battle_Mode_ACS*,0x38>())->Story);
    Post_Generic_Story_Trigger_UR((*engine::modes::Manager_Field<Battle_Mode_ACS*,0x38>())->Story, "battle_end_closed");
}
REIMPL_REPLACE(0x1400884c0, leaf::Close_Battle_End_ACS);
}
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
namespace leaf {
// Rule 15: callback paths leave only residual RAX.
void Process_Battle_End_Event_ACS(void* value) {
    auto* event = static_cast<Staging_Event_ACS*>(value);
    static const bool trace_results=engine::development::Background()&&engine::development::Environment("EAW_FORK_SPACE_TACTICAL_RETREAT")=="1";
    static unsigned trace_count=0;
    if(trace_results&&event->Kind!=12&&trace_count<32){++trace_count;std::fprintf(stderr,"Fork retreat results callback trace: kind=%d name=%.*s top=%u dialog=%d vote=%u pause=%d input=%u read_only=1 no_success=1\n",event->Kind,static_cast<int>(event->Control.Size),event->Control.c_str(),unsigned(Back_Entry_Has_Id(Dialog_Manager_ACS(),engine::ui::Battle_End().Dialog)),engine::ui::Battle_End().Dialog,unsigned(engine::ui::Battle_End().Continue_Vote),*engine::modes::Manager_Field<I32,0x2c>(),unsigned(engine::application::Current().Input_Enabled));std::fflush(stderr);}
    if (!Back_Entry_Has_Id(Dialog_Manager_ACS(), engine::ui::Battle_End().Dialog)) return;
    if (event->Kind == 0 || (event->Kind == 14 && (event->Value == 13 || event->Value == 32))) {
        if (engine::ui::Battle_End().Continue_Vote) Refresh_Continue_Button_QB(); else Close_Battle_End_ACS();
        return;
    }
    if (event->Kind == 1) {
        if (Is_Control_ACS(event, "IDC_CONTINUE_BUTTON", 19)) {
            if (engine::ui::Battle_End().Continue_Vote) Refresh_Continue_Button_QB(); else Close_Battle_End_ACS();
        }
        if (Is_Control_ACS(event, "IDC_LAND_INVADE_BUTTON", 22)) { engine::ui::Battle_Summary_Lists().Invade = 1; Close_Battle_End_ACS(); }
        if (Is_Control_ACS(event, "IDC_SAVE_REPLAY_BUTTON", 22)) Open_Save_Replay_Dialog_ACS();
        return;
    }
    if (event->Kind == 4) {
        bool yours = Is_Control_ACS(event, "IDC_YOUR_SCROLLBAR", 18);
        if (!yours && !Is_Control_ACS(event, "IDC_ENEMY_SCROLLBAR", 19)) return;
        String key; Literal32_ACS(&key, yours ? "IDC_YOUR_SCROLLBAR" : "IDC_ENEMY_SCROLLBAR", yours ? 18 : 19);
        float fraction = Find_Float_Field_By_Id_And_Key(Dialog_Manager_ACS(), engine::ui::Battle_End().Dialog, Text_ACS(&key)); game_stl::Tidy(&key);
        float position = static_cast<float>(engine::ui::Battle_Summary_Lists().Limit[yours?0:1]) * fraction;
        position += *reimpl::at<float>(0x1408007c0); // 0.5f, original addss rounding.
        I32 index = static_cast<I32>(position);
        auto* current = &engine::ui::Battle_Summary_Lists().Offset[yours?0:1];
        if (index != *current) { *current = index; Refresh_Battle_Units_UL(); }
        return;
    }
    if (event->Kind != 12) return;
    if (engine::ui::Battle_End().Continue_Vote) {
        if (*reimpl::at<U8>(0x140a61d24)) {
            I32 votes = reimpl::original<I32 (*)(void*, I32, I32)>(0x140490750)(engine::ui::Battle_Result_Votes(), 2, 0);
            if (votes == Count_Flagged62_And_180(::players::Primary_Field<void>())) {
                void* memory = game_stl::Game_New(0x50);
                void* eventObject = memory ? reimpl::original<void* (*)(void*)>(0x1404adfd0)(memory) : nullptr;
                reimpl::original<void (*)(void*, U8)>(0x1404ae100)(eventObject, 0);
                Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), eventObject);
                ::tiny::Store_Byte_Field<0x44, 0x0>(engine::ui::Battle_Result_Votes());
            }
        }
        Update_Countdown_Text_TN(); Poll_Dialog_Votes_SY(engine::ui::Battle_Result_Votes());
        if (*engine::modes::Manager_Field<I32,0x2c>() <= 0) Close_Battle_End_ACS();
    }
    if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
    if (*audio::Music_Field<I32,0xc>() == -1 && *audio::Saved_Music_Kind_Field<I32>() != -1 && *audio::Saved_Music_Event_Field<void*>()) {
        Queue_Playback_TX(audio::Music_Field<void,0x0>(), *audio::Saved_Music_Event_Field<void*>(), *audio::Saved_Music_Kind_Field<I32>(), 0, 0);
        *audio::Saved_Music_Kind_Field<I32>() = -1; *audio::Saved_Music_Event_Field<void*>() = nullptr;
    }
}
REIMPL_REPLACE(0x140088af0, leaf::Process_Battle_End_Event_ACS);
}
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
namespace {
struct Credits_Player_ACS { U8 Pad00[0x70]; float Credits; };
ACS_FIELD(Credits_Player_ACS, Credits, 0x70);
I32 Buy_List_Index_ACS(bool literal) {
    String key;
    if (literal) Literal32_ACS(&key, 0x1408172e0, 31);
    else { Empty_ACS(&key); leaf::Assign_String_TA(&key, "IDC_SKIRMISH_BUY_FORCES_LISTBOX", 31); }
    I32 index = engine::ui::Selected_Named_Listbox_Row_Id(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11d88), Text_ACS(&key));
    game_stl::Tidy(&key); return index;
}
void Select_Buy_List_ACS(I32 index, bool literal) {
    String key;
    if (literal) Literal32_ACS(&key, 0x1408172e0, 31);
    else { Empty_ACS(&key); leaf::Assign_String_TA(&key, "IDC_SKIRMISH_BUY_FORCES_LISTBOX", 31); }
    engine::ui::Select_Named_Listbox_Id(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11d88), Text_ACS(&key), index); game_stl::Tidy(&key);
}
void Rebuild_Buy_List_ACS() { leaf::Populate_Skirmish_Buy_List_YF(); leaf::Refresh_Credits_Balance_WA(); }
void Buy_Force_ACS() {
    I32 index = Buy_List_Index_ACS(true);
    if (leaf::Buy_Selected_Skirmish_Force_ZC()) {
        if (*engine::modes::Manager_Field<void*,0x38>()) reimpl::original<void (*)()>(0x1400ee3c0)();
        else { Rebuild_Buy_List_ACS(); Select_Buy_List_ACS(index, true); }
    }
}
void Bad_Purchase_ACS() { leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), *audio::Audio_Constants_Field<void*,0x68>(), 0.0f, 0, 0); }
}
namespace leaf {
// Rule 15: all paths end in UI calls/string cleanup with residual RAX.
void Process_Buy_Forces_Event_ACS(void* value) {
    auto* event = static_cast<Staging_Event_ACS*>(value);
    if (event->Kind == 0) {
        U8 parent = *reimpl::at<I32>(0x140a11d8c) == 3;
        if (*reimpl::at<U8>(0x140a62210)) {
            Disable_Entry_By_Id_BP(Dialog_Manager_ACS(), *reimpl::at<I32>(0x140a11d88), 1);
            *reimpl::at<I32>(0x140a11d88) = -1; *reimpl::at<U8>(0x140a62210) = 0;
        }
        if (!*engine::modes::Manager_Field<void*,0x38>()) Open_Skirmish_Staging_ACS(parent);
        return;
    }
    if (event->Kind == 12) {
        if (*engine::modes::Manager_Field<void*,0x38>()) {
            auto* player = static_cast<Credits_Player_ACS*>(Current_Pointer(::players::Primary_Field<void>()));
            *reimpl::at<I32>(0x140a62218) = static_cast<I32>(player->Credits); Rebuild_Buy_List_ACS();
        }
        return;
    }
    if (event->Kind == 10) { if (Is_Control_ACS(event, 0x1408172e0, 31)) Buy_Force_ACS(); return; }
    if (event->Kind != 1) return;
    if (Is_Control_ACS(event, "IDC_BUY_BUTTON", 14)) Buy_Force_ACS(); // Original compares immediate character constants.
    if (Is_Control_ACS(event, 0x140817280, 15)) {
        I32 selection = Buy_List_Index_ACS(true);
        bool sold = false;
        auto* purchased = reimpl::at<Object_Vector_ACS>(0x140a11da8);
        if (purchased->Count != 0) {
            I32 index = Buy_List_Index_ACS(true);
            String unused; Empty_ACS(&unused);
            if (index != -1) {
                void* type = reimpl::at<Object_Vector_ACS>(0x140a11d90)->Data[index];
                I32 matches = 0;
                for (I32 i = 0, count = purchased->Count; i < count; ++i) if (purchased->Data[i] == type) ++matches;
                if (matches > 0) {
                    *reimpl::at<U32>(0x140a62218) += Get_Type_Cost_VS(type, nullptr);
                    Remove_First_Vector_Pointer_BV(purchased, &type); Rebuild_Buy_List_ACS(); Select_Buy_List_ACS(selection, true); sold = true;
                }
            }
        }
        if (!sold) Bad_Purchase_ACS();
    }
    if (Is_Control_ACS(event, 0x140817290, 19)) {
        I32 index = Buy_List_Index_ACS(false);
        auto* purchased = reimpl::at<Object_Vector_ACS>(0x140a11da8);
        if (!purchased->Count) Bad_Purchase_ACS();
        else {
            foundation::free_dynamic_vector_storage(purchased);
            *reimpl::at<U32>(0x140a62218) = *reimpl::at<U32>(0x140a62214);
            Rebuild_Buy_List_ACS(); Select_Buy_List_ACS(index, false);
        }
    }
    if (Is_Control_ACS(event, 0x1408172a8, 15)) {
        if (*reimpl::at<I32>(0x140a11d8c) == 3) { Restart_Campaign_Battle_ABA(); reimpl::original<void (*)()>(0x1400ee3c0)(); }
    } else if (Is_Control_ACS(event, 0x1408159a8, 15)) {
        U8 parent = *reimpl::at<I32>(0x140a11d8c) == 3;
        reimpl::original<void (*)()>(0x1400ee3c0)();
        if (!*engine::modes::Manager_Field<void*,0x38>()) Open_Skirmish_Staging_ACS(parent);
    }
}
REIMPL_REPLACE(0x1400ee400, leaf::Process_Buy_Forces_Event_ACS);
}
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
namespace {
struct Campaign_Choices_ACS {
    game_stl::Vector<void*> Values{};
    ~Campaign_Choices_ACS() { if (Values.First) game_stl::Free_Storage(&Values); }
};
}
namespace leaf {
void Open_Custom_Campaign_ACS(U8 parent) {
    auto& menu = engine::ui::Custom_Campaign();
    if (menu.Dialog != -1) return;
    auto* gui = Dialog_Manager_ACS();
    const std::string name("IDD_CUSTOM_CAMPAIGN_STAGING_DIALOG"), close("IDC_DIALOG_CLOSE_BUTTON"),
                      custom("IDC_SELECT_CUSTOM_MAPS"), list("IDC_STAGING_MAP_LIST");
    menu.Dialog = Create_Named_Dialog_UZ(gui, &name, reinterpret_cast<void*>(&Handle_Campaign_Staging_Event_ACY),
                                         0, 1, 1.0f, 1);
    if (menu.Dialog == -1) { Initialize_Single_Player_Menu_VD(); return; }
    Set_Gadget_Visible_NY(gui, menu.Dialog, &close, 0);
    Invoke_Named_Control_Slot12_RD(gui, menu.Dialog, &custom);
    engine::config::Snapshot_Multiplayer_Options(&menu.Options);
    const auto credits = *player_profile::Field<I32>(&PlayerProfileClass::LastInternetCredits);
    if (credits != -1) menu.Options.Credits = credits;
    menu.Options.Game_Timer = *player_profile::Field<U32>(&PlayerProfileClass::LastInternetGameTimer);
    Campaign_Choices_ACS records;
    Collect_Selected_Objects_UC(engine::resources::Campaigns(), &records.Values, !parent, 1);
    const auto* preferred = player_profile::Field<String>(parent ? &PlayerProfileClass::LastScenarioMap
                                                              : &PlayerProfileClass::LastInternetMapCampaign);
    auto* style = static_cast<engine::ui::Dialog_Style*>(Find_Override_Record_KW(gui, menu.Dialog, &list, 11));
    int chosen = -1;
    for (auto** it = records.Values.First; it != records.Values.Last; ++it) {
        auto* map = static_cast<engine::resources::Campaign_Record*>(*it);
        if (!map || map->Flag260) continue;
        const auto id = static_cast<U32>(menu.Maps.size());
        menu.Maps.push_back(map);
        if (!_stricmp(preferred->c_str(), map->Name.c_str())) chosen = id;
        WString label{};
        engine::ui::Control_Wide_Guard cleanup(label);
        Get_Localized_Name_VV(map, &label);
        Dispatch_Named_Dialog_Entry_Thunk(gui, menu.Dialog, &list, &label, id, style->Foreground,
                                          style->Background, map->DefaultValue, 0, 0, 0);
    }
    Sort_Dialog_Control_Preserve_Selection_XV(gui, menu.Dialog, &list,
        reinterpret_cast<void*>(&Compare_Ranked_Wide_Names_KO), 1);
    if (chosen >= 0) engine::ui::Select_Named_Listbox_Id(gui, menu.Dialog, &list, chosen);
    else if (!menu.Maps.empty()) engine::ui::Select_Named_Listbox_Row(gui, menu.Dialog, &list, 0);
    menu.Difficulty = 1;
    for (const std::string radio : {"IDC_RADIO_CUSTOM_EASY", "IDC_RADIO_CUSTOM_MEDIUM", "IDC_RADIO_CUSTOM_HARD"})
        engine::ui::Set_Named_Listbox_Visible_Count(gui, menu.Dialog, &radio, 1);
    const std::string medium("IDC_RADIO_CUSTOM_MEDIUM");
    Dispatch_Gadget_Flag21_BS(gui, menu.Dialog, &medium, 1);
    engine::ui::Refresh_Campaign_Preview(menu.Dialog, menu.Selected());
    String key;
    Empty_ACS(&key); Assign_String_TA(&key, "IDC_FACTION_COMBO", 17);
    List_Entry_ACS row; Copy_Record58(&row, Find_Override_Record_KW(Dialog_Manager_ACS(), menu.Dialog, Text_ACS(&key), 12)); game_stl::Tidy(&key);
    I32 lastFaction = -1, count = engine::factions::Primary().Objects.ActiveCount;
    for (I32 i = 0; i < count; ++i) {
        auto* faction = (reinterpret_cast<Faction_ACS**>(engine::factions::Primary().Objects.Vector))[i];
        if (faction && faction->Enabled) {
            Empty_ACS(&key); Assign_String_TA(&key, "IDC_FACTION_COMBO", 17);
            engine::ui::Add_Named_Combobox_Item(Dialog_Manager_ACS(), menu.Dialog, Text_ACS(&key), &faction->Name, static_cast<U32>(i), row.Color, row.SelectedColor, 0, 0);
            game_stl::Tidy(&key); lastFaction = i;
        }
    }
    Empty_ACS(&key); Assign_String_TA(&key, "IDC_FACTION_COMBO", 17);
    U64 selection = engine::ui::Named_Control_Selection_Index(Dialog_Manager_ACS(), menu.Dialog, Text_ACS(&key)); game_stl::Tidy(&key);
    if (static_cast<I32>(selection) == -1 && lastFaction >= 0) {
        Empty_ACS(&key); Assign_String_TA(&key, "IDC_FACTION_COMBO", 17);
        engine::ui::Select_Named_Combobox_Item(Dialog_Manager_ACS(), menu.Dialog, Text_ACS(&key), lastFaction); game_stl::Tidy(&key);
    }
    Refresh_Faction_Controls_TN();
    Empty_ACS(&key); Assign_String_TA(&key, "Main_Menu_Music_Event", 21);
    Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(), &key, 13, 0, 0); game_stl::Tidy(&key);
    Destroy_Colors_ACS(&row);
}
REIMPL_REPLACE(0x1400943c0, leaf::Open_Custom_Campaign_ACS);
}
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
namespace leaf {
void Close_Single_Player_ACS() {
    auto& menu = engine::ui::Single_Player();
    if (!menu.Active) return;
    leaf::Disable_Entry_By_Id_BP(Dialog_Manager_ACS(), menu.Dialog, 1);
    menu = {};
}
REIMPL_REPLACE(0x1400e98e0, leaf::Close_Single_Player_ACS);
}
namespace {
void Hint_Key_ACS(String* out, const String* control) {
    constexpr U64 maximum = 0x7fffffffffffffff;
    if (maximum - control->Size < 5) leaf::Throw_Vector_Too_Long_RW();
    U64 sourceSize = control->Size;
    const char* source = control->c_str();
    U64 size = sourceSize + 5, capacity = 15;
    out->Pointer = nullptr; out->Size = 0; out->Capacity = 0;
    char* data = out->Buffer;
    if (size > 15) {
        capacity = size | 15;
        if (capacity > maximum) capacity = maximum;
        else if (capacity < 22) capacity = 22;
        data = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1)); out->Pointer = data;
    }
    out->Size = size; out->Capacity = capacity;
    std::memcpy(data, "Hint_", 5);
    std::memcpy(data + 5, source, static_cast<std::size_t>(sourceSize)); data[size] = 0;
}
}
namespace leaf {
// Rule 15: this event callback returns only residual RAX on every path.
void Process_Single_Player_Event_ACS(void* value) {
    auto* event = static_cast<Staging_Event_ACS*>(value);
    if (event->Kind == 0) {
        Close_Single_Player_ACS();
        if (!engine::ui::Main_Menu_Active()) Show_Main_Menu_AAY();
        return;
    }
    if (event->Kind == 13) {
        String key; Hint_Key_ACS(&key, &event->Control);
        WString text; Empty_ACS(&text);
        bool found = Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(), &key, &text, 0);
        if (!found) {
            wchar_t blank[16]; Format_Wide_Counted_IY(blank, 16, L" ");
            Assign_Wide_Text_TC(&text, blank, std::wcslen(blank));
        }
        float color[4];
        engine::graphics::Color_Constructor<float* (*)(float*, I32, I32, I32, I32)>(color, 255, 255, 255, 255);
        Populate_Wrapped_Dialog_Text_TO("IDC_HINT_LIST", &text, color);

        String control; Empty_ACS(&control); control.Size = 13;
        std::memcpy(control.Buffer, "IDC_HINT_LIST", 13); control.Buffer[13] = 0;
        Set_Gadget_Visible_NY(Dialog_Manager_ACS(), engine::ui::Single_Player().Dialog, Text_ACS(&control), 1); game_stl::Tidy(&control);
        if (found) engine::ui::Single_Player().Hint_Started = engine::ui::Single_Player().Hint_Clock;
        game_stl::Tidy(&text); game_stl::Tidy(&key); return;
    }
    if (event->Kind != 1) return;
    // The back and credits control names are immediate character comparisons.
    if (Is_Control_ACS(event, "IDC_BACK_BUTTON_MAIN", 20)) {
        Close_Single_Player_ACS();
        if (!engine::ui::Main_Menu_Active()) Show_Main_Menu_AAY();
    } else if (Is_Control_ACS(event, "IDC_NEW_CAMPAIGN_BUTTON", 23)) {
        if (!player_profile::Global().TutorialsPlayed.empty()) { Close_Single_Player_ACS(); Show_Main_Campaign_VC(); }
        else {
            Append_Numeric_Token_CU(static_cast<void*>(&player_profile::Global()), -1); Save_Profile_ACS();
            WString no, empty, yes, caption;
            Empty_ACS(&no); Assign_Wide_Text_TC(&no, L"TEXT_BUTTON_NO", 14);
            Empty_ACS(&empty); Assign_Wide_Text_TC(&empty, L"", 0);
            Empty_ACS(&yes); Assign_Wide_Text_TC(&yes, L"TEXT_BUTTON_YES", 15);
            Empty_ACS(&caption); Assign_Wide_Text_TC(&caption, L"TEXT_SUGGEST_TUTORIAL", 21);
            Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(&Tutorial_Map_Event_YN), &caption, &yes, &empty, &no, nullptr, nullptr, nullptr, nullptr, 0);
            game_stl::Tidy(&caption); game_stl::Tidy(&yes); game_stl::Tidy(&empty); game_stl::Tidy(&no);
        }
    } else if (Is_Control_ACS(event, 0x1408158f0, 19)) {
        (void)engine::steam::Get_Lobby();
        reimpl::original<void (*)()>(0x140071ed0)(); // This Steam overlay wrapper ignores incoming RCX.
        String key; Literal32_ACS(&key, 0x1408158f0, 19);
        leaf::Take_Value_90_And_Mark_Q(Dialog_Manager_ACS(), engine::ui::Single_Player().Dialog, Text_ACS(&key)); game_stl::Tidy(&key);
    } else if (Is_Control_ACS(event, "IDC_MENU_CREDITS", 16)) {
        if (*engine::video::Field<void*,0x140b30690>()) Stop_Movie_Rendering_RN(); // Callee ignores incoming RCX.
        if (*engine::application::Demo_Field<U8,0xc>()) reimpl::original<void (*)(void*, U8)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
        engine::ui::Release_Menu_Background(); Close_Single_Player_ACS();
        Play_Movie_WI(engine::video::Receiver(), "Credits", 1, &Show_Main_Menu_AAY, 1, 0);
    } else if (Is_Control_ACS(event, "IDC_CUSTOM_CAMPAIGN_BUTTON", 26)) { Close_Single_Player_ACS(); Open_Custom_Campaign_ACS(1); }
    else if (Is_Control_ACS(event, "IDC_SKIRMISH_GAMES_BUTTON", 25)) {
        Close_Single_Player_ACS(); Open_Skirmish_Staging_ACS(1);
    } else if (Is_Control_ACS(event, "IDC_DEBUG_LOAD_SKIRMISH_MAP_BUTTON", 34)) { Close_Single_Player_ACS(); if (!*reimpl::at<U8>(0x140a61f80)) Open_Load_Map_Dialog_YD(); }
}
REIMPL_REPLACE(0x1400e9920, leaf::Process_Single_Player_Event_ACS);
}
