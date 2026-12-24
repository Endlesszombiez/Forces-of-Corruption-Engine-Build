#include "game/players/color_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/players/required_players.hpp"
#include "game/maps/catalog.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/render/player_palette.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
// LAN lobby and staging callbacks. Original names are unknown; layouts and
// control flow are recovered from the seven round-141 assignment bodies.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_acu/leaf_api_acu.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_xg/leaf_api_xg.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U8 = std::uint8_t;
using String = game_stl::String;
using WString = game_stl::WString;

// GUI event: stack construction at 1400b57xx, reads in all seven callbacks.
struct Event_ACU {
    I32 Kind;
    U32 Pad04;
    String Control;
    U8 Flag;
    U8 Pad29[3];
    I32 Value;
    I32 Previous;
    U8 Pad34[0xc];
    WString Text;
    std::uint64_t Tail[2];
};
static_assert(offsetof(Event_ACU, Kind) == 0);
static_assert(offsetof(Event_ACU, Control) == 8);
static_assert(offsetof(Event_ACU, Flag) == 0x28);
static_assert(offsetof(Event_ACU, Value) == 0x2c);
static_assert(offsetof(Event_ACU, Previous) == 0x30);
static_assert(offsetof(Event_ACU, Text) == 0x40);
static_assert(offsetof(Event_ACU, Tail) == 0x60);
static_assert(sizeof(Event_ACU) == 0x70);

// InternetPlayerClass; constructor 14002c1f0, stride in all broadcaster loops.
struct Player_ACU {
    WString Name;
    WString Game;
    U8 Pad40[0x20];
    U32 State;
    U8 Pad64[0xc];
    U8 NetworkKey[6];
    U8 Pad76[0x1a];
    U32 Color;
    I32 Faction;
    I32 Team;
    I32 Identity;
    I32 Slot;
    U8 Pada4[0x14];
    I32 Role;
    U8 Padbc[4];
    U8 Flags[5];
    U8 Padc5;
    U8 Ready;
    U8 Padc7[0x91];
    U32 Difficulty;
    U8 Pad15c[0x7c];
};
static_assert(offsetof(Player_ACU, Name) == 0);
static_assert(offsetof(Player_ACU, Game) == 0x20);
static_assert(offsetof(Player_ACU, State) == 0x60);
static_assert(offsetof(Player_ACU, NetworkKey) == 0x70);
static_assert(offsetof(Player_ACU, Color) == 0x90);
static_assert(offsetof(Player_ACU, Faction) == 0x94);
static_assert(offsetof(Player_ACU, Team) == 0x98);
static_assert(offsetof(Player_ACU, Identity) == 0x9c);
static_assert(offsetof(Player_ACU, Slot) == 0xa0);
static_assert(offsetof(Player_ACU, Role) == 0xb8);
static_assert(offsetof(Player_ACU, Flags) == 0xc0);
static_assert(offsetof(Player_ACU, Ready) == 0xc6);
static_assert(offsetof(Player_ACU, Difficulty) == 0x158);
static_assert(sizeof(Player_ACU) == 0x1d8);

struct Player_List_ACU {
    void* Vtable;
    Player_ACU* Data;
    I32 Count;
    I32 Capacity;
};
static_assert(offsetof(Player_List_ACU, Data) == 8);
static_assert(offsetof(Player_List_ACU, Count) == 0x10);
static_assert(sizeof(Player_List_ACU) == 0x18);

// Session directory records, stride 0x108 at 1400b3d78.
struct Session_ACU {
    WString Name;
    WString Password;
    U8 Pad40[0x20];
    I32 Row;
    U8 Pad64[0x5c];
    I32 Mode;
    I32 Version;
    I32 Players;
    I32 MaximumPlayers;
    U8 Padd0[0x30];
    U8 PasswordRequired;
    U8 Pad101[7];
};
static_assert(offsetof(Session_ACU, Name) == 0);
static_assert(offsetof(Session_ACU, Password) == 0x20);
static_assert(offsetof(Session_ACU, Row) == 0x60);
static_assert(offsetof(Session_ACU, Mode) == 0xc0);
static_assert(offsetof(Session_ACU, Version) == 0xc4);
static_assert(offsetof(Session_ACU, Players) == 0xc8);
static_assert(offsetof(Session_ACU, MaximumPlayers) == 0xcc);
static_assert(offsetof(Session_ACU, PasswordRequired) == 0x100);
static_assert(sizeof(Session_ACU) == 0x108);

struct Map_ACU {
    String Name;
    U8 Pad20[0x95];
    U8 FixedFactions;
    U8 Padb6[0x172];
    U8 HasOptions;
};
static_assert(offsetof(Map_ACU, Name) == 0);
static_assert(offsetof(Map_ACU, FixedFactions) == 0xb5);
static_assert(offsetof(Map_ACU, HasOptions) == 0x228);

// Saved GUI override returned by 1401c3140; copy at 1400b4fxx.
struct Override_ACU {
    WString Text;
    std::uint64_t Value;
    U32 Data;
    float Foreground[4];
    float Background[4];
    U8 Flag;
    U8 Update;
    U8 Pad4e[2];
    const char* Image;
};
static_assert(offsetof(Override_ACU, Text) == 0);
static_assert(offsetof(Override_ACU, Value) == 0x20);
static_assert(offsetof(Override_ACU, Data) == 0x28);
static_assert(offsetof(Override_ACU, Foreground) == 0x2c);
static_assert(offsetof(Override_ACU, Background) == 0x3c);
static_assert(offsetof(Override_ACU, Flag) == 0x4c);
static_assert(offsetof(Override_ACU, Update) == 0x4d);
static_assert(offsetof(Override_ACU, Image) == 0x50);
static_assert(sizeof(Override_ACU) == 0x58);

template<class T> T& Global_ACU(std::uintptr_t va) { return *reimpl::at<T>(va); }
void* GUI_ACU() { return engine::ui::Primary_GUI_Field<void,0>(); }
void* Network_ACU() { return engine::net::Broadcaster_Field<void>(0x0); }
I32 Staging_ACU() { return Global_ACU<I32>(0x140a11750); }
I32 Lobby_ACU() { return Global_ACU<I32>(0x140a116b0); }
bool Host_ACU() { return Global_ACU<U8>(0x140a61f29) != 0; }
WString& Local_Name_ACU() { return *player_profile::Field<WString>(&PlayerProfileClass::Name); }
const std::string* Native_ACU(const String* s) { return reinterpret_cast<const std::string*>(s); }
const std::wstring* Native_ACU(const WString* s) { return reinterpret_cast<const std::wstring*>(s); }

String Name_ACU(const char* text) {
    String result;
    const auto length = std::strlen(text);
    result.Size = length;
    result.Capacity = length <= 15 ? 15 : length | 15;
    if (length <= 15) std::memcpy(result.Buffer, text, length + 1);
    else {
        result.Pointer = static_cast<char*>(game_stl::Allocate_Bytes(result.Capacity + 1));
        std::memcpy(result.Pointer, text, length + 1);
    }
    return result;
}
WString Empty_Wide_ACU() {
    WString result;
    result.Size = 0;
    result.Capacity = 7;
    result.Pointer = nullptr;
    return result;
}
WString Wide_ACU(const wchar_t* text) {
    WString result = Empty_Wide_ACU();
    leaf::Assign_Wide_Text_TC(&result, text, std::wcslen(text));
    return result;
}
bool Equal_ACU(const WString& a, const WString& b) {
    if (a.Size != b.Size) return false;
    for (std::uint64_t i = 0; i < a.Size; ++i) if (a.c_str()[i] != b.c_str()[i]) return false;
    return true;
}
bool Is_ACU(const Event_ACU* event, const char* text) {
    const auto size = std::strlen(text);
    return event->Control.Size == size && std::memcmp(event->Control.c_str(), text, size) == 0;
}
void Assign_ACU(String* to, const String* from) {
    if (to != from) leaf::Assign_String_TA(to, from->c_str(), from->Size);
}
void Assign_ACU(WString* to, const WString* from) {
    if (to != from) leaf::Assign_Wide_Text_TC(to, from->c_str(), from->Size);
}
void Save_Profile_ACU() { player_profile::Global().PlayerProfileClass::Save(); }
void Set_Profile_Name_ACU(const void* text) { player_profile::Assign_Name(&player_profile::Global(),static_cast<const game_stl::WString*>(text)); }
void Close_Lobby_ACU() { reimpl::original<void (*)()>(0x1400b1c00)(); }
void* Text_ACU(const char* key) { return leaf::Find_Localized_Text_UP(localization::Master_As<void>(), key); }
Player_ACU* Local_Player_ACU() { return static_cast<Player_ACU*>(leaf::Get_Local_Player_Locked_BQ(Network_ACU())); }
Player_List_ACU* Players_ACU(const void* name) {
    WString copy;
    leaf::Copy_Construct_WString(&copy, name);
    // 140335ae0 consumes this by-value copy, as the original call does.
    return static_cast<Player_List_ACU*>(leaf::Get_Players_In_Game_VT(Network_ACU(), &copy));
}
Player_List_ACU* Current_Players_ACU() { return Players_ACU(engine::net::Broadcaster_Field<void>(0x38)); }
Map_ACU* Current_Map_ACU(bool member_tidy = false) {
    String narrow;
    leaf::Construct_Utf8_From_Wide_BV(&narrow, (*engine::net::Broadcaster_Field<WString>(0x78)).c_str());
    auto* map = static_cast<Map_ACU*>(leaf::Find_Named_Record_KL(engine::maps::Get(), &narrow));
    if (member_tidy) leaf::Tidy_String_Member_Entry(&narrow);
    else game_stl::Tidy(&narrow);
    return map;
}
U32 Ticks_ACU() { return engine::timing::Clock_Ticks(); }

// Private recovered GUI helpers have no public declaration: exact callable
// types are taken from their entry reads, including each stack argument.
I32 Selected_ACU(I32 dialog, const char* control) {
    String name = Name_ACU(control);
    const auto result = engine::ui::Selected_Named_Listbox_Row_Id(GUI_ACU(), dialog, &name);
    game_stl::Tidy(&name);
    return result;
}
I32 Current_Row_ACU(I32 dialog, const char* control, WString* output, float* colors) {
    String name = Name_ACU(control);
    const auto result = static_cast<I32>(leaf::Get_Dialog_Current_Text_US(GUI_ACU(), dialog, Native_ACU(&name), output, colors, colors));
    game_stl::Tidy(&name);
    return result;
}
I32 Read_Row_ACU(I32 dialog, const char* control, WString* output) {
    String name = Name_ACU(control);
    I32 result = static_cast<I32>(leaf::Read_Entry_Wide_Text_BP(GUI_ACU(), dialog, Native_ACU(&name), output, nullptr, nullptr, nullptr));
    game_stl::Tidy(&name);
    return result;
}
void Read_Edit_ACU(I32 dialog, const char* control, WString* output) {
    String name = Name_ACU(control);
    leaf::Get_Gadget_Wide_Name_TY(GUI_ACU(), dialog, Native_ACU(&name), output);
    game_stl::Tidy(&name);
}
void Enable_ACU(I32 dialog, const char* control, bool enable) {
    String name = Name_ACU(control);
    if (enable) leaf::Named_Control_Slot11_RA(GUI_ACU(), dialog, Native_ACU(&name));
    else leaf::Invoke_Named_Control_Slot12_RD(GUI_ACU(), dialog, Native_ACU(&name));
    game_stl::Tidy(&name);
}
void Visible_ACU(I32 dialog, const char* control, U8 visible) {
    String name = Name_ACU(control);
    leaf::Set_Gadget_Visible_NY(GUI_ACU(), dialog, Native_ACU(&name), visible);
    game_stl::Tidy(&name);
}
void Select_ACU(I32 dialog, const char* control) {
    String name = Name_ACU(control);
    leaf::Select_Named_Gadget_PC(GUI_ACU(), dialog, &name, 1);
    game_stl::Tidy(&name);
}
void Set_Text_ACU(I32 dialog, const char* control, const void* text, bool edit = false) {
    String name = Name_ACU(control);
    if (edit) leaf::Set_Named_Control_Text_UC(GUI_ACU(), dialog, &name, text);
    else leaf::Set_Gadget_Text_NY(GUI_ACU(), dialog, Native_ACU(&name), const_cast<void*>(text));
    game_stl::Tidy(&name);
}
void Set_Row_ACU(I32 dialog, const char* control, I32 row) {
    String name = Name_ACU(control);
    engine::ui::Select_Named_Combobox_Item(GUI_ACU(), dialog, &name, row);
    game_stl::Tidy(&name);
}
void Post_Chat_ACU(I32 dialog, std::uintptr_t counter_va, const char* key, const char* control, float* colors) {
    String name = Name_ACU(control);
    I32 index = Global_ACU<I32>(counter_va);
    Global_ACU<I32>(counter_va) = static_cast<I32>(static_cast<U32>(index) + 1);
    void* text = Text_ACU(key);
    leaf::Dispatch_Named_Dialog_Entry_Thunk(GUI_ACU(), dialog, Native_ACU(&name), text, static_cast<U32>(index), colors, colors, 0, 0, 1, 0);
    game_stl::Tidy(&name);
}
void Chat_ACU(I32 dialog, std::uintptr_t counter_va, const char* key, I32 color, const char* control = reimpl::at<const char>(0x140815150) /* IDC_LAN_CHAT_LIST */, bool dirty_before_destroy = false) {
    float colors[4];
    leaf::Copy_Float4(colors, static_cast<const float*>(engine::graphics::Palette_Color(color)));
    Post_Chat_ACU(dialog, counter_va, key, control, colors);
    if (dirty_before_destroy) Global_ACU<U8>(0x140a61f2a) = 1;

}
void Validation_Error_ACU(I32 reason, bool host) {
    float colors[4];
    leaf::Copy_Float4(colors, static_cast<const float*>(engine::graphics::Palette_Color(10)));
    if (Global_ACU<U8>(0x140a62283) == 0) {
        Post_Chat_ACU(Staging_ACU(), 0x140a61f2c, reimpl::at<const char>(0x140800290) /* TEXT_LAN_HOST_MISMATCHED_TEAMS */, reimpl::at<const char>(0x140815150) /* IDC_LAN_CHAT_LIST */, colors);
        if (host) Global_ACU<U8>(0x140a61f2a) = 1;
    } else if (reason == 0) Post_Chat_ACU(Staging_ACU(), 0x140a61f2c, reimpl::at<const char>(0x140815228) /* TEXT_LAN_HOST_NOT_ENOUGH_TEAMS */, reimpl::at<const char>(0x140815150) /* IDC_LAN_CHAT_LIST */, colors);
    else if (reason == 1) Post_Chat_ACU(Staging_ACU(), 0x140a61f2c, reimpl::at<const char>(0x140815248) /* TEXT_LAN_HOST_MISMATCHED_FACTIONS */, reimpl::at<const char>(0x140815150) /* IDC_LAN_CHAT_LIST */, colors);

    if (!host) Global_ACU<U8>(0x140a61f2a) = 1;
}
void Add_Choice_ACU(I32 dialog, const char* control, void* text, U32 value, float* foreground, float* background, U8 update) {
    String name = Name_ACU(control);
    engine::ui::Add_Named_Combobox_Item(GUI_ACU(), dialog, &name, text, value, foreground, background, 0, update);
    game_stl::Tidy(&name);
}
void Popup_ACU(std::uintptr_t callback, const wchar_t* text) {
    WString right = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
    WString center = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
    WString left = Wide_ACU(reimpl::at<const wchar_t>(0x1407fff88) /* TEXT_BUTTON_OK */);
    WString caption = Wide_ACU(text);
    leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(callback)), &caption, &left, &center, &right, nullptr, nullptr, nullptr, nullptr, 0);
    game_stl::Tidy(&caption);
    game_stl::Tidy(&left);
    game_stl::Tidy(&center);
    game_stl::Tidy(&right);
}
void Set_Map_Profile_ACU(const String* map, I32 kind) {
    WString wide;
    leaf::Construct_Wide_From_UTF8_BP(&wide, Native_ACU(map));
    leaf::Set_Network_Profile_UT(Network_ACU(), &wide, kind);
    game_stl::Tidy(&wide);
}
void Clamp_Players_ACU(bool copy_profile) {
    auto* players = Current_Players_ACU();
    if (leaf::Clamp_Player_Indices_US(1, players, engine::net::Broadcaster_Field<void>(0xe0)) && copy_profile) leaf::Copy_Local_Profile_UB(Network_ACU());
}
void Play_Chat_Sound_ACU() {
    String name = Name_ACU("GUI_Common_Chat_Send" /* GUI_Common_Chat_Send */);
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &name, 0.0f, 0, 0);
    game_stl::Tidy(&name);
}
} // namespace

namespace leaf {

// 1400b6410: switch table at 1400b93c4; the other two indirect calls
// (1400b8f20/1400b8f7a) are timeGetTime through import slot 1407fd900.
// Rule 15: every return carries only a residual register value.
void Handle_Lan_Staging_Event_ACU(void* raw_event) {
    auto* event = static_cast<Event_ACU*>(raw_event);
    switch (event->Kind) {
    case 0:
        Clear_Player_Name_UU(Network_ACU());
        Clear_Preview_Callbacks_QB();
        Initialize_Lan_Lobby_WE();
        return;
    case 1: {
        if (Is_ACU(event, "IDC_LOAD_GAME" /* IDC_LOAD_GAME */)) {
            void* slots = Collect_Common_Force_Indices_TT();
            if (Global_ACU<U8>(0x140a6207d) == 0) Open_Load_Game_List_YB(slots, 1);
        }
        if (Is_ACU(event, "IDC_LAN_CANCEL_BUTTON" /* IDC_LAN_CANCEL_BUTTON */)) {
            Clear_Player_Name_UU(Network_ACU());
            Clear_Preview_Callbacks_QB();
            Initialize_Lan_Lobby_WE();
        }
        for (I32 which = 0; which < 2; ++which) {
            const bool official = which == 0;
            const char* control = official ? reimpl::at<const char>(0x140800120) /* IDC_SELECT_OFFICIAL_MAPS */ : reimpl::at<const char>(0x140800140) /* IDC_SELECT_CUSTOM_MAPS */;
            const U8 old_flag = Global_ACU<U8>(0x140a62282);
            if (!Is_ACU(event, control) || (official ? old_flag == 0 : old_flag != 0)) continue;
            Global_ACU<U8>(0x140a62282) = official ? 0 : 1;
            String map;
            // Cross-group callee entry: RCX=sret string, EDX/R8D=dialog/mode,
            // R9=control and stack byte=selection; 1400fb950.
            reimpl::original<void* (*)(void*, I32, I32, const char*, U8)>(0x1400fb950)(
                &map, Staging_ACU(), Global_ACU<I32>(0x140a11754), reimpl::at<const char>(0x1408000f0) /* IDC_STAGING_MAP_LIST */, 1);
            if (Global_ACU<I32>(0x140a61f30) == 0) {
                Set_Map_Profile_ACU(&map, 2);
            } else {
                I32 selected = Selected_ACU(Staging_ACU(), reimpl::at<const char>(0x1408000f0) /* IDC_STAGING_MAP_LIST */);
                if (selected >= 0 && selected < Global_ACU<I32>(0x140a12128)) {
                    Assign_ACU(&map, Global_ACU<String*>(0x140a12120) + selected);
                }
                if (official) {
                    Assign_ACU(player_profile::Field<String>(Global_ACU<I32>(0x140a61f30) == 2 ? &PlayerProfileClass::LastInternetMapSpace : &PlayerProfileClass::LastInternetMapLand), &map);
                    Save_Profile_ACU();
                }
                Set_Map_Profile_ACU(&map, -1);
                held::Update_Map_Preview_HELD(map.c_str(), 1, -1);
                Clamp_Players_ACU(true);
                Assign_ACU(reimpl::at<String>(0x140a11798), &map);
            }
            Tidy_String_Member_Entry(&map);
        }
        if (Is_ACU(event, "IDC_LAN_START_GAME_BUTTON" /* IDC_LAN_START_GAME_BUTTON */)) {
            Player_ACU* player = Local_Player_ACU();
            I32 reason = -1;
            if (player != nullptr) {
                if (!Host_ACU()) {
                    if ((*engine::net::Broadcaster_Field<U8>(0x228)) == 0 && !Does_Lobby_Content_Exist_CW(Native_ACU(engine::net::Broadcaster_Field<WString>(0x78)), Global_ACU<I32>(0x140a11f8c))) {
                        Chat_ACU(Staging_ACU(), 0x140a61f2c, reimpl::at<const char>(0x140800270) /* TEXT_MAP_NOT_AVAILABLE_TO_PLAY */, 10);
                        Global_ACU<U8>(0x140a61f2a) = 1;
                    } else {
                        const bool valid = Lobby_Has_Conflicting_Values_NX(Current_Players_ACU(), engine::net::Broadcaster_Field<void>(0xe0), &reason);
                        if (!valid) {
                            Validation_Error_ACU(reason, false);
                        } else {
                            Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140815208) /* IDC_LAN_START_GAME_BUTTON */, false);
                            Update_Local_Profile_UP(Network_ACU(), player, 1);
                            reimpl::original<void (*)()>(0x140101ea0)();
                            Global_ACU<U8>(0x140a61f2a) = 1;
                        }
                    }
                } else {
                    String control = Name_ACU("IDC_STAGING_MAP_LIST" /* IDC_STAGING_MAP_LIST */);
                    U32 rows = engine::ui::Named_Listbox_Row_Count(GUI_ACU(), Staging_ACU(), &control);
                    game_stl::Tidy(&control);
                    if (rows == 0) return;
                    if (Count_Players_In_Game_SV(Network_ACU(), &player->Game) < 2) {
                        Chat_ACU(Staging_ACU(), 0x140a61f2c, reimpl::at<const char>(0x1408002b0) /* TEXT_LAN_HOST_MIN_PLAYERS */, 10, reimpl::at<const char>(0x140815150) /* IDC_LAN_CHAT_LIST */, true);
                    } else if (!Lobby_Has_Conflicting_Values_NX(Current_Players_ACU(), engine::net::Broadcaster_Field<void>(0xe0), &reason)) {
                        Validation_Error_ACU(reason, true);
                    } else {
                        if (*engine::application::Demo_Field<U8,0xc>() != 0) reimpl::original<void (*)(void*, U8)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
                        Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(), 1, engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
                        (*engine::modes::Manager_Field<U32,0xdc>()) = (*engine::net::Broadcaster_Field<U32>(0x194));
                        (*engine::modes::Manager_Field<I32,0x20>()) = Global_ACU<I32>(0x140a11754);
                        *player_profile::Field<U32>(&PlayerProfileClass::LastInternetGameTimer) = Global_ACU<U32>(0x140a622c8);
                        *player_profile::Field<U32>(&PlayerProfileClass::LastInternetCredits) = Global_ACU<U32>(0x140a622b8);
                        // Eight consecutive option dwords, same two movups stores.
                        std::memcpy(engine::modes::Manager_Field<void,0xbc>(), engine::net::Broadcaster_Field<void>(0x174), 0x20);
                        Save_Profile_ACU();
                        Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
                        WString copy;
                        Copy_Construct_WString(&copy, &player->Game);
                        void* players = Collect_Internet_Players_WJ(Network_ACU(), &copy);
                        Assign_Internet_Players_WP(reimpl::at<void>(0x140a11780), players);
                        ::players::Required_Players() = reimpl::at<void>(0x140a11780);
                        Rebuild_Lobby_Players_UZ(::players::Primary_Field<void>());
                        Broadcast_Local_Profile_UG(Network_ACU());
                        Connect_Player_Web_UW();
                        Clear_Preview_Callbacks_QB();
                        Open_Multiplayer_Connect_ABB(1, 1);
                    }
                }
            }
        }
        if (Is_ACU(event, "IDC_SELECT_OPTIONS" /* IDC_SELECT_OPTIONS */)) {
            Global_ACU<U32>(0x140a62208) = Global_ACU<U32>(0x140a622d8);
            std::memcpy(reimpl::at<void>(0x140a621e8), reimpl::at<void>(0x140a622b8), 0x20);
            Initialize_Advanced_Options_VI(Global_ACU<U8>(0x140a61f29), Global_ACU<void*>(0x140a61f38), Global_ACU<I32>(0x140a61f30), -1, Global_ACU<I32>(0x140a11754));
        }
        return;
    }
    case 6:
        if (Is_ACU(event, "IDC_LAN_CHAT_EDIT" /* IDC_LAN_CHAT_EDIT */) && event->Text.Size != 0) {
            Send_Wide_Packet_UC(Network_ACU(), &event->Text);
            Play_Chat_Sound_ACU();
            WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
            Set_Text_ACU(Staging_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */, &empty, true);
            game_stl::Tidy(&empty);
            Select_ACU(Staging_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */);
        }
        return;
    case 7: {
        const I32 previous = event->Previous;
        const std::uintptr_t tables[] = {0x140a11f90, 0x140a11fe0, 0x140a12030};
        for (I32 kind = 0; kind < 3; ++kind) {
            const auto* controls = reimpl::at<const char*>(tables[kind]);
            for (I32 slot = 0; slot < 9; ++slot) {
                if (!Is_ACU(event, controls[slot])) continue;
                WString name = Empty_Wide_ACU();
                float colors[4];
                Float4_Set_One(colors);
                I32 row = Current_Row_ACU(Staging_ACU(), reimpl::at<const char*>(0x140a11f40)[slot], &name, colors);
                const bool local = (kind == 0 || row != -1) && Equal_ACU(name, Local_Name_ACU());
                if (local) {
                    WString value = Empty_Wide_ACU();
                    const I32 selected = Current_Row_ACU(Staging_ACU(), controls[slot], &value, colors);
                    if ((kind == 0 || selected != -1) && event->Value != -1) {
                        I32 chosen = event->Value;
                        if (kind == 2) {
                            chosen = selected;
                            const I32 limit = Global_ACU<I32>(0x140a62290);
                            if (limit <= chosen) {
                                chosen = limit - 1 < 0 ? 0 : limit - 1;
                                Set_Row_ACU(Staging_ACU(), controls[slot], chosen);
                            }
                        }
                        *player_profile::Field<I32>(kind == 0 ? &PlayerProfileClass::Faction : kind == 1 ? &PlayerProfileClass::Color : &PlayerProfileClass::Team) = chosen;
                        Save_Profile_ACU();
                        if (auto* player = Local_Player_ACU()) {
                            if (kind == 0) player->Faction = event->Value;
                            else if (kind == 1) player->Color = static_cast<U32>(event->Value);
                            else player->Team = chosen;
                            Copy_Local_Profile_UB(Network_ACU());
                        }
                    }
                    game_stl::Tidy(&value);
                } else if (Host_ACU()) {
                    auto* player = reimpl::original<Player_ACU* (*)(void*, I32)>(0x140334fd0)(Network_ACU(), slot);
                    if (kind == 0) {
                        I32 excluded = reimpl::original<I32 (*)(void*, I32)>(0x140335020)(Network_ACU(), slot);
                        if (player != nullptr && excluded != -1) {
                            Map_ACU* map = nullptr;
                            if (Global_ACU<I32>(0x140a11754) != 1) map = Current_Map_ACU();
                            I32 faction = event->Value;
                            if (map == nullptr || map->FixedFactions == 0) faction = static_cast<I32>(Fix_Faction_Mismatch_WF(Network_ACU(), faction, nullptr, excluded));
                            player->Faction = faction;
                            player->Flags[1] = 1;
                        }
                    } else if (player != nullptr) {
                        if (kind == 1) player->Color = static_cast<U32>(event->Value);
                        else player->Team = event->Value;
                        player->Flags[1] = 1;
                    }
                }

                game_stl::Tidy(&name);
                break;
            }
        }
        if (!Host_ACU()) { Global_ACU<U8>(0x140a61f2a) = 1; return; }
        const auto* controls = reimpl::at<const char*>(0x140a11f40);
        for (I32 slot = 1; slot < 9; ++slot) {
            if (!Is_ACU(event, controls[slot])) continue;
            WString name = Empty_Wide_ACU();
            float colors[4];
            Float4_Set_One(colors);
            const I32 choice = Current_Row_ACU(Staging_ACU(), controls[slot], &name, colors);
            auto remove_player = [&] {
                auto* players = Current_Players_ACU();
                for (I32 i = 0; i < players->Count; ++i) {
                    if (players->Data[i].Slot == slot) { Select_Broadcast_Player_Slot_UR(Network_ACU(), slot); break; }
                }
            };
            if (choice == 0) {
                if (previous == 1) remove_player();
                else if (static_cast<U32>(previous) - 2 < 3) Remove_Global_Configuration_UA(slot);
            } else if (choice == 1) {
                if (static_cast<U32>(previous) - 2 < 3) Remove_Global_Configuration_UA(slot);
            } else if (choice >= 2 && choice <= 4) {
                const U32 difficulty = reimpl::original<U32 (*)(I32)>(0x140101260)(choice);
                if (previous != choice) {
                    WString value = Empty_Wide_ACU();
                    float more_colors[4];
                    Float4_Set_One(more_colors);
                    const I32 team = Current_Row_ACU(Staging_ACU(), reimpl::at<const char*>(0x140a12030)[slot], &value, more_colors);
                    const I32 faction = Current_Row_ACU(Staging_ACU(), reimpl::at<const char*>(0x140a11f90)[slot], &value, more_colors);
                    const I32 selected_color = Current_Row_ACU(Staging_ACU(), reimpl::at<const char*>(0x140a11fe0)[slot], &value, more_colors);
                    if (previous == 1) remove_player();
                    else if (static_cast<U32>(previous) - 2 < 3) Remove_Global_Configuration_UA(slot);
                    Player_ACU player;
                    Construct_Internet_Player_UB(&player);
                    player.Faction = *player_profile::Field<I32>(&PlayerProfileClass::Faction) ^ 1;
                    player.Color = static_cast<U32>(slot);
                    player.State = 0;
                    player.Flags[0] = 1;
                    player.Flags[1] = 1;
                    player.Flags[3] = 1;
                    player.Flags[4] = 0;
                    player.Team = 1;
                    player.Slot = slot;
                    player.Difficulty = difficulty;
                    if (team != -1 && selected_color != -1 && faction != -1) { player.Color = static_cast<U32>(selected_color); player.Faction = faction; player.Team = team; }
                    if (reimpl::original<void* (*)(void*, I32)>(0x140331d10)((&engine::factions::Primary()), player.Faction) == nullptr) player.Faction = 0;
                    player.Identity = -1;
                    U8 used[9] = {};
                    auto* all = engine::net::Broadcaster_Field<Player_List_ACU>(0xe0);
                    for (I32 i = 0; i < all->Count; ++i) if (static_cast<U32>(all->Data[i].Identity) <= 8) used[all->Data[i].Identity] = 1;
                    for (I32 i = 0; i < 9; ++i) if (used[i] == 0) { player.Identity = i; break; }
                    const char* key = choice == 2 ? reimpl::at<const char>(0x140800318) /* TEXT_AI_EASY_PLAYER_NAME */ : choice == 3 ? reimpl::at<const char>(0x140800338) /* TEXT_AI_MEDIUM_PLAYER_NAME */ : reimpl::at<const char>(0x140800358) /* TEXT_AI_HARD_PLAYER_NAME */;
                    Assign_ACU(&player.Name, static_cast<WString*>(Text_ACU(key)));
                    reimpl::original<void (*)(void*, void*)>(0x14033a010)(Network_ACU(), &player);
                    Add_Broadcast_Player_TE(Network_ACU(), &player);
                    const U32 color = Fix_Player_Color_Clash_WD(Network_ACU(), player.Color, nullptr, all->Count - 1);
                    all->Data[all->Count - 1].Color = color;
                    Map_ACU* map = nullptr;
                    if (Global_ACU<I32>(0x140a11754) != 1) map = Current_Map_ACU();
                    if (map == nullptr || map->FixedFactions == 0) {
                        U32 fixed = Fix_Faction_Mismatch_WF(Network_ACU(), player.Faction, nullptr, all->Count - 1);
                        all->Data[all->Count - 1].Faction = static_cast<I32>(fixed);
                    }
                    Destroy_Internet_Player_KO(&player);

                    game_stl::Tidy(&value);
                }
            }
            Refresh_AI_Player_Choices_UY(Staging_ACU());

            game_stl::Tidy(&name);
            break;
        }
        Global_ACU<U8>(0x140a61f2a) = 1;
        return;
    }
    case 11:
        if (Is_ACU(event, "IDC_STAGING_MAP_LIST" /* IDC_STAGING_MAP_LIST */) && Host_ACU()) {
            String map;
            if (Global_ACU<I32>(0x140a61f30) == 0) {
                auto* info = Global_ACU<Map_ACU**>(0x140a12138)[event->Previous];
                Global_ACU<Map_ACU*>(0x140a61f38) = info;
                if (info != nullptr) {
                    Copy_String_Construct(&map, &info->Name);
                    String profile = Name_ACU(map.c_str());
                    Assign_ACU(player_profile::Field<String>(&PlayerProfileClass::LastInternetMapCampaign), &profile);
                    game_stl::Tidy(&profile);
                    Save_Profile_ACU();
                    Set_Map_Profile_ACU(&map, 2);
                    held::Update_Map_Preview_HELD(map.c_str(), 1, -1);
                    Assign_ACU(reimpl::at<String>(0x140a11798), &map);
                    Tidy_String_Member_Entry(&map);
                }
                info = Global_ACU<Map_ACU*>(0x140a61f38);
                Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140800108) /* IDC_SELECT_OPTIONS */, info != nullptr && info->HasOptions != 0);
            } else {
                Copy_String_Construct(&map, Global_ACU<String*>(0x140a12120) + event->Previous);
                Assign_ACU(player_profile::Field<String>(Global_ACU<I32>(0x140a61f30) == 2 ? &PlayerProfileClass::LastInternetMapSpace : &PlayerProfileClass::LastInternetMapLand), &map);
                Save_Profile_ACU();
                WString wide;
                Construct_Wide_From_UTF8_BP(&wide, Native_ACU(&map));
                Set_Network_Profile_UT(Network_ACU(), &wide, -1);
                held::Update_Map_Preview_HELD(map.c_str(), 1, -1);
                Clamp_Players_ACU(true);
                Assign_ACU(reimpl::at<String>(0x140a11798), &map);
                game_stl::Tidy(&wide);
                Tidy_String_Member_Entry(&map);
            }
        }
        Global_ACU<U8>(0x140a61f2a) = 1;
        return;
    case 12: {
        Map_ACU* map = Current_Map_ACU(true);
        if (map == nullptr && !Host_ACU() && (*engine::net::Broadcaster_Field<U8>(0x228)) != 0) map = static_cast<Map_ACU*>(Get_Network_Player_Snapshot_TY(Network_ACU()));
        if (map != nullptr && map->FixedFactions != 0) Rebuild_Minimap_Markers_TJ(map, Staging_ACU(), engine::net::Broadcaster_Field<const char>(0x1408002e8) /* IDC_IMAGE */, Current_Players_ACU(), reimpl::at<void>(0xe0));
        reimpl::original<void (*)()>(0x140104290)();
        reimpl::original<void (*)()>(0x140102bd0)();
        reimpl::original<void (*)()>(0x1401039f0)();
        if (Ticks_ACU() - engine::timing::Clock_Origin() - Global_ACU<U32>(0x140a61f34) > 1000) {
            Refresh_Lobby_Players_XG(Current_Players_ACU(), engine::net::Broadcaster_Field<void>(0xe0), 1, Staging_ACU(), Global_ACU<U32>(0x140a61f30));
            Global_ACU<U32>(0x140a61f34) = Ticks_ACU() - engine::timing::Clock_Origin();
            Reassign_Lobby_Player_Slots_WQ();
            // Cross callee's own entry reads ECX and DL (1400fcbxx).
            reimpl::original<void (*)(I32, U8)>(0x1400fcba0)(1, 0);
        }
        if (Host_ACU()) {
            const bool ready = Count_Players_In_Game_SV(Network_ACU(), engine::net::Broadcaster_Field<void>(0x38)) >= 2 && All_Game_Players_Ready_WD(Network_ACU());
            String name = Name_ACU("IDC_LAN_START_GAME_BUTTON" /* IDC_LAN_START_GAME_BUTTON */);
            U8 enabled = engine::ui::Named_Control_Active_Byte(GUI_ACU(), Staging_ACU(), &name);
            game_stl::Tidy(&name);
            if ((ready && enabled == 0) || (!ready && enabled == 1)) Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140815208) /* IDC_LAN_START_GAME_BUTTON */, ready);
        }
        if (Global_ACU<U8>(0x140a61f2a) != 0) {
            Global_ACU<U8>(0x140a61f2a) = 0;
            Select_ACU(Staging_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */);
        }
        return;
    }
    default: return;
    }
}
REIMPL_REPLACE(0x1400b6410, leaf::Handle_Lan_Staging_Event_ACU);

// 1400b4b10. Rule 15: only residual RAX reaches the returns.
void Open_Lan_Staging_ACU(const void* raw_name, U8 host, I32 mode) {
    if (Global_ACU<U8>(0x140a61f28) == 1) return;
    Assign_ACU(reimpl::at<WString>(0x140a11760), static_cast<const WString*>(raw_name));
    Global_ACU<I32>(0x140a11754) = mode;
    Global_ACU<I32>(0x140a61f30) = reimpl::original<I32 (*)(I32)>(0x14028ab20)(mode);
    Global_ACU<U8>(0x140a61f29) = host;
    String name = Name_ACU("IDD_LAN_STAGING_DIALOG" /* IDD_LAN_STAGING_DIALOG */);
    Global_ACU<I32>(0x140a11750) = static_cast<I32>(Create_Named_Dialog_UZ(GUI_ACU(), &name, reimpl::at<void>(0x1400b6410), 0, 1, 1.0f, 1));
    game_stl::Tidy(&name);
    engine::ui::Mark_Dialog_Flag_F2(GUI_ACU(), Staging_ACU());
    WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
    Set_Text_ACU(Staging_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */, &empty, true);
    game_stl::Tidy(&empty);
    Select_ACU(Staging_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */);
    name = Name_ACU("IDC_INTERNET_CHAT_LIST" /* IDC_INTERNET_CHAT_LIST */);
    engine::ui::Set_Named_Control_Active_By_Id(GUI_ACU(), Staging_ACU(), &name, 0);
    game_stl::Tidy(&name);
    Visible_ACU(Staging_ACU(), reimpl::at<const char>(0x1407ffb28) /* IDC_DIALOG_CLOSE_BUTTON */, 0);
    name = Name_ACU("IDC_LAN_CHAT_EDIT" /* IDC_LAN_CHAT_EDIT */);
    engine::ui::Set_Named_Control_Text_Limit(GUI_ACU(), Staging_ACU(), &name, 0x80);
    game_stl::Tidy(&name);
    const auto* controls = reimpl::at<const char*>(0x140a11f40);
    for (I32 slot = 0; slot < 9; ++slot) {
        name = Name_ACU(controls[slot]);
        auto* source = static_cast<Override_ACU*>(Find_Override_Record_KW(GUI_ACU(), static_cast<U32>(Staging_ACU()), &name, 12));
        Override_ACU record;
        Copy_Construct_WString(&record.Text, &source->Text);
        record.Value = source->Value;
        record.Data = source->Data;
        Copy_Float4(record.Foreground, source->Foreground);
        Copy_Float4(record.Background, source->Background);
        record.Flag = source->Flag;
        record.Update = source->Update;
        record.Image = source->Image;
        game_stl::Tidy(&name);
        if (Global_ACU<U8>(0x140a61f29) == 0) {
            WString unavailable = Empty_Wide_ACU();
            Assign_Wide_Text_TC(&unavailable, reimpl::at<wchar_t>(0x140800050), 2);
            Add_Choice_ACU(Staging_ACU(), controls[slot], &unavailable, 1, record.Foreground, record.Background, 1);
            Add_Choice_ACU(Staging_ACU(), controls[slot], &unavailable, 0, record.Foreground, record.Background, 0);
            game_stl::Tidy(&unavailable);
        } else {
            // The control-name temporary is constructed BEFORE localization.
            for (I32 value = 1; value >= 0; --value) {
                name = Name_ACU(controls[slot]);
                void* text = Text_ACU(value == 1 ? reimpl::at<const char>(0x140800028) /* TEXT_OPEN_PLAYER */ : reimpl::at<const char>(0x140800040) /* TEXT_NO_PLAYER */);
                engine::ui::Add_Named_Combobox_Item(GUI_ACU(), Staging_ACU(), &name, text, static_cast<U32>(value), record.Foreground, record.Background, 0, static_cast<U8>(value));
                game_stl::Tidy(&name);
            }
        }
        const char* keys[] = {reimpl::at<const char>(0x140800058) /* TEXT_EASY_AI_PLAYER */, reimpl::at<const char>(0x140800070) /* TEXT_MEDIUM_AI_PLAYER */, reimpl::at<const char>(0x140800088) /* TEXT_HARD_AI_PLAYER */};
        for (U32 i = 0; i < 3; ++i) {
            name = Name_ACU(controls[slot]);
            void* text = Text_ACU(keys[i]);
            engine::ui::Add_Named_Combobox_Item(GUI_ACU(), Staging_ACU(), &name, text, i + 2, record.Foreground, record.Background, 0, 0);
            game_stl::Tidy(&name);
        }


        game_stl::Tidy(&record.Text);
    }
    Initialize_Player_Setup_Dialog_VA(Staging_ACU(), host, Global_ACU<I32>(0x140a11754));
    (*engine::net::Broadcaster_Field<U32>(0x194)) = Global_ACU<U32>(0x140a622d8);
    std::memcpy(engine::net::Broadcaster_Field<void>(0x174), reimpl::at<void>(0x140a622b8), 0x20);
    Broadcast_Network_Setup_UO(Network_ACU());
    if (host == 0) {
        for (const char* control : {reimpl::at<const char>(0x140800120) /* IDC_SELECT_OFFICIAL_MAPS */, reimpl::at<const char>(0x140800140) /* IDC_SELECT_CUSTOM_MAPS */, reimpl::at<const char>(0x1408000f0) /* IDC_STAGING_MAP_LIST */, reimpl::at<const char>(0x140800108) /* IDC_SELECT_OPTIONS */}) Visible_ACU(Staging_ACU(), control, 0);
        Broadcast_Lan_Save_Game_List();
    } else {
        Visible_ACU(Staging_ACU(), reimpl::at<const char>(0x1408000a0) /* IDC_GAME_OPTIONS_CLIENT_DISPLAY_LEFT */, 0);
        Visible_ACU(Staging_ACU(), reimpl::at<const char>(0x1408000c8) /* IDC_GAME_OPTIONS_CLIENT_DISPLAY_RIGHT */, 0);
        String map;
        reimpl::original<void* (*)(void*, I32, I32, const char*, U8)>(0x1400fb950)(&map, Staging_ACU(), Global_ACU<I32>(0x140a11754), reimpl::at<const char>(0x1408000f0) /* IDC_STAGING_MAP_LIST */, 1);
        Assign_ACU(reimpl::at<String>(0x140a11798), &map);
        if (Global_ACU<I32>(0x140a61f30) != 0) {
            I32 selected = Selected_ACU(Staging_ACU(), reimpl::at<const char>(0x1408000f0) /* IDC_STAGING_MAP_LIST */);
            if (selected != -1) {
                // Complete original event (0x70 bytes); only its padding is unwritten.
                Event_ACU event;
                event.Kind = 11;
                event.Control = Name_ACU("IDC_STAGING_MAP_LIST" /* IDC_STAGING_MAP_LIST */);
                event.Flag = 0;
                event.Value = 0;
                event.Previous = selected;
                std::memset(event.Pad34, 0, 8);
                event.Text = Empty_Wide_ACU();
                event.Tail[0] = event.Tail[1] = 0;
                Handle_Lan_Staging_Event_ACU(&event);
                event.Kind = -1;
                event.Control.Size = 0;
                const_cast<char*>(event.Control.c_str())[0] = 0;
                event.Flag = 0;
                event.Value = event.Previous = 0;
                std::memset(event.Pad34, 0, 8);
                event.Tail[0] = event.Tail[1] = 0;
                event.Text.Size = 0;
                const_cast<wchar_t*>(event.Text.c_str())[0] = 0;
                game_stl::Tidy(&event.Text);
                game_stl::Tidy(&event.Control);
            }
        }
        if (Global_ACU<I32>(0x140a61f30) == 0) {
            Set_Map_Profile_ACU(reimpl::at<String>(0x140a11798), 2);
        } else {
            Set_Map_Profile_ACU(reimpl::at<String>(0x140a11798), -1);
            held::Update_Map_Preview_HELD(Global_ACU<String>(0x140a11798).c_str(), 1, -1);
            Clamp_Players_ACU(false);
        }
        if (Global_ACU<I32>(0x140a61f30) == 0) {
            I32 selected = Selected_ACU(Staging_ACU(), reimpl::at<const char>(0x1408000f0) /* IDC_STAGING_MAP_LIST */);
            if (selected == -1) {
                Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140800108) /* IDC_SELECT_OPTIONS */, false);
                Global_ACU<Map_ACU*>(0x140a61f38) = nullptr;
            } else {
                Map_ACU* info = Global_ACU<Map_ACU**>(0x140a12138)[selected];
                Global_ACU<Map_ACU*>(0x140a61f38) = info;
                Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140800108) /* IDC_SELECT_OPTIONS */, info != nullptr && info->HasOptions != 0);
            }
        }
        if (map.Capacity > 15) game_stl::Deallocate_Bytes(map.Pointer, map.Capacity + 1);
    }
    if (Global_ACU<I32>(0x140a11754) != 1) Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140800198) /* IDC_LOAD_GAME */, false);
    if (host == 0) {
        name = Name_ACU("IDC_LAN_START_GAME_BUTTON" /* IDC_LAN_START_GAME_BUTTON */);
        void* text = Text_ACU(reimpl::at<const char>(0x1408001a8) /* TEXT_BUTTON_ACCEPT */);
        Set_Gadget_Text_NY(GUI_ACU(), Staging_ACU(), Native_ACU(&name), text);
        game_stl::Tidy(&name);
        Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x1408001e0) /* IDC_SELECT_CAMPAIGN */, false);
        Enable_ACU(Staging_ACU(), reimpl::at<const char>(0x140800198) /* IDC_LOAD_GAME */, false);
        name = Name_ACU("IDC_STATIC_INTERNET_STAGING_CAPTION" /* IDC_STATIC_INTERNET_STAGING_CAPTION */);
        text = Text_ACU(reimpl::at<const char>(0x1408001f8) /* TEXT_INTERNET_JOIN_GAME_TITLE */);
        Set_Gadget_Text_NY(GUI_ACU(), Staging_ACU(), Native_ACU(&name), text);
        game_stl::Tidy(&name);
    }
    // Callback setter targets only store their RDX argument; no other argument
    // registers are read. Runtime addresses preserve the game's callback identity.
    Set_Lan_Player_Callback(Network_ACU(), reimpl::original<void (*)(void*)>(0x1400b9400));
    const std::uintptr_t setters[] = {0x1403365a0,0x1403364b0,0x140336560,0x140336570,0x140336590,0x1403364d0,0x1403365b0,0x1403364c0,0x140336580,0x1403364e0};
    const std::uintptr_t callbacks[] = {0x1400b9410,0x1400b9420,0x1400b9950,0x1400b9960,0x1400b99b0,0x140101030,0x1400b99c0,0x1400b9b30,0x1400b9c60,0x1400b9ca0};
    for (std::size_t i = 0; i < 10; ++i) reimpl::original<void (*)(void*, void*)>(setters[i])(Network_ACU(), reimpl::at<void>(callbacks[i]));
    Global_ACU<I32>(0x140a61f2c) = 0;
    Global_ACU<U32>(0x140a61f34) = 0;
    Global_ACU<U8>(0x140a61f2a) = 0;
    (*engine::net::Broadcaster_Field<void*>(0x198)) = reimpl::at<void>(0x1400ba150);
    Global_ACU<U8>(0x140a61f28) = 1;
}
REIMPL_REPLACE(0x1400b4b10, leaf::Open_Lan_Staging_ACU);

// 1400a6e20. Rule 15: no deliberate return value.
void Create_Network_Game_ACU(const void* raw_name, I32 mode, const void* password) {
    auto* name = static_cast<const WString*>(raw_name);
    if (Global_ACU<U8>(0x140a61ed3) == 0) {
        auto register_singleton = [](std::uintptr_t token) {
            auto* vector = &foundation::Singleton_Registry();
            void* value = reimpl::at<void>(token);
            if (vector->Last == vector->End) foundation::Append_Singleton_Holder(value);
            else *vector->Last++ = value;
        };
        (void)engine::steam::Get_Lobby();
        Begin_Lobby_Request_YR(static_cast<void*>(engine::steam::Get_Lobby()), name, mode, password);
        WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
        Show_Internet_Wait_Dialog_VG(&empty, 2, 5000);
        // 1400a7570 consumes the by-value string temporary.
        if (Global_ACU<U8>(0x140a61ed2) != 0) {
            Disable_Entry_By_Id_BP(GUI_ACU(), Global_ACU<I32>(0x140a114a8), 1);
            Global_ACU<I32>(0x140a114a8) = -1;
            Global_ACU<U8>(0x140a61ed2) = 0;
        }
        if (Global_ACU<void*>(0x1409cf0b0) == nullptr) {
            void* storage = game_stl::Game_New(0x10);
            Global_ACU<void*>(0x1409cf0b0) = storage ? reimpl::original<void* (*)(void*)>(0x140025b30)(storage) : nullptr;
            register_singleton(0x1409cf0a8);
        }
        reimpl::original<void (*)(void*)>(0x1400261e0)(Global_ACU<void*>(0x1409cf0b0));
        return;
    }
    const I32 count = (*engine::net::Broadcaster_Field<I32>(0xd8));
    auto* games = (*engine::net::Broadcaster_Field<Player_ACU*>(0xd0));
    for (I32 i = 0; i < count; ++i) {
        if (games[i].Role == 1 && Equal_ACU(games[i].Game, *name)) {
            Popup_ACU(0x1400a7560, reimpl::at<const wchar_t>(0x1408062e8) /* TEXT_GAME_NAME_MUST_BE_UNIQUE */);
            return;
        }
    }
    Send_Local_Profile_UD(Network_ACU(), const_cast<WString*>(name), const_cast<void*>(password), static_cast<U32>(mode), Global_ACU<U32>(0x140a61a28));
    if (Global_ACU<U8>(0x140a61ed2) != 0) {
        Disable_Entry_By_Id_BP(GUI_ACU(), Global_ACU<I32>(0x140a114a8), 1);
        Global_ACU<I32>(0x140a114a8) = -1;
        Global_ACU<U8>(0x140a61ed2) = 0;
    }
    Close_Lobby_ACU();
    Open_Lan_Staging_ACU(name, 1, mode);
}
REIMPL_REPLACE(0x1400a6e20, leaf::Create_Network_Game_ACU);

// 1400b3b30. Rule 15: all returns leave only residual RAX.
void Join_Selected_Lan_Game_ACU(const void* raw_password) {
    const auto* password = static_cast<const WString*>(raw_password);
    WString selection = Empty_Wide_ACU();
    const I32 row = Read_Row_ACU(Lobby_ACU(), reimpl::at<const char>(0x1407ffef8) /* IDC_GAME_LIST */, &selection);
    auto finish = [&]() { game_stl::Tidy(&selection); };
    if (row == -1) {
        Chat_ACU(Lobby_ACU(), 0x140a61f24, reimpl::at<const char>(0x1407fff08) /* TEXT_LAN_LOBBY_SELECT_GAME_FIRST */, 10);
        finish();
        return;
    }
    const I32 count = Global_ACU<I32>(0x140a116c8);
    if (count <= 0) { finish(); return; }
    auto* sessions = Global_ACU<Session_ACU*>(0x140a116c0);
    I32 index = 0;
    for (; index < count; ++index) if (sessions[index].Row == row) break;
    if (index < 0 || index >= count) { finish(); return; }
    auto* session = sessions + index;
    if (session->Version != Global_ACU<I32>(0x140a61a28)) {
        Chat_ACU(Lobby_ACU(), 0x140a61f24, reimpl::at<const char>(0x1407fff30) /* TEXT_VERSION_MISMATCH */, 10);
        finish(); return;
    }
    if (session->Players >= session->MaximumPlayers) {
        Chat_ACU(Lobby_ACU(), 0x140a61f24, reimpl::at<const char>(0x1407fff48) /* TEXT_GAME_FULL */, 10);
        finish(); return;
    }
    auto* players = Players_ACU(session);
    for (I32 i = 0; i < players->Count; ++i) {
        if (::_wcsicmp(players->Data[i].Name.c_str(), Local_Name_ACU().c_str()) == 0) {
            Chat_ACU(Lobby_ACU(), 0x140a61f24, reimpl::at<const char>(0x1408151d0) /* TEXT_PLAYER_NAME_NOT_UNIQUE */, 10);
            finish(); return;
        }
    }
    session = Global_ACU<Session_ACU*>(0x140a116c0) + index;
    auto join = [&]() {
        Close_Lobby_ACU();
        Assign_ACU(&selection, &Global_ACU<Session_ACU*>(0x140a116c0)[index].Name);
        Send_Player_Name_UU(Network_ACU(), &selection);
        Open_Lan_Staging_ACU(&selection, 0, Global_ACU<Session_ACU*>(0x140a116c0)[index].Mode);
    };
    if (session->PasswordRequired == 0) join();
    else if (password->Size == 0) Show_Enter_Password_VC(0, session);
    else {
        if (reimpl::original<U8 (*)(const void*, const void*)>(0x1400b4ac0)(password, &session->Password) == 0) join();
        else if (reimpl::original<U8 (*)(const void*, const void*)>(0x1400b4ac0)(password, &session->Password) != 0) {
            float colors[4];
            Copy_Float4(colors, static_cast<const float*>(engine::graphics::Palette_Color(2)));
            String control = Name_ACU("IDC_INTERNET_CHAT_LIST" /* IDC_INTERNET_CHAT_LIST */);
            const I32 id = Global_ACU<I32>(0x140a61f24);
            Global_ACU<I32>(0x140a61f24) = static_cast<I32>(static_cast<U32>(id) + 1);
            void* text = Text_ACU(reimpl::at<const char>(0x1407fff70) /* TEXT_BAD_PASSWORD */);
            Dispatch_Named_Dialog_Entry_Thunk(GUI_ACU(), Lobby_ACU(), Native_ACU(&control), text, static_cast<U32>(id), colors, colors, 0, 0, 1, 0);
            game_stl::Tidy(&control);
            Assign_ACU(reimpl::at<WString>(0x140a11730), &Global_ACU<Session_ACU*>(0x140a116c0)[index].Name);
            Popup_ACU(0x1400b4ab0, reimpl::at<const wchar_t>(0x1407fffa8) /* TEXT_BAD_PASSWORD */);

        } else Show_Enter_Password_VC(0, session);
    }
    finish();
}
REIMPL_REPLACE(0x1400b3b30, leaf::Join_Selected_Lan_Game_ACU);

// 1400a4130. Rule 15: the dialog callback has no deliberate return value.
void Handle_Game_Password_Event_ACU(void* raw_event) {
    auto* event = static_cast<Event_ACU*>(raw_event);
    auto close = []() {
        if (Global_ACU<U8>(0x140a61ec0) != 0) {
            Disable_Entry_By_Id_BP(GUI_ACU(), Global_ACU<I32>(0x140a11428), 1);
            Global_ACU<I32>(0x140a11428) = -1;
            Global_ACU<U8>(0x140a61ec0) = 0;
        }
    };
    if (event->Kind == 0) { close(); return; }
    bool check_empty;
    if (event->Kind == 1) {
        if (Is_ACU(event, "IDC_CANCEL_BUTTON" /* IDC_CANCEL_BUTTON */)) close();
        if (!Is_ACU(event, "IDC_OK")) return;
        check_empty = true;
    } else if (event->Kind == 6 && Is_ACU(event, "IDC_INTERNET_GAME_PASSWORD_EDIT" /* IDC_INTERNET_GAME_PASSWORD_EDIT */)) {
        if (event->Text.Size == 0) {
            Select_ACU(Global_ACU<I32>(0x140a11428), reimpl::at<const char>(0x140806030) /* IDC_INTERNET_GAME_PASSWORD_EDIT */);
            return;
        }
        check_empty = false;
    } else return;
    WString password = Empty_Wide_ACU();
    Read_Edit_ACU(Global_ACU<I32>(0x140a11428), reimpl::at<const char>(0x140806030) /* IDC_INTERNET_GAME_PASSWORD_EDIT */, &password);
    if (check_empty && password.Size == 0) Select_ACU(Global_ACU<I32>(0x140a11428), reimpl::at<const char>(0x140806030) /* IDC_INTERNET_GAME_PASSWORD_EDIT */);
    else {
        reimpl::original<void (*)()>(0x1400a40f0)();
        if (Global_ACU<I32>(0x140a11440) == 0) {
            U32 reason = 0;
            void* lobby = static_cast<void*>(engine::steam::Get_Lobby());
            if (Join_Cached_Lobby_NO(lobby, Global_ACU<std::int64_t>(0x140a61ec8), &password, &reason) == 0) {
                void* network = reimpl::original<void* (*)()>(0x14007bfb0)();
                Report_Join_Failure_VK(network, static_cast<I32>(reason));
            } else {
                WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
                Show_Internet_Wait_Dialog_VG(&empty, 3, 5000);
            }
        } else Join_Selected_Lan_Game_ACU(&password);
    }
    game_stl::Tidy(&password);
}
REIMPL_REPLACE(0x1400a4130, leaf::Handle_Game_Password_Event_ACU);

// 1400a61c0: switch table at 1400a6da4. Rule 15: void callback.
void Handle_Create_Game_Event_ACU(void* raw_event) {
    auto* event = static_cast<Event_ACU*>(raw_event);
    switch (event->Kind) {
    case 0:
        reimpl::original<void (*)()>(0x1400a6180)();
        return;
    case 1: {
        if (Is_ACU(event, "IDC_CANCEL_BUTTON" /* IDC_CANCEL_BUTTON */)) reimpl::original<void (*)()>(0x1400a6180)();
        if (!Is_ACU(event, "IDC_INTERNET_CREATE_GAME_BUTTON" /* IDC_INTERNET_CREATE_GAME_BUTTON */)) return;
        WString name = Empty_Wide_ACU();
        Read_Edit_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806238) /* IDC_INTERNET_GAME_NAME_EDIT */, &name);
        WString password = Empty_Wide_ACU();
        Read_Edit_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806030) /* IDC_INTERNET_GAME_PASSWORD_EDIT */, &password);
        if (name.Size == 0) Select_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806238) /* IDC_INTERNET_GAME_NAME_EDIT */);
        else {
            WString selection = Empty_Wide_ACU();
            float colors[4];
            Float4_Set_One(colors);
            const I32 mode = Read_Row_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806220) /* IDC_GAME_TYPE_LIST */, &selection);
            *player_profile::Field<I32>(&PlayerProfileClass::LastInternetGameType) = static_cast<I32>(static_cast<U32>(mode) - 1);
            WString copy;
            Copy_Construct_WString(&copy, &name);
            Assign_Wide_Text_TC(player_profile::Field<void>(&PlayerProfileClass::LastInternetGameName), copy.c_str(), copy.Size);
            game_stl::Tidy(&copy);
            Save_Profile_ACU();
            Create_Network_Game_ACU(&name, mode, &password);

            game_stl::Tidy(&selection);
        }
        game_stl::Tidy(&password);
        game_stl::Tidy(&name);
        return;
    }
    case 6: {
        if (!Is_ACU(event, "IDC_INTERNET_GAME_NAME_EDIT" /* IDC_INTERNET_GAME_NAME_EDIT */) && !Is_ACU(event, "IDC_INTERNET_GAME_PASSWORD_EDIT" /* IDC_INTERNET_GAME_PASSWORD_EDIT */)) return;
        if (event->Text.Size == 0) {
            Select_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806238) /* IDC_INTERNET_GAME_NAME_EDIT */);
            return;
        }
        WString selection = Empty_Wide_ACU();
        float colors[4];
        Float4_Set_One(colors);
        WString name = Empty_Wide_ACU();
        Read_Edit_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806238) /* IDC_INTERNET_GAME_NAME_EDIT */, &name);
        WString password = Empty_Wide_ACU();
        Read_Edit_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806030) /* IDC_INTERNET_GAME_PASSWORD_EDIT */, &password);
        const I32 mode = Read_Row_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806220) /* IDC_GAME_TYPE_LIST */, &selection);
        Create_Network_Game_ACU(&name, mode, &password);
        game_stl::Tidy(&password);
        game_stl::Tidy(&name);

        game_stl::Tidy(&selection);
        return;
    }
    case 8: {
        Global_ACU<U8>(0x140a61ed4) = 1;
        WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
        Set_Text_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x1408062c8) /* IDC_GAME_TYPE_DESCRIPTION_TEXT */, &empty);
        game_stl::Tidy(&empty);
        return;
    }
    case 9: {
        Global_ACU<U8>(0x140a61ed4) = 0;
        WString selection = Empty_Wide_ACU();
        const I32 mode = Read_Row_ACU(Global_ACU<I32>(0x140a114a8), reimpl::at<const char>(0x140806220) /* IDC_GAME_TYPE_LIST */, &selection);
        Set_Game_Type_Description_UW(static_cast<I32>(static_cast<U32>(mode) - 1));
        game_stl::Tidy(&selection);
        return;
    }
    case 11:
        Set_Game_Type_Description_UW(event->Value);
        return;
    default: return;
    }
}
REIMPL_REPLACE(0x1400a61c0, leaf::Handle_Create_Game_Event_ACU);

// 1400b1cd0: switch table and timeGetTime import. Rule 15: void callback.
void Handle_Lan_Lobby_Event_ACU(void* raw_event) {
    auto* event = static_cast<Event_ACU*>(raw_event);
    auto leave = []() {
        Close_Lobby_ACU();
        Send_Network_Code4_UB(Network_ACU());
        Shutdown_Broadcaster_SV(Network_ACU());
        Shutdown_Network_Services_VU();
        Show_Main_Menu_AAY();
    };
    auto join = []() {
        WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
        Join_Selected_Lan_Game_ACU(&empty);
        game_stl::Tidy(&empty);
    };
    auto update_player = []() {
        auto* player = Local_Player_ACU();
        if (player == nullptr) return;
        const float* color = static_cast<const float*>(players::Lookup_Color(static_cast<I32>(player->Color)));
        float colors[4];
        Copy_Float4(colors, color);
        if (player->Role == 0) {
            String name = Name_ACU("IDC_PLAYER_LIST" /* IDC_PLAYER_LIST */);
            U32 id = Hash_Six_Byte_Key_RY(player->NetworkKey);
            engine::ui::Remove_Named_Listbox_Row(GUI_ACU(), Lobby_ACU(), &name, id, 1);
            game_stl::Tidy(&name);
            name = Name_ACU("IDC_PLAYER_LIST" /* IDC_PLAYER_LIST */);
            id = Hash_Six_Byte_Key_RY(player->NetworkKey);
            Dispatch_Named_Dialog_Entry_Thunk(GUI_ACU(), Lobby_ACU(), Native_ACU(&name), player, id, colors, colors, 0, 0, 1, 0);
            game_stl::Tidy(&name);
        }

    };
    switch (event->Kind) {
    case 0: leave(); return;
    case 1:
        if (Is_ACU(event, "IDC_LAN_CANCEL_BUTTON" /* IDC_LAN_CANCEL_BUTTON */)) leave();
        if (Is_ACU(event, "IDC_LAN_HOST_GAME_BUTTON")) Initialize_Host_Options_VD(1);
        if (Is_ACU(event, "IDC_LAN_JOIN_GAME_BUTTON")) join();
        if (Is_ACU(event, "IDC_INTERNET_SERVER_NAME_BUTTON" /* IDC_INTERNET_SERVER_NAME_BUTTON */)) Toggle_Game_List_Sort(1, static_cast<U32>(Lobby_ACU()));
        if (Is_ACU(event, "IDC_INTERNET_GAME_TYPE_BUTTON" /* IDC_INTERNET_GAME_TYPE_BUTTON */)) Toggle_Game_List_Sort(5, static_cast<U32>(Lobby_ACU()));
        if (Is_ACU(event, "IDC_INTERNET_PLAYERS_BUTTON" /* IDC_INTERNET_PLAYERS_BUTTON */)) Toggle_Game_List_Sort(4, static_cast<U32>(Lobby_ACU()));
        if (Is_ACU(event, "IDC_INTERNET_MAP_NAME_BUTTON" /* IDC_INTERNET_MAP_NAME_BUTTON */)) Toggle_Game_List_Sort(2, static_cast<U32>(Lobby_ACU()));
        if (Is_ACU(event, "IDC_INTERNET_PING_BUTTON")) Toggle_Game_List_Sort(3, static_cast<U32>(Lobby_ACU()));
        if (Is_ACU(event, "IDC_SET_FILTER_BUTTON" /* IDC_SET_FILTER_BUTTON */)) Show_Lobby_Filter_VC();
        return;
    case 6:
        if (Is_ACU(event, "IDC_LAN_CHAT_EDIT" /* IDC_LAN_CHAT_EDIT */)) {
            if (event->Text.Size != 0) {
                Send_Wide_Packet_UC(Network_ACU(), &event->Text);
                Play_Chat_Sound_ACU();
                WString empty = Wide_ACU(reimpl::at<const wchar_t>(0x1407ff7e8));
                Set_Text_ACU(Lobby_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */, &empty, true);
                game_stl::Tidy(&empty);
                Select_ACU(Lobby_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */);
            }
        } else if (Is_ACU(event, "IDC_LAN_NAME_EDIT" /* IDC_LAN_NAME_EDIT */) && event->Text.Size != 0) {
            Set_Profile_Name_ACU(&event->Text);
            Save_Profile_ACU();
            Refresh_Network_Profile_TP(Network_ACU());
            Select_ACU(Lobby_ACU(), reimpl::at<const char>(0x140815138) /* IDC_LAN_CHAT_EDIT */);
            update_player();
        }
        return;
    case 7:
        if (Is_ACU(event, "IDC_LAN_COLOR_SELECT" /* IDC_LAN_COLOR_SELECT */) && event->Value != *player_profile::Field<I32>(&PlayerProfileClass::Color)) {
            *player_profile::Field<I32>(&PlayerProfileClass::Color) = event->Value;
            Save_Profile_ACU();
            Refresh_Network_Profile_TP(Network_ACU());
            auto* player = Local_Player_ACU();
            if (player != nullptr) Refresh_Player_List_Dialog_SS(player);
        }
        return;
    case 10:
        if (Is_ACU(event, "IDC_GAME_LIST" /* IDC_GAME_LIST */)) join();
        return;
    case 12: {
        if (Ticks_ACU() - engine::timing::Clock_Origin() - Global_ACU<U32>(0x140a61f84) > 1000) {
            Rebuild_Session_Entries_XP();
            Refresh_Server_List_XU(Lobby_ACU());
        }
        WString name = Empty_Wide_ACU();
        Read_Edit_ACU(Lobby_ACU(), reimpl::at<const char>(0x140815120) /* IDC_LAN_NAME_EDIT */, &name);
        if (!Equal_ACU(name, Local_Name_ACU())) {
            Set_Profile_Name_ACU(&name);
            Save_Profile_ACU();
            Refresh_Network_Profile_TP(Network_ACU());
            update_player();
        }
        game_stl::Tidy(&name);
        return;
    }
    default: return;
    }
}
REIMPL_REPLACE(0x1400b1cd0, leaf::Handle_Lan_Lobby_Event_ACU);

} // namespace leaf
