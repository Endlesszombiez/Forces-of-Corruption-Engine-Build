#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/players/color_lookup.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_acz/leaf_api_acz.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_xg/leaf_api_xg.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using game_stl::String;
using game_stl::WString;

// Original class name unknown: event record passed to the callback registered
// at 0x14002721e. Offsets follow reads from R15 in 0x1400288c0.
struct Staging_Event_ACZ {
    std::uint32_t Kind;
    std::uint8_t Pad04[4];
    String Control;
    std::uint8_t Pad28[4];
    std::int32_t Value;
    std::int32_t Previous;
    std::uint8_t Pad34[0xc];
    WString Text;
};
static_assert(offsetof(Staging_Event_ACZ, Kind) == 0);
static_assert(offsetof(Staging_Event_ACZ, Control) == 8);
static_assert(offsetof(Staging_Event_ACZ, Value) == 0x2c);
static_assert(offsetof(Staging_Event_ACZ, Previous) == 0x30);
static_assert(offsetof(Staging_Event_ACZ, Text) == 0x40);

// Steam lobby manager view: the span division is by 0x1d8, and the two
// status bytes are read at 0x140028966 and 0x14002a6c5.
struct Lobby_Player_ACZ { std::uint8_t Unknown[0x1d8]; };
struct Lobby_ACZ {
    std::uint8_t Pad00[0x2d0];
    Lobby_Player_ACZ* Players;
    Lobby_Player_ACZ* Players_End;
    std::uint8_t Pad2e0[0x64];
    std::uint8_t Host;
    std::uint8_t Busy;
};
static_assert(sizeof(Lobby_Player_ACZ) == 0x1d8);
static_assert(offsetof(Lobby_ACZ, Players) == 0x2d0);
static_assert(offsetof(Lobby_ACZ, Players_End) == 0x2d8);
static_assert(offsetof(Lobby_ACZ, Host) == 0x344);
static_assert(offsetof(Lobby_ACZ, Busy) == 0x345);
struct Preview_ACZ { std::uint8_t Pad00[0xb5]; std::uint8_t Active; };
static_assert(offsetof(Preview_ACZ, Active) == 0xb5);
struct Map_ACZ { String Name; std::uint8_t Pad20[0x208]; std::uint8_t Has_Options; };
static_assert(offsetof(Map_ACZ, Name) == 0);
static_assert(offsetof(Map_ACZ, Has_Options) == 0x228);
struct Options_ACZ { std::uint32_t Words[8]; std::uint32_t Last; };
static_assert(offsetof(Options_ACZ, Words) == 0);
static_assert(offsetof(Options_ACZ, Last) == 0x20);
static_assert(sizeof(Options_ACZ) == 0x24);
struct Thread_Block_ACZ { std::uint8_t Pad00[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Thread_Block_ACZ, Epoch) == 0xd4);

Lobby_ACZ* Lobby_Instance_ACZ() {
    return static_cast<Lobby_ACZ*>(static_cast<void*>(engine::steam::Get_Lobby()));
}
void* GUI_ACZ() { return engine::ui::Primary_GUI_Field<void,0>(); }
std::int32_t Dialog_ACZ() { return *reimpl::at<std::int32_t>(0x1409cf0b8); }
PlayerProfileClass* Profile_ACZ() { return (&player_profile::Global()); }
std::uint8_t& Hosting_ACZ() { return *reimpl::at<std::uint8_t>(0x140a60db1); }
std::uint8_t& Focus_Pending_ACZ() { return *reimpl::at<std::uint8_t>(0x140a60db2); }
std::uint32_t& Start_Time_ACZ() { return *reimpl::at<std::uint32_t>(0x140a60dcc); }
std::int32_t Game_Type_ACZ() { return *reimpl::at<std::int32_t>(0x140a60dbc); }
std::int32_t Player_Count_ACZ() {
    const auto* lobby = Lobby_Instance_ACZ();
    const auto bytes = reinterpret_cast<std::intptr_t>(lobby->Players_End) - reinterpret_cast<std::intptr_t>(lobby->Players);
    return static_cast<std::int32_t>(bytes / 0x1d8);
}
std::uint32_t Time_ACZ() {
    // IAT slot verified as winmm!timeGetTime; original sites 14002a686,
    // 14002a700 and 14002a758. No argument registers are consumed.
    return engine::timing::Clock_Ticks();
}
String Key_ACZ(const char* text, std::uint64_t length) {
    String key;
    key.Pointer = nullptr; key.Size = 0; key.Capacity = 15;
    leaf::Assign_String_TA(&key, text, length);
    return key;
}
String Key_ACZ(std::uintptr_t address) {
    const char* text = reimpl::at<const char>(address);
    return Key_ACZ(text, std::strlen(text));
}
const std::string* Key_View_ACZ(const String& key) {
    return reinterpret_cast<const std::string*>(&key);
}
WString Empty_Wide_ACZ() {
    WString text;
    text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
    return text;
}

void Save_Profile_ACZ() { Profile_ACZ()->PlayerProfileClass::Save(); }
void Enable_ACZ(std::uintptr_t control) {
    auto key = Key_ACZ(control);
    leaf::Named_Control_Slot11_RA(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key));
    game_stl::Tidy(&key);
}
void Disable_ACZ(std::uintptr_t control) {
    auto key = Key_ACZ(control);
    leaf::Invoke_Named_Control_Slot12_RD(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key));
    game_stl::Tidy(&key);
}
std::uint8_t Enabled_ACZ(std::uintptr_t control) {
    auto key = Key_ACZ(control);
    const auto result = engine::ui::Named_Control_Active_Value(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key));
    game_stl::Tidy(&key);
    return static_cast<std::uint8_t>(result);
}
void Focus_Chat_ACZ() {
    auto key = Key_ACZ("IDC_INTERNET_CHAT_EDIT", 22);
    leaf::Select_Named_Gadget_PC(GUI_ACZ(), Dialog_ACZ(), &key, 1);
    game_stl::Tidy(&key);
}
bool Is_Control_ACZ(const Staging_Event_ACZ* event, const char* text, std::uint64_t length) {
    return event->Control.Size == length && std::memcmp(event->Control.c_str(), text, static_cast<std::size_t>(length)) == 0;
}
bool Is_Control_ACZ(const Staging_Event_ACZ* event, std::uintptr_t address, std::uint64_t length) {
    return event->Control.Size == length && std::memcmp(event->Control.c_str(), reimpl::at<const char>(address), static_cast<std::size_t>(length)) == 0;
}
std::int32_t Find_Control_ACZ(const Staging_Event_ACZ* event, std::uintptr_t table, std::int32_t first, std::int32_t end) {
    // Capacity is cached for the scan, while Size is re-read each iteration.
    const auto capacity = event->Control.Capacity;
    for (auto index = first; index < end; ++index) {
        const char* name = reimpl::at<const char*>(table)[index];
        const auto length = std::strlen(name);
        const char* control = capacity >= 16 ? event->Control.Pointer : event->Control.Buffer;
        if (event->Control.Size == length && std::memcmp(control, name, length) == 0) return index;
    }
    return -1;
}
std::int32_t Read_Choice_ACZ(std::uintptr_t table, std::int32_t index, WString& text, float* color) {
    const char* name = reimpl::at<const char*>(table)[index];
    auto key = Key_ACZ(name, std::strlen(name));
    const auto choice = static_cast<std::int32_t>(leaf::Get_Dialog_Current_Text_US(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key), &text, color, color));
    game_stl::Tidy(&key);
    return choice;
}
void Clear_Ready_ACZ() {
    reimpl::original<void (*)(void*)>(0x14006de30)(Lobby_Instance_ACZ());
    // These four paths build the fixed string with an explicit 0x20 allocation.
    String key;
    key.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    key.Size = 0x1e; key.Capacity = 0x1f;
    std::memcpy(key.Pointer, "IDC_INTERNET_START_GAME_BUTTON", 0x1e);
    key.Pointer[0x1e] = 0;
    leaf::Named_Control_Slot11_RA(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key));
    game_stl::Tidy(&key);
    leaf::Clear_Global_Flag_SB();
}
void Chat_Line_ACZ(void* text, float* color) {
    auto key = Key_ACZ("IDC_INTERNET_CHAT_LIST", 22);
    auto& next = *reimpl::at<std::uint32_t>(0x140a60db4);
    const auto id = next++;
    leaf::Dispatch_Named_Dialog_Entry_Thunk(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key), text, id, color, color, 0, 0, 1, 0);
    game_stl::Tidy(&key);
}
void Chat_Error_ACZ(std::uintptr_t message, bool focus_before_destroy = false) {
    float color[4];
    leaf::Copy_Float4(color, static_cast<const float*>(engine::graphics::Palette_Color(10)));
    // The key is constructed before the localized-text lookup and id increment.
    auto key = Key_ACZ("IDC_INTERNET_CHAT_LIST", 22);
    auto& next = *reimpl::at<std::uint32_t>(0x140a60db4);
    const auto id = next++;
    void* text = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), reimpl::at<const char>(message));
    leaf::Dispatch_Named_Dialog_Entry_Thunk(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key), text, id, color, color, 0, 0, 1, 0);
    game_stl::Tidy(&key);
    if (focus_before_destroy) Focus_Pending_ACZ() = 1;

}
void Play_Chat_Sound_ACZ(std::uintptr_t name) {
    auto key = Key_ACZ(name);
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &key, 0.0f, 0, 0);
    game_stl::Tidy(&key);
}
void Static_Guard_ACZ() {
    auto** blocks = reinterpret_cast<Thread_Block_ACZ**>(__readgsqword(0x58));
    const auto index = *reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto* guard = reimpl::at<std::int32_t>(0x140a60dd0);
    if (*guard > blocks[index]->Epoch) {
        reimpl::call<void>(0x14076a054, guard);
        if (*guard == -1) {
            reimpl::call<std::int32_t>(0x140769ee4, reimpl::original<void (*)()>(0x1407e6760));
            reimpl::call<void>(0x140769ff4, guard);
        }
    }
}

void Player_Choice_ACZ(Staging_Event_ACZ* event) {
    const auto previous = event->Previous;
    if (Lobby_Instance_ACZ()->Busy != 0) return;
    auto slot = Find_Control_ACZ(event, 0x140a11f90, 0, 9);
    if (slot != -1) {
        float color[4]; Float4_Set_One(color);
        if (static_cast<std::int32_t>(leaf::Find_Local_Steam_Player_RG(Lobby_Instance_ACZ())) == slot) {
            auto text = Empty_Wide_ACZ();
            Read_Choice_ACZ(0x140a11f90, slot, text, color);
            if (event->Value != -1) {
                Profile_ACZ()->Faction = static_cast<std::uint32_t>(event->Value);
                Save_Profile_ACZ();
                reimpl::original<void (*)(void*, std::int32_t, std::int32_t)>(0x140071ad0)(Lobby_Instance_ACZ(), slot, event->Value);
                if (Hosting_ACZ() == 0) Clear_Ready_ACZ();
            }
            game_stl::Tidy(&text);
        } else {
            reimpl::original<void (*)(void*, std::uint32_t, std::int32_t)>(0x1400715a0)(Lobby_Instance_ACZ(), static_cast<std::uint32_t>(event->Value), slot);
        }

    }
    slot = Find_Control_ACZ(event, 0x140a11fe0, 0, 9);
    if (slot != -1) {
        float color[4]; Float4_Set_One(color);
        auto name = Empty_Wide_ACZ();
        const auto player = Read_Choice_ACZ(0x140a11f40, slot, name, color);
        if (player != -1 && static_cast<std::int32_t>(leaf::Find_Local_Steam_Player_RG(Lobby_Instance_ACZ())) == slot) {
            auto text = Empty_Wide_ACZ();
            const auto selected = Read_Choice_ACZ(0x140a11fe0, slot, text, color);
            if (selected != -1 && event->Value != -1) {
                Profile_ACZ()->Color = static_cast<std::uint32_t>(event->Value);
                Save_Profile_ACZ();
                if (Hosting_ACZ() == 0) Clear_Ready_ACZ();
                reimpl::original<void (*)(void*, std::int32_t, std::int32_t)>(0x14006e530)(Lobby_Instance_ACZ(), slot, event->Value);
            }
            game_stl::Tidy(&text);
        } else {
            reimpl::original<void (*)(void*, std::int32_t, std::uint32_t)>(0x14006e730)(Lobby_Instance_ACZ(), slot, static_cast<std::uint32_t>(event->Value));
        }
        game_stl::Tidy(&name);

    }
    slot = Find_Control_ACZ(event, 0x140a12030, 0, 9);
    if (slot != -1) {
        auto name = Empty_Wide_ACZ();
        float color[4]; Float4_Set_One(color);
        const auto player = Read_Choice_ACZ(0x140a11f40, slot, name, color);
        if (player != -1 && static_cast<std::int32_t>(leaf::Find_Local_Steam_Player_RG(Lobby_Instance_ACZ())) == slot) {
            auto text = Empty_Wide_ACZ();
            auto selected = Read_Choice_ACZ(0x140a12030, slot, text, color);
            if (selected != -1 && event->Value != -1) {
                const auto maximum = *reimpl::at<std::int32_t>(0x140a62290);
                if (selected >= maximum) {
                    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(maximum) - 1u);
                    selected = last < 0 ? 0 : last;
                    const char* control = reimpl::at<const char*>(0x140a12030)[slot];
                    auto key = Key_ACZ(control, std::strlen(control));
                    engine::ui::Select_Named_Combobox_Item(GUI_ACZ(), Dialog_ACZ(), &key, selected);
                    game_stl::Tidy(&key);
                }
                Profile_ACZ()->Team = static_cast<std::uint32_t>(selected);
                Save_Profile_ACZ();
                if (Hosting_ACZ() == 0) Clear_Ready_ACZ();
                reimpl::original<void (*)(void*, std::int32_t, std::int32_t)>(0x14006e630)(Lobby_Instance_ACZ(), slot, event->Value);
            }
            game_stl::Tidy(&text);
        } else {
            reimpl::original<void (*)(void*, std::int32_t, std::uint32_t)>(0x14006e7b0)(Lobby_Instance_ACZ(), slot, static_cast<std::uint32_t>(event->Value));
        }

        game_stl::Tidy(&name);
    }
    if (Hosting_ACZ() == 0 || Start_Time_ACZ() != 0) { Focus_Pending_ACZ() = 1; return; }
    slot = Find_Control_ACZ(event, 0x140a11f40, 1, 9);
    if (slot == -1) { Focus_Pending_ACZ() = 1; return; }
    auto name = Empty_Wide_ACZ();
    float color[4]; Float4_Set_One(color);
    const auto type = Read_Choice_ACZ(0x140a11f40, slot, name, color);
    switch (type) {
    case 0:
        if (previous == 0) break;
        if (previous == 1) { leaf::Kick_Players_By_Category_CN(Lobby_Instance_ACZ(), slot); break; }
        [[fallthrough]];
    case 1:
        if (static_cast<std::uint32_t>(previous) - 2u < 3u) leaf::Remove_Lobby_Player_UU(Lobby_Instance_ACZ(), slot);
        break;
    case 2: case 3: case 4:
        leaf::Change_Lobby_Player_Type_VI(type, previous, slot);
        break;
    default: break;
    }
    leaf::Refresh_AI_Player_Choices_UY(Dialog_ACZ());

    game_stl::Tidy(&name);
    Focus_Pending_ACZ() = 1;
}

void Button_ACZ(Staging_Event_ACZ* event) {
    if (Is_Control_ACZ(event, "IDC_LAN_CANCEL_BUTTON", 0x15)) {
        leaf::Clear_Preview_And_Reset_Lobby_YJ();
        leaf::Reset_Lobby_Connection_YJ(Lobby_Instance_ACZ());
    }
    if (Is_Control_ACZ(event, "IDC_INTERNET_START_GAME_BUTTON", 0x1e)) {
        if (Hosting_ACZ() == 0) {
            bool missing = false;
            if (!leaf::Has_State_SD(Lobby_Instance_ACZ())) {
                WString map;
                auto* result = reimpl::original<WString* (*)(void*, WString*)>(0x14006e210)(Lobby_Instance_ACZ(), &map);
                missing = !leaf::Does_Lobby_Content_Exist_CW(reinterpret_cast<const std::wstring*>(result), *reimpl::at<std::int32_t>(0x140a11f8c));
                leaf::Tidy_WString_Member_Entry(&map);
            }
            if (missing) Chat_Error_ACZ(0x140800270);
            else if (leaf::Validate_Lobby_Teams_LH(Lobby_Instance_ACZ())) {
                Disable_ACZ(0x1408001c0);
                reimpl::original<void (*)(void*)>(0x14006df30)(Lobby_Instance_ACZ());
                reimpl::original<void (*)()>(0x140101ea0)();
            } else Chat_Error_ACZ(0x140800290);
            Focus_Pending_ACZ() = 1;
        } else {
            auto key = Key_ACZ("IDC_STAGING_MAP_LIST", 20);
            const auto selected = engine::ui::Named_Listbox_Row_Count(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key));
            game_stl::Tidy(&key);
            if (selected == 0) return;
            if (Player_Count_ACZ() < 2) Chat_Error_ACZ(0x1408002b0, true);
            else if (leaf::Validate_Lobby_Teams_LH(Lobby_Instance_ACZ())) {
                Disable_ACZ(0x1408001c0);
                leaf::Initialize_Multiplayer_Lobby_ABC();
                goto other_buttons;
            } else Chat_Error_ACZ(0x140800290, true);
        }
    }
other_buttons:
    // The original inlines these three equality comparisons instead of memcmp.
    if (Is_Control_ACZ(event, "IDC_LOAD_GAME", 13)) {
        void* slots = leaf::Find_Common_Mods_TN(Lobby_Instance_ACZ());
        if (*reimpl::at<std::uint8_t>(0x140a6207d) == 0) leaf::Open_Load_Game_List_YB(slots, 0);
    }
    if (Is_Control_ACZ(event, "IDC_SELECT_OPTIONS", 18)) {
        auto* source = reimpl::at<Options_ACZ>(0x140a622b8);
        auto* target = reimpl::at<Options_ACZ>(0x140a621e8);
        target->Last = source->Last;
        std::memcpy(target->Words, source->Words, sizeof(target->Words));
        leaf::Initialize_Advanced_Options_VI(Hosting_ACZ(), *reimpl::at<void*>(0x140a60dc0), Game_Type_ACZ(), -1, *reimpl::at<std::int32_t>(0x1409cf0bc));
    }
    if (Is_Control_ACZ(event, "IDC_INTERNET_BUDDIES_BUTTON", 0x1b)) {
        Lobby_Instance_ACZ();
        reimpl::original<void (*)()>(0x140071bd0)();
    }
    if (Is_Control_ACZ(event, "IDC_SELECT_OFFICIAL_MAPS", 24) && *reimpl::at<std::uint8_t>(0x140a62282) != 0) {
        *reimpl::at<std::uint8_t>(0x140a62282) = 0;
        reimpl::original<void (*)()>(0x14002bf10)();
    }
    if (Is_Control_ACZ(event, "IDC_SELECT_CUSTOM_MAPS", 0x16) && *reimpl::at<std::uint8_t>(0x140a62282) == 0) {
        *reimpl::at<std::uint8_t>(0x140a62282) = 1;
        reimpl::original<void (*)()>(0x14002bf10)();
    }
}

void Map_Choice_ACZ(Staging_Event_ACZ* event) {
    if (Is_Control_ACZ(event, "IDC_STAGING_MAP_LIST", 0x14) && Hosting_ACZ() != 0) {
        if (Game_Type_ACZ() == 0) {
            auto*& selected = *reimpl::at<Map_ACZ*>(0x140a60dc0);
            selected = (*reimpl::at<Map_ACZ**>(0x140a12138))[event->Previous];
            if (selected) {
                String map;
                leaf::Copy_String_Construct(&map, selected);
                auto temporary = Key_ACZ(map.c_str(), std::strlen(map.c_str()));
                leaf::Assign_String_TA(&Profile_ACZ()->LastInternetMapCampaign, temporary.c_str(), temporary.Size);
                game_stl::Tidy(&temporary);
                Save_Profile_ACZ();
                leaf::Set_Lobby_Map_UL(Lobby_Instance_ACZ(), &map);
                held::Update_Map_Preview_HELD(map.c_str(), 4, -1);
                leaf::Tidy_String_Member_Entry(&map);
            }
            if (selected && selected->Has_Options != 0) Enable_ACZ(0x140800108);
            else Disable_ACZ(0x140800108);
        } else {
            String map;
            leaf::Copy_String_Construct(&map, *reimpl::at<String*>(0x140a12120) + event->Previous);
            auto* last = Game_Type_ACZ() == 2 ? &Profile_ACZ()->LastInternetMapSpace : &Profile_ACZ()->LastInternetMapLand;
            leaf::Assign_String_TA(last, map.c_str(), map.Size);
            Save_Profile_ACZ();
            WString wide;
            leaf::Construct_Wide_From_UTF8_BP(&wide, reinterpret_cast<const std::string*>(&map));
            leaf::Set_Lobby_Map_UL(Lobby_Instance_ACZ(), &map);
            held::Update_Map_Preview_HELD(map.c_str(), 4, -1);
            if (*reimpl::at<std::uint8_t>(0x140a62283) != 0) leaf::Clamp_Lobby_Record_Keys_CW(Lobby_Instance_ACZ(), *reimpl::at<std::int32_t>(0x140a62290));
            leaf::Tidy_WString_Member_Entry(&wide);
            leaf::Tidy_String_Member_Entry(&map);
        }
    }
    Focus_Pending_ACZ() = 1;
}

void Chat_Edit_ACZ(Staging_Event_ACZ* event) {
    if (!Is_Control_ACZ(event, "IDC_INTERNET_CHAT_EDIT", 0x16) || event->Text.Size == 0) return;
    Play_Chat_Sound_ACZ(0x1408002d0);
    leaf::Send_Wide_Steam_Chat_VY(Lobby_Instance_ACZ(), &event->Text);
    auto empty = Empty_Wide_ACZ();
    leaf::Assign_Wide_Text_TC(&empty, L"", 0);
    auto key = Key_ACZ("IDC_INTERNET_CHAT_EDIT", 22);
    leaf::Set_Named_Control_Text_UC(GUI_ACZ(), Dialog_ACZ(), &key, &empty);
    game_stl::Tidy(&key);
    game_stl::Tidy(&empty);
    Focus_Chat_ACZ();
}

void Poll_Chat_ACZ() {
    auto message = Empty_Wide_ACZ();
    auto name = Empty_Wide_ACZ();
    std::int32_t player = -1;
    std::uint64_t user = 0;
    while (leaf::Pop_Steam_Message_TU(Lobby_Instance_ACZ(), &message, &name, &player, &user)) {
        const auto length = name.Size;
        if (0x7ffffffffffffffeull - length < 3) {
            leaf::Throw_Vector_Too_Long_RW();
            __assume(0);
        }
        WString combined;
        combined.Pointer = nullptr; combined.Size = 0; combined.Capacity = 0;
        const auto total = length + 3;
        auto capacity = std::uint64_t{7};
        wchar_t* buffer = combined.Buffer;
        if (total > capacity) {
            capacity = total | 7;
            if (capacity > 0x7ffffffffffffffeull) capacity = 0x7ffffffffffffffeull;
            else if (capacity < 10) capacity = 10;
            buffer = static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&combined, capacity + 1));
            combined.Pointer = buffer;
        }
        combined.Size = total; combined.Capacity = capacity;
        std::memmove(buffer, name.c_str(), static_cast<std::size_t>(length * 2));
        std::memcpy(buffer + length, reimpl::at<const wchar_t>(0x1408002f8), 6);
        buffer[total] = 0;
        auto* appended = static_cast<WString*>(leaf::Append_WString_ST(&combined, message.c_str(), message.Size));
        WString text = *appended;
        appended->Size = 0; appended->Capacity = 7; appended->Buffer[0] = 0;
        if (combined.Capacity >= 8) reimpl::original<void (*)(void*, void*, std::uint64_t)>(0x14002d600)(&combined, combined.Pointer, combined.Capacity + 1);
        game_stl::Vector<WString> lines{nullptr, nullptr, nullptr};
        auto key = Key_ACZ("IDC_INTERNET_CHAT_LIST", 22);
        leaf::Wrap_Gadget_Text_By_Name_BS(GUI_ACZ(), Dialog_ACZ(), Key_View_ACZ(key), reinterpret_cast<const std::wstring*>(&text), reinterpret_cast<std::vector<std::wstring>*>(&lines));
        game_stl::Tidy(&key);
        float color[4]; Float4_Set_One(color);
        const void* source;
        if (player == -1) source = engine::graphics::Palette_Color(14);
        else source = players::Lookup_Color(player);
        std::memcpy(color, source, sizeof(color));
        if (lines.Last - lines.First != 0 && lines.First != lines.Last) {
            for (auto* line = lines.First; line != lines.Last; ++line) Chat_Line_ACZ(line, color);
        }
        Lobby_Instance_ACZ();
        if (leaf::Steam_User_Identifier_QX() != user) Play_Chat_Sound_ACZ(0x140800300);

        if (lines.First) {
            auto* end = lines.Last;
            for (auto* line = lines.First; line != end; ++line) leaf::Tidy_WString_Member_Entry(line);
            game_stl::Free_Storage(&lines);
        }
        if (text.Capacity >= 8) reimpl::original<void (*)(void*, void*, std::uint64_t)>(0x14002d600)(&text, text.Pointer, text.Capacity + 1);
    }
    leaf::Reassign_Lobby_Player_Slots_WR(Lobby_Instance_ACZ());
    if (Hosting_ACZ() != 0) {
        if (Player_Count_ACZ() > 1 && reimpl::original<bool (*)(void*)>(0x14006e070)(Lobby_Instance_ACZ())) {
            if (Enabled_ACZ(0x1408001c0) == 0 && Start_Time_ACZ() == 0) Enable_ACZ(0x1408001c0);
        } else if (Enabled_ACZ(0x1408001c0) == 1) {
            Disable_ACZ(0x1408001c0);
            Start_Time_ACZ() = 0;
        }
    }
    if (Focus_Pending_ACZ() != 0) {
        Focus_Pending_ACZ() = 0;
        Focus_Chat_ACZ();
    }
    if (name.Capacity >= 8) reimpl::original<void (*)(void*, void*, std::uint64_t)>(0x14002d600)(&name, name.Pointer, name.Capacity + 1);
    name.Size = 0; name.Capacity = 7; name.Buffer[0] = 0;
    if (message.Capacity >= 8) reimpl::original<void (*)(void*, void*, std::uint64_t)>(0x14002d600)(&message, message.Pointer, message.Capacity + 1);
}

void Tick_ACZ() {
    auto* preview = static_cast<Preview_ACZ*>(leaf::Find_Owner_Named_Record_SG(Lobby_Instance_ACZ()));
    if (preview && preview->Active != 0) {
        void* second = leaf::Copy_Internet_Players_UF(Lobby_Instance_ACZ());
        void* first = leaf::Copy_Internet_Players_UL(Lobby_Instance_ACZ());
        leaf::Rebuild_Minimap_Markers_TJ(preview, Dialog_ACZ(), reimpl::at<const char>(0x1408002e8), first, second);
    }
    reimpl::original<void (*)()>(0x140104290)();
    reimpl::original<void (*)()>(0x140102bd0)();
    reimpl::original<void (*)()>(0x1401039f0)();
    if (reimpl::original<bool (*)(void*)>(0x14006e070)(Lobby_Instance_ACZ()) && Player_Count_ACZ() > 1) {
        if (Start_Time_ACZ() == 0 && Enabled_ACZ(0x1408001c0) == 0) Enable_ACZ(0x1408001c0);
    } else if (Hosting_ACZ() != 0) Disable_ACZ(0x1408001c0);
    else goto refresh;
    if (Hosting_ACZ() != 0 && Start_Time_ACZ() != 0 && Time_ACZ() - engine::timing::Clock_Origin() - Start_Time_ACZ() >= 2000) {
        Profile_ACZ()->LastInternetCredits = *reimpl::at<std::uint32_t>(0x140a622b8);
        Save_Profile_ACZ();
        if (Game_Type_ACZ() == 0) {
            if (Lobby_Instance_ACZ()->Host != 0) Start_Time_ACZ() = 0;
        } else {
            Profile_ACZ()->LastInternetGameTimer = *reimpl::at<std::uint32_t>(0x140a622c8);
            Save_Profile_ACZ();
            Start_Time_ACZ() = 0;
        }
        return;
    }
refresh:
    auto& last = *reimpl::at<std::uint32_t>(0x140a60db8);
    if (Time_ACZ() - engine::timing::Clock_Origin() - last > 1000) {
        void* second = leaf::Copy_Internet_Players_UF(Lobby_Instance_ACZ());
        void* first = leaf::Copy_Internet_Players_UL(Lobby_Instance_ACZ());
        leaf::Refresh_Lobby_Players_XG(first, second, 4, Dialog_ACZ(), static_cast<std::uint32_t>(Game_Type_ACZ()));
        last = Time_ACZ() - engine::timing::Clock_Origin();
    }
    Poll_Chat_ACZ();
}
} // namespace

namespace leaf {
// Original name unknown. Callback installed by 0x1400271b0 at 0x14002721e.
// Rule 15: every return leaves residual RAX (switch/deallocation temporaries).
// UNWIND_INFO 0x1409422e8 has flags zero: no exception cleanup funclets.
// Jump-table dwords at 0x14002b098 were decoded against image base 0x140000000:
// 0 -> 28946, 1 -> 295cb, 6 -> 29e5b, 7 -> 2895d, 11 -> 2a0aa,
// 12 -> 2a405; all remaining cases and out-of-range values return.
void Dispatch_Staging_Dialog_Event_ACZ(void* object) {
    Static_Guard_ACZ();
    auto* event = static_cast<Staging_Event_ACZ*>(object);
    switch (event->Kind) {
    case 0:
        Clear_Preview_And_Reset_Lobby_YJ();
        Reset_Lobby_Connection_YJ(Lobby_Instance_ACZ());
        break;
    case 1: Button_ACZ(event); break;
    case 6: Chat_Edit_ACZ(event); break;
    case 7: Player_Choice_ACZ(event); break;
    case 11: Map_Choice_ACZ(event); break;
    case 12: Tick_ACZ(); break;
    default: break;
    }
}
REIMPL_REPLACE(0x1400288c0, leaf::Dispatch_Staging_Dialog_Event_ACZ);
} // namespace leaf
