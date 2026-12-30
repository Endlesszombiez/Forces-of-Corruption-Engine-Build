#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/ui/dialog_input_activity.hpp"
#include "game/ui/story_summary.hpp"
#include "game/ui/audio_options.hpp"
#include "game/ui/video_options.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/ui/keyboard_options.hpp"
#include "game/render/frame_diagnostic_capture.hpp"
#include "game/render/vulkan_display.hpp"
#include "game/ui/gameplay_options.hpp"
#include "game/profile/player_profile.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/profile/registry_profile.hpp"
#include <array>
#include <cwchar>
#include <string>
#include "game/ui/staging_options.hpp"
#include "game/ui/battle_load.hpp"
#include "game/ui/staging_menu.hpp"
#include "game/ui/tutorial_menu.hpp"
#include "game/ui/custom_image.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/combobox.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/ui/control_images.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/ui/main_options.hpp"
#include "game/ui/mod_menu.hpp"
#include "game/io/file_class.hpp"
#include "game/ui/enhancements.hpp"
#include "game/ui/model_viewer.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/saves/dialog_target.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/campaign_menu.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/ui/radio.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/players/registry_access.hpp"
#include "game/application/runtime.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/ui/gadget.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/ui/menu_state.hpp"
#include "game/ui/named_control.hpp"
#include "game/video/playback.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"

#include "game/leaf/leaf_acq/leaf_api_acq.hpp"
#include "game/render/frame_completion.hpp"
#include "game/render/frame_handoff.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/application/menu_probe.hpp"
#include "game/application/development_session.hpp"
#include "game/leaf/leaf_acd/leaf_api_acd.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include <cstdio>
#include <stdexcept>
namespace engine::application {
void Run_Optional_Menu_Probe() {
    const auto requested=engine::development::Environment("EAW_FORK_MENU_FRAMES");
    if(requested.empty())return;
    if(!engine::development::Background())throw std::runtime_error("Menu frame diagnostics require a hidden development session");
    if(requested.find_first_not_of("0123456789")!=std::string::npos)throw std::runtime_error("Invalid menu frame count");
    const auto count=std::stoul(requested);
    const bool render=engine::development::Environment("EAW_FORK_MENU_RENDER")=="1";
    if(count==0||count>600)throw std::runtime_error("Menu frame count must be 1..600");
    if(!*engine::modes::Manager_Field<void*,0x38>())throw std::runtime_error("Main menu did not construct a background mode");
    Trace_Menu_Ability_Definitions();
    const float silent[4]{};
    audio::Initialize_Driver_Volumes(audio::Primary_Audio_Field<void,0>(),silent);
    std::fprintf(stderr,"Menu background probe audio: output gains zero; real drivers and playback paths retained\n");
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    using Kind=std::int32_t(*)(void*);
    std::fprintf(stderr,"Menu background probe mode: kind=%d\n",reinterpret_cast<Kind>((*static_cast<void***>(mode))[28])(mode));
    std::fprintf(stderr,"Menu background probe begin: frames=%lu\n",count);std::fflush(stderr);
    for(unsigned i=0;i<count;++i) {
        // Exercise the normal mode update on the genuinely loaded menu scene.
        // Do not change Active/readiness/pause/eligibility or replace scene data.
        using Tick=void(*)(void*,std::uint32_t);
        reinterpret_cast<Tick>((*static_cast<void***>(mode))[22])(mode,*engine::simulation::Synchronizer_Field<std::uint32_t,0>());
        leaf::Advance_Current_Mode_Counter_LY(engine::modes::Manager_Field<void,0>());
        if(render) {
            engine::graphics::frames::Complete("menu_render");
            const auto before=engine::graphics::Completed_Render_Frames();
            leaf::Render_Frame_ACQ(0);
            if(engine::graphics::Completed_Render_Frames()!=before+1)throw std::runtime_error("Menu render did not complete a native frame");
            std::fprintf(stderr,"Menu render probe frame returned: %u\n",i+1);std::fflush(stderr);
        }
        std::fprintf(stderr,"Menu background probe frame returned: %u\n",i+1);std::fflush(stderr);
    }
    std::fprintf(stderr,"Menu background probe complete: frames=%lu\n",count);std::fflush(stderr);
}
}

namespace engine::application {
namespace {
void Require_Menu(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void Click_Menu_Control(int id, const char* name, int row_id = -1) {
    auto* gui = engine::ui::Primary_GUI_Field<void, 0>();
    auto* dialog = static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui, id));
    Require_Menu(dialog && dialog->Enabled && !dialog->Closed && dialog->Fade == 1.0f && Current().Input_Enabled,
                 "Menu dialog not ready for input");
    game_stl::String key;
    game_stl::Construct_Empty(&key);
    leaf::Assign_String_TA(&key, name, std::strlen(name));
    auto* button = static_cast<engine::ui::Gadget*>(
        engine::ui::Find_Named_Control(gui, id, reinterpret_cast<const std::string*>(&key)));
    game_stl::Tidy(&key);
    Require_Menu(button && button->Active && button->Enabled, "Menu input missing enabled button");
    const auto window = Current().Window;
    RECT area{};
    Require_Menu(GetClientRect(window, &area) && !IsWindowVisible(window) &&
                 (GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_NOACTIVATE),
                 "Menu input requires a hidden non-activating window");
    const bool faction = std::strcmp(name, "IDC_FACTION_COMBO") == 0 || std::strcmp(name, "IDC_PLAYER_FACTION_0") == 0;
    float horizontal = button->Geometry[2] * .5f;
    if (faction) {
        Require_Menu(button->Vtable == engine::ui::Combobox_Table(), "Missing faction dropdown");
        auto* combo = reinterpret_cast<engine::ui::Combobox*>(button);
        Require_Menu(bool(combo->Open) == (row_id >= 0), "Unexpected faction dropdown state");
        if (row_id < 0) {
            horizontal = button->Geometry[2] - combo->ArrowWidth * .5f;
        } else {
            auto* child = static_cast<engine::ui::Listbox*>(combo->Child);
            Require_Menu(child && child->Combo == combo, "Missing faction list");
            button = &child->Base;
        }
    }
    const int x = static_cast<int>((dialog->X + button->Geometry[0] + horizontal) * area.right);
    float offset = button->Geometry[3] * .5f;
    if (row_id >= 0) {
        Require_Menu(button->Style == 11, "Expected a listbox");
        const auto& list = *reinterpret_cast<const engine::ui::Listbox*>(button);
        int row = 0;
        while (row < list.Rows.size() && list.Rows.First[row]->Id != row_id) ++row;
        if (!std::strcmp(name,"IDC_STAGING_MAP_LIST") && row<list.Rows.size() &&
            (row<list.FirstVisible || row>=list.FirstVisible+list.VisibleCount)) {
            const int range=int(list.Rows.size())-list.VisibleCount+1;
            if (range>0) leaf::Set_Listbox_Scroll_Fraction_NL(button,(row+.5f)/float(range));
        }
        Require_Menu(row < list.Rows.size() && row >= list.FirstVisible && row < list.FirstVisible + list.VisibleCount,
                     "Requested menu row is not visible");
        offset = list.MarginY + (row-list.FirstVisible+.5f) * list.RowHeight;
    }
    const int y = static_cast<int>((dialog->Y + button->Geometry[1] + offset) * area.bottom);
    Require_Menu(x >= 0 && y >= 0 && x < area.right && y < area.bottom, "Menu button outside client area");
    const auto point = MAKELPARAM(x, y);
    if (faction) std::fprintf(stderr, "Faction click: id=%d x=%d y=%d\n", row_id, x, y);
    else std::fprintf(stderr, "Menu input click: %s x=%d y=%d\n", name, x, y);
    std::fflush(stderr);
    SendMessageA(window, WM_MOUSEMOVE, 0, point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE, static_cast<unsigned>(point));
    SendMessageA(window, WM_LBUTTONDOWN, MK_LBUTTON, point);
    SendMessageA(window, WM_LBUTTONUP, 0, point);
}

void Report_Display_State() {
    using namespace engine::graphics;
    const auto state=Display_State(engine::ui::enhancements::panel.Draft);
    std::fprintf(stderr,"Enhancements display: %s\n",
        state==Display_Status::Restart ? "restart" :
        state==Display_Status::Vulkan_Unavailable ? "vulkan-unavailable" :
        state==Display_Status::UHD_Unavailable ? "4k-unavailable" : "active");
}

void Render_Menu_Input() {
    engine::graphics::frames::Complete("menu_input");
    const auto before = engine::graphics::Completed_Render_Frames();
    leaf::Render_Frame_ACQ(0);
    Require_Menu(engine::graphics::Completed_Render_Frames() == before + 1, "Menu input render incomplete");
}

// Exercise the real popup on the stock FoC map. The third row is ID 6, not 2.
// Let the normal message loop run between opening, clicking and checking each row.
bool Probe_Campaign_Factions(unsigned& action, bool launch) {
    constexpr int sides[] = {0, 1, 6};
    auto& staging = engine::ui::Custom_Campaign();
    const std::string key("IDC_FACTION_COMBO");
    auto* combo = static_cast<engine::ui::Combobox*>(
        engine::ui::Find_Named_Control(engine::ui::Primary_GUI_Manager(), staging.Dialog, &key));
    Require_Menu(combo && combo->Base.Vtable == engine::ui::Combobox_Table() && combo->Child,
                 "Missing campaign faction controls");
    auto& list = *static_cast<engine::ui::Listbox*>(combo->Child);
    Require_Menu(list.Rows.size() == 3, "Expected three FoC factions");
    if (action == 1) engine::graphics::Request_Development_Stage_Capture();
    Render_Menu_Input();
    if (action && !(action % 2)) {
        const int id = sides[action / 2 - 1];
        const auto* row = list.Rows.First[action / 2 - 1];
        auto* map = staging.Selected();
        const auto& factions = engine::factions::Primary().Objects;
        std::fprintf(stderr, "Faction selected: expected=%d open=%d combo=%d faction=%d scenario=%s\n",
                     id, int(combo->Open), combo->Selected, staging.Faction,
                     staging.Scenario ? staging.Scenario->Name.c_str() : "missing");
        Require_Menu(!combo->Open && row && row->Id == id && combo->Selected == id && staging.Faction == id &&
                     row->Columns.size() && combo->Caption.Size &&
                     std::wcscmp(combo->Caption.c_str(), row->Columns.First->Text.c_str()) == 0 &&
                     map && staging.Scenario && staging.Scenario->Crc == map->Crc && id < factions.ActiveCount &&
                     leaf::Find_Owner_Named_Element_RV(staging.Scenario) == factions.Vector[id],
                     "Faction click did not update the caption and campaign owner");
        if (action == (launch ? 4u : 6u)) return true;
    }
    Click_Menu_Control(staging.Dialog, key.c_str(), action % 2 ? sides[action / 2] : -1);
    ++action;
    return false;
}

// This route owns no profile state. Observe all Gameplay fields before and
// after real button clicks, including the separately stored DWORD values.
using Menu_Settings = std::array<std::uint32_t,11>;
Menu_Settings Check_Gameplay_Profile(const char* phase) {
    const auto& p = player_profile::Global();
    const Menu_Settings actual{p.AlternateMouseControl, p.AutoResolve, p.AbsoluteScroll,
        p.TooltipDelayed, p.RMBScroll, p.BothButtonsRotate, p.RedGreenFactionColors,
        p.AbilitiesDefaultToAutofire, p.TacticalGameSpeed, p.StrategicGameSpeed, p.ScrollSpeed};
    const char* labels[] = {"AlternateMouseControl","AutoResolve","AbsoluteScroll",
        "TooltipDelayed","RMBScroll","BothButtonsRotate","RedGreenFactionColors",
        "AbilitiesDefaultToAutofire","TacticalGameSpeed","StrategicGameSpeed","ScrollSpeed"};
    const auto index = profile_registry::Active_Profile_Index();
    const auto& session = engine::development::Current();
    const std::string key = "Software\\Petroglyph\\StarWars FOC\\Profiles\\Profile" +
                            std::to_string(index) + "\\Player";
    Require_Menu(index >= 0 && session.ID.starts_with("check-") &&
        engine::development::Registry_Key(key.c_str(), true) ==
            "Software\\Petroglyph\\DevelopmentSessions\\" + session.ID + "\\" + key,
        "Gameplay probe requires a private FoC profile");
    void* handle = nullptr;
    profile_registry::Open_Key(&handle, key.c_str(), 0, 1, 1);
    Require_Menu(handle != nullptr, "Missing private Gameplay settings");
    Menu_Settings stored{};
    for (size_t i = 0; i < actual.size(); ++i)
        stored[i] = profile_registry::Read_Dword(&handle, labels[i], ~actual[i]);
    profile_registry::Close_Key(&handle);
    std::fprintf(stderr, "Gameplay profile: phase=%s index=%d", phase, index);
    for (size_t i = 0; i < actual.size(); ++i)
        std::fprintf(stderr, " %s=%u/%u", labels[i], unsigned(actual[i]), unsigned(stored[i]));
    std::fprintf(stderr, "\n");
    std::fflush(stderr);
    Require_Menu(actual == stored, "Gameplay profile differs from private registry");
    return actual;
}

void Check_Gameplay_Page(bool delayed) {
    const auto& state = engine::ui::Gameplay_Options();
    Require_Menu(state.Active && state.Id >= 0 && !engine::ui::Main_Options().Active &&
                 !state.Difficulty_Visible && !engine::ui::Main_Menu_Active(),
                 "Gameplay page not active in front end");
    const std::string key("IDC_DELAY_TOOLTIPS");
    auto* gui = engine::ui::Primary_GUI_Field<void,0>();
    Require_Menu(engine::ui::Find_Named_Control(gui, state.Id, &key) &&
                 engine::ui::Named_Checkbox_State(gui, state.Id, &key) == delayed,
                 "Gameplay tooltip checkbox disagrees with the input");
    Render_Menu_Input();
}
}

// Run between message pumps, outside the menu publisher and its callbacks.
// Never send desktop input, enable application activity, or select a dialog by force.
void Probe_Menu_Input() {
    if (!engine::development::Background()) return;
    static const auto request = engine::development::Environment("EAW_FORK_MENU_INPUT");
    if (request.empty()) return;
    enum class Step { Start, Options, Mods, ModSelect, ModReturn, Enhancements, Settings, Keyboard, ResizeBack, GameplayOpen, GameplayChanged, GameplayDefaults,
                      GameplayCancel, GameplayReopen, GameplayAccept, GameplaySaved, Load, LoadCancel, Multiplayer, Tutorial, TutorialGame, Single, Staging, Factions, CustomHard, SelectMode, Advanced, AdvancedReturn, Battle, Fighting, Combat, CombatOrder, Campaign, Easy, Hard, Cancel, Back, Galaxy, PauseTest, Credits, Escape, Return, Done };
    static Step step = Step::Start;
    static Menu_Settings before_gameplay{};
    static ULONGLONG due = 0, started = 0;
    static std::string scenario, battle_map;
    const bool mods_test = request=="mods" || request=="mods_later" || request=="mods_workshop" || request=="mods_base";
    const bool enhancements_test = mods_test || request=="restart" || request == "unrest" || request == "hyper_jump" || request == "verbose" || request == "models" || request == "fidelity" || request == "renderer" || request == "enhancements" || request == "enhancements_reload";
    const bool settings = request == "settings";
    const bool keyboard = request == "keyboard";
    const bool resize = request == "custom" && engine::development::Environment("EAW_FORK_MENU_RESIZE")=="1";
    const bool deleting = request=="delete_save";
    const bool reload_survivor = request=="delete_reload";
    const bool load_delete = reload_survivor || request=="delete_load";
    const bool pause_enhancements = request == "enhancements_pause" || request == "restart_pause";
    const bool resume = request=="planet_keys" || pause_enhancements || deleting || request=="conquest_keys" || request=="conquest_resume";
    const bool custom = resume || request == "custom" || request == "conquest";
    const bool play_skirmish = request == "battle" || request == "space" || request == "control_battle";
    const bool skirmish = request == "skirmish" || play_skirmish || request == "control";
    const int requested_mode = request == "space" ? 3 : (request == "control" || request == "control_battle") ? 4 : 2;
    auto& staging = engine::ui::Custom_Campaign();
    auto& lobby = engine::ui::Skirmish();
    static int story_dialog = -1;
    if (step == Step::Done || GetTickCount64() < due) return;
    Require_Menu(Current().Windowed && !Current().Active, "Menu input requires windowed Background");
    Require_Menu(load_delete || enhancements_test || settings || keyboard || custom || skirmish || request == "single" || request == "credits" || request == "story" ||
                 request == "campaign" || request == "tutorial" || request == "tutorial_play" || request == "suggest" ||
                 request == "options" || request == "gameplay" || request == "multiplayer", "Invalid menu input selection");
    if (resume || load_delete) {
        Require_Menu(engine::development::Current().ID.starts_with("check-") &&
                     engine::development::Environment("EAW_FORK_CAMPAIGN").empty() &&
                     !IsWindowVisible(Current().Window) &&
                     (GetWindowLongPtrW(Current().Window,GWL_EXSTYLE)&WS_EX_NOACTIVATE),
                     "Conquest menu probe requires a private hidden window");
    }
    static const bool camera_soak = request == "custom" && engine::development::Environment("EAW_FORK_MENU_CAMERA_SOAK") == "1";
    if (enhancements_test || settings || keyboard || resize || camera_soak || request == "gameplay") {
        Require_Menu(engine::development::Current().ID.starts_with("check-") &&
                     engine::development::Environment("EAW_FORK_CAMPAIGN").empty() &&
                     (!*engine::modes::Manager_Field<void*,0x38>() ||
                       *engine::modes::Manager_Field<std::uint8_t,0x1e4>()) &&
                     !IsWindowVisible(Current().Window) &&
                     (GetWindowLongPtrW(Current().Window, GWL_EXSTYLE) & WS_EX_NOACTIVATE),
                     "Gameplay menu probe requires a private hidden front end");
    }
    auto resize_client = [&](int width,int height) {
        const auto window=Current().Window;
        RECT client{}, outer{};

        Require_Menu(GetClientRect(window,&client) && GetWindowRect(window,&outer) &&
                     SetWindowPos(window,nullptr,0,0,width+outer.right-outer.left-client.right,
                                  height+outer.bottom-outer.top-client.bottom,SWP_NOMOVE|SWP_NOACTIVATE|SWP_NOZORDER|SWP_NOSENDCHANGING) &&
                     GetClientRect(window,&client) &&
                     !IsWindowVisible(window), "Hidden menu resize failed");
        // SetWindowPos alone sends SIZE_RESTORED even when growing a hidden window.
        if(width==2560) SendMessageA(window,WM_SIZE,SIZE_MAXIMIZED,MAKELPARAM(width,height));
        std::fprintf(stderr,"Menu resize: %ldx%ld requested=%dx%d\n",client.right,client.bottom,width,height);
        Require_Menu(client.right==width && client.bottom==height,"Unexpected menu client dimensions");
    };
    auto visible = [](int id) {
        return id >= 0 && engine::ui::Find_Visible_Dialog_By_Id(engine::ui::Primary_GUI_Field<void, 0>(), id);
    };
    auto main = [&] { return engine::ui::Main_Menu_Active() && visible(engine::ui::Main_Menu_Dialog_Id()); };
    auto& single = engine::ui::Single_Player();
    auto& campaign = engine::ui::Campaign_Menu();
    auto& tutorial = engine::ui::Tutorial_Menu();
    auto ready = [&](int id) {
        if (id == -1) return false;
        const auto* dialog = static_cast<const engine::ui::Dialog*>(
            engine::ui::Find_Visible_Dialog_By_Id(engine::ui::Primary_GUI_Manager(), id));
        return dialog && dialog->Enabled && !dialog->Closed && dialog->Fade == 1.0f && Current().Input_Enabled;
    };
    auto difficulty = [&](int expected) {
        Require_Menu(engine::ui::Menu_Dialogs().Main_Campaign && visible(campaign.Dialog) &&
                     !single.Active && campaign.Difficulty == expected, "Campaign difficulty state mismatch");
        int index = 0;
        for (const char* name : {"IDC_RADIO_EASY", "IDC_RADIO_MEDIUM", "IDC_RADIO_HARD"}) {
            const std::string key(name);
            auto* radio = static_cast<engine::ui::Radio*>(engine::ui::Find_Named_Control(
                engine::ui::Primary_GUI_Field<void, 0>(), campaign.Dialog, &key));
            Require_Menu(radio && radio->Base.Style == 4 && radio->Selected == (index++ == expected),
                         "Campaign radio selection mismatch");
        }
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: difficulty %d rendered\n", expected);
    };
    auto confirm_campaign = [&] {
        auto* map = staging.Selected();
        Require_Menu(map && staging.Scenario, "Missing selected campaign");
        scenario = staging.Scenario->Name.c_str();
        std::fprintf(stderr, "Custom selection: map=%s scenario=%s rows=%zu faction=%d\n",
                     map->Name.c_str(), scenario.c_str(), staging.Maps.size(), staging.Faction);
        std::fprintf(stderr, "Menu input verified: Custom Campaign rendered\n");
        Click_Menu_Control(staging.Dialog, "IDC_RADIO_CUSTOM_HARD");
        step = Step::CustomHard;
    };
    // Use the actual metadata IDs, independent of display sort order. Both
    // files share a prefix, so stripping two extensions would delete the survivor.
    auto probe_delete = [&]() {
        static int phase=0,target=-1;
        const auto& save=engine::saves::Save_Dialog();
        const auto& load=engine::saves::Load_Dialog();
        const auto& prompt=engine::ui::Deferred_Dialog();
        const int id=deleting ? save.Dialog : load.Dialog;
        if(phase==2 || phase==5) {
            if(!prompt.Active || !ready(prompt.Id)) return false;
            Require_Menu((deleting ? save.Selected : load.Selected)==target,"Delete prompt lost selected slot");
            Click_Menu_Control(prompt.Id,phase==2 ? "IDC_DIALOG_BOX_BUTTON_RIGHT" : "IDC_DIALOG_BOX_BUTTON_LEFT");
        } else {
            if(prompt.Active || !ready(id)) return false;
            auto* gui=engine::ui::Primary_GUI_Manager();
            const int count=engine::saves::Metadata().Records.ActiveCount;
            const std::string list("IDC_SAVE_GAME_LIST");
            Require_Menu(count==(phase>=6 ? 1 : 2) && (deleting ? save.Active && save.New_Slot==count :
                         load.Active && load.From_Menu && !load.Recordings) &&
                         engine::ui::Named_Listbox_Row_Count_Signed(gui,id,&list)==count+int(deleting),
                         "Unexpected save metadata or row count");
            if(phase==7 && reload_survivor) {
                Require_Menu(engine::ui::Selected_Named_Listbox_Row_Id(gui,id,&list)==0,
                             "Surviving save was not selected");
                Click_Menu_Control(id,"IDC_LOAD_GAME_BUTTON");
                return true;
            }
            if(phase==6) {
                Require_Menu(engine::saves::Listed_Save_Basename(0)==L"DeleteProbe","Wrong save survived");
                std::fprintf(stderr,"Delete confirmed: survivor=DeleteProbe\n");
                if(reload_survivor) {
                    Click_Menu_Control(id,"IDC_SAVE_GAME_LIST",0);
                    ++phase;
                    return false;
                }
                Click_Menu_Control(id,deleting ? "IDC_SAVE_CANCEL_BUTTON" : "IDC_LOAD_CANCEL_BUTTON");
                return true;
            }
            constexpr auto name=L"DeleteProbe.PetroglyphFoC64Save";
            if(phase==0 || phase==3) {
                target=engine::saves::Listed_Save_Basename(0)==name ? 0 : 1;
                Require_Menu(engine::saves::Listed_Save_Basename(target)==name &&
                             engine::saves::Listed_Save_Basename(1-target)==L"DeleteProbe","Wrong delete probe inventory");
                if(phase==3) std::fprintf(stderr,"Delete cancelled: both slots listed\n");
                Click_Menu_Control(id,"IDC_SAVE_GAME_LIST",target);
            } else {
                Require_Menu(engine::ui::Selected_Named_Listbox_Row_Id(gui,id,&list)==target &&
                             engine::saves::Listed_Save_Basename(target)==name,"Wrong delete probe selection");
                Click_Menu_Control(id,"IDC_DELETE_GAME_BUTTON");
            }
        }
        ++phase;
        return false;
    };
    if (step == Step::Start && !main()) return;
    // Wait for the real fade and dialog stack to settle before sending input.
    if (step == Step::Start && !due) { due = GetTickCount64() + 3000; return; }
    static ULONGLONG deadline=GetTickCount64()+120000;
    if(enhancements_test || keyboard || settings || resize) Require_Menu(GetTickCount64()<deadline,"Timed out waiting for menu transitions");
    due = GetTickCount64() + 1100;
    switch (step) {
    case Step::Start:
        if(!ready(engine::ui::Main_Menu_Dialog_Id())) return;
        Render_Menu_Input();
        if (load_delete) {
            Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_LOAD_GAME_MAIN");
            step = Step::LoadCancel;
            return;
        }
        if (request == "tutorial" || request == "tutorial_play") {
            started = GetTickCount64();
            Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_MAIN_MENU_TUTORIAL");
            step = Step::Tutorial;
            return;
        }
        if (enhancements_test || settings || keyboard || request == "options" || request == "gameplay") {
            Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_OPTIONS");
            step = Step::Options;
            return;
        }
        if (request == "multiplayer") {
            Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_MAIN_MENU_MULTIPLAYER");
            step = Step::Multiplayer;
            return;
        }
        if (request == "credits") { step = Step::Credits; return; }
        Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_MAIN_MENU_SINGLE_PLAYER_GAMES");
        step = Step::Single;
        return;
    case Step::Options: {
        const auto& options = engine::ui::Main_Options();
        if(!ready(options.Id)) return;
        Require_Menu(!main() && options.Active && visible(options.Id), "Options did not open");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Options rendered\n");
        if (mods_test) {
            Click_Menu_Control(options.Id,"IDC_MAIN_OPTIONS_MODS");
            step=Step::Mods;
            return;
        }
        if (enhancements_test) {
            engine::graphics::Request_Development_Stage_Capture();
            Render_Menu_Input();
            Click_Menu_Control(options.Id,engine::ui::enhancements::ButtonName);
            step = Step::Enhancements;
            return;
        }
        if (settings) {
            Click_Menu_Control(options.Id,"IDC_MAIN_OPTIONS_AUDIO");
            step=Step::Settings;
            return;
        }
        if (keyboard) {
            Check_Gameplay_Profile("keyboard");
            Click_Menu_Control(options.Id,"IDC_MAIN_OPTIONS_KEYBOARD");
            step=Step::Keyboard;
            return;
        }
        if (request == "gameplay") {
            before_gameplay = Check_Gameplay_Profile("opening");
            Require_Menu(!before_gameplay[3], "Expected fresh profile with tooltip delay disabled");
            Click_Menu_Control(options.Id, "IDC_MAIN_OPTIONS_GAMEPLAY");
            step = Step::GameplayOpen;
            return;
        }
        Click_Menu_Control(options.Id, "IDC_OK_MAIN");
        step = Step::Load;
        return;
    }
    case Step::Mods: {
        const int id=engine::ui::mods::Dialog_Id();
        if (!ready(id)) return;
        engine::graphics::Request_Development_Stage_Capture();
        Render_Menu_Input();
        Click_Menu_Control(id,"IDC_MODS_LIST",request=="mods_base" ? 0 : request=="mods_workshop" ? 2 : 1);
        step=Step::ModSelect;
        return;
    }
    case Step::ModSelect: {
        namespace ui = engine::ui::enhancements;
        const int id=engine::ui::mods::Dialog_Id();
        Click_Menu_Control(id,"IDC_LOAD_MOD_BUTTON");
        engine::graphics::Request_Development_Stage_Capture();
        Render_Menu_Input();
        Require_Menu(ui::panel.RestartShown && ui::panel.Mod &&
                     (request=="mods_workshop" ? ui::panel.Mod->Workshop!=0 :
                      request=="mods_base" ? !ui::panel.Mod->Workshop && ui::panel.Mod->Folder.empty() :
                      ui::panel.Mod->Folder=="Local Test"),
                     "Incorrect mod restart choice");
        SendMessageA(Current().Window,WM_KEYDOWN,VK_ESCAPE,1);
        Require_Menu(!ui::Is_Open() && ready(id) && !Current().Quit,"Escape did not cancel the mod switch");
        Click_Menu_Control(id,"IDC_LOAD_MOD_BUTTON");
        Render_Menu_Input();
        if (request=="mods") {
            Require_Menu(SetEnvironmentVariableA("EAW_FORK_MENU_INPUT","restart")!=0,"Could not prepare child probe");
            SendMessageA(Current().Window,WM_KEYDOWN,VK_RIGHT,1);
        }
        SendMessageA(Current().Window,WM_KEYDOWN,VK_RETURN,1);
        Require_Menu(!ui::Is_Open() && Current().Quit==(request=="mods"),"Incorrect mod confirmation");
        step=Current().Quit ? Step::Done : Step::ModReturn;
        return;
    }
    case Step::ModReturn:
        if (!ready(engine::ui::Main_Options().Id)) return;
        Click_Menu_Control(engine::ui::Main_Options().Id,"IDC_OK_MAIN");
        step=Step::Return;
        return;
    case Step::Enhancements: {
        namespace ui = engine::ui::enhancements;
        namespace prefs = engine::enhancements;
        const auto id = engine::ui::Main_Options().Id;
        Require_Menu(ready(id) && ui::Is_Open(), "Enhancements button did not open the panel");
        const auto window = Current().Window;
        RECT rect{};
        Require_Menu(GetClientRect(window,&rect) && !IsWindowVisible(window) &&
                     (GetWindowLongPtrW(window,GWL_EXSTYLE)&WS_EX_NOACTIVATE), "Unsafe panel probe window");
        const ui::Layout layout(float(rect.right),float(rect.bottom));
        auto click = [&](ui::Box box) {
            const auto point = MAKELPARAM(int(layout.X+(box.X+box.W/2)*layout.Scale),
                                          int(layout.Y+(box.Y+box.H/2)*layout.Scale));
            SendMessageA(window,WM_LBUTTONDOWN,MK_LBUTTON,point);
            SendMessageA(window,WM_LBUTTONUP,0,point);
        };
        auto later = [&] {
            Require_Menu(ui::panel.Screen==ui::Page::Restart && ui::Is_Open(),"Missing restart confirmation");
            Render_Menu_Input();
            click(ui::StayBox);
            Require_Menu(!ui::Is_Open() && !Current().Quit,"Later did not keep the game open");
        };
        auto reopen = [&] {
            Require_Menu(!ui::Is_Open() && ready(id), "Enhancements did not return to Options");
            Click_Menu_Control(id,ui::ButtonName);
            Require_Menu(ui::Is_Open(), "Enhancements did not reopen");
        };
        auto fps = [] { return prefs::Enabled(prefs::Feature::Frame_Rate); };
        if (request=="restart") {
            const auto roots=FileClass::Data_Roots_Snapshot(true);
            Require_Menu(std::any_of(roots.begin(),roots.end(),[](const auto& root) {
                return std::string_view(root).find("Local Test")!=std::string_view::npos;
            }),"Restart lost the local mod");
            if (!prefs::Applied().Master) {
                click(ui::MasterBox);
                click(ui::Row(int(prefs::Feature::Vulkan)));
                click(ui::ApplyBox);
                Render_Menu_Input();
                Require_Menu(ui::panel.RestartShown,"Missing Vulkan restart prompt");
                click(ui::JumpBox);
                Require_Menu(Current().Quit,"Restart now did not close the game");
            } else {
                Require_Menu(engine::graphics::Vulkan_Active(),"Restart did not switch renderers");
                click(ui::Row(int(prefs::Feature::Frame_Rate)));
                click(ui::ApplyBox);
                Require_Menu(!ui::Is_Open() && fps(),"Live feature triggered a restart");
                PostMessageA(window,WM_CLOSE,0,0);
            }
            step=Step::Done;
            return;
        }
        if (request == "hyper_jump" || request == "unrest") {
            const auto feature = request == "unrest" ? prefs::Feature::Imperial_Unrest : prefs::Feature::Hyper_Jumping;
            const bool before = prefs::Enabled(feature);
            if (!prefs::Applied().Master) click(ui::MasterBox);
            while (ui::panel.Scroll + ui::Rows <= int(feature)) click(ui::DownBox);
            click(ui::Row(int(feature) - ui::panel.Scroll));
            click(ui::ApplyBox);
            Require_Menu(prefs::Enabled(feature) != before, "Gameplay enhancement did not follow Apply");
            reopen();
        } else if (request == "verbose") {
            constexpr auto feature = prefs::Feature::Verbose_Logging;
            const bool before = prefs::Enabled(feature);
            if (!prefs::Applied().Master) click(ui::MasterBox);
            click(ui::DownBox);
            click(ui::Row(int(feature) - ui::panel.Scroll));
            click(ui::ApplyBox);
            Require_Menu(prefs::Enabled(feature) != before && engine::verbose::Enabled() == !before,
                         "Verbose logging did not follow Apply");
            reopen();
        } else if (request == "models" || request == "fidelity") {
            using Feature = prefs::Feature;
            if (!prefs::Applied().Master) {
                click(ui::MasterBox);
                click(ui::Row(int(Feature::Model_Viewer)));
                click(ui::Row(int(Feature::HD_Art)));
                click(ui::ApplyBox);
                later();
                reopen();
            }
            Require_Menu(prefs::Enabled(Feature::Model_Viewer) &&
                         !prefs::Applied().Selectable(Feature::Enemy_AI),"Invalid model settings");
            click(ui::MoreBox(ui::Row(int(Feature::HD_Art))));
            Require_Menu(ui::panel.Screen==ui::Page::Readme,"HD readme did not open");
            engine::graphics::Request_Development_Stage_Capture();
            Render_Menu_Input();
            click(ui::BackBox);
            click(ui::MoreBox(ui::Row(int(Feature::Model_Viewer))));
            Require_Menu(ui::panel.Screen==ui::Page::Viewer,"Viewer did not open");
            auto& viewer=ui::viewer;
            auto key=[&](int code) {
                SendMessageA(window,WM_KEYDOWN,code,1);
                SendMessageA(window,WM_KEYUP,code,0xc0000001);
            };
            auto search=[&](const char* name, bool allow_empty=false) {
                key(VK_DELETE);
                for (; *name; ++name) SendMessageA(window,WM_CHAR,*name,1);
                Render_Menu_Input();
                Require_Menu(!viewer.Results.empty() && viewer.Results[viewer.Index]==viewer.Query,
                             "Viewer selected the wrong model");
                Require_Menu((viewer.Drawn && viewer.Triangles) ||
                             (allow_empty && !viewer.Drawn && !viewer.Triangles),"Model did not render");
                std::fprintf(stderr,"Viewer rendered: %s HD=%d triangles=%u\n",
                             viewer.Results[viewer.Index].c_str(),int(viewer.HD),viewer.Triangles);
            };
            search("ev_at-at");
            search("ev_stardestroyer_d");
            search("ev_stardestroyer_hulk");
            engine::graphics::Request_Development_Stage_Capture();
            search("ev_stardestroyer_hp00_b-l");
            engine::graphics::Request_Development_Stage_Capture();
            search("ev_stardestroyer_hp00_e",true);
            search("ev_tartancruiser");
            auto drag=[&](bool right) {
                auto point=[&](int x,int y){return MAKELPARAM(int(layout.X+x*layout.Scale),int(layout.Y+y*layout.Scale));};
                SendMessageA(window,right?WM_RBUTTONDOWN:WM_LBUTTONDOWN,right?MK_RBUTTON:MK_LBUTTON,point(420,300));
                SendMessageA(window,WM_MOUSEMOVE,right?MK_RBUTTON:MK_LBUTTON,point(540,340));
                SendMessageA(window,right?WM_RBUTTONUP:WM_LBUTTONUP,0,point(540,340));
            };
            drag(false);
            drag(true);
            POINT mouse{int(layout.X+500*layout.Scale),int(layout.Y+300*layout.Scale)};
            ClientToScreen(window,&mouse);
            SendMessageA(window,WM_MOUSEWHEEL,MAKEWPARAM(0,WHEEL_DELTA),MAKELPARAM(mouse.x,mouse.y));
            Require_Menu(viewer.Zoom>1 && viewer.Yaw>2 && viewer.PanX>100,"Viewer controls failed");
            Render_Menu_Input();
            click(ui::FitBox);
            Require_Menu(viewer.Zoom==1 && viewer.PanX==0,"Viewer reset failed");
            engine::graphics::Request_Development_Stage_Capture();
            Render_Menu_Input();
            if (request=="fidelity") {
                auto capture=[&](const char* label) {
                    std::fprintf(stderr,"Fidelity capture: %s\n",label);
                    engine::graphics::Request_Development_Stage_Capture();
                    Render_Menu_Input();
                };
                capture("hull-material");
                Require_Menu(viewer.Materials && viewer.Drawn,"Material shader unavailable");
                click(ui::ViewerControl(2)); capture("hull-studio");
                Require_Menu(!viewer.Materials && viewer.Drawn,"Studio preview failed");
                click(ui::ViewerControl(2)); click(ui::ViewerControl(3));capture("hull-team");
                for (int i=0;i<3;++i) click(ui::ViewerControl(3));
                click(ui::ViewerControl(0)); capture("hull-stock");
                Require_Menu(!viewer.AllowHD && !viewer.HD && viewer.Zoom==1,"Stock comparison failed");
                click(ui::ViewerControl(0));
                search("rv_xwing"); capture("fighter-high");
                const auto high=viewer.Triangles;
                click(ui::ViewerControl(1));capture("fighter-low");
                Require_Menu(viewer.Level==0 && viewer.Triangles && viewer.Triangles<high,"Viewer LOD failed");
                search("ev_at-at"); capture("walker-bind");
                Require_Menu(!viewer.Animations.empty(),"No walker animations");
                for (const auto& clip:viewer.Animations) {
                    key(VK_F6);
                    if (clip=="ev_at-at_move_00") break;
                }
                capture("walker-start");
                Require_Menu(viewer.Playing && viewer.Drawn && viewer.Clip>=0 &&
                             viewer.Animations[viewer.Clip]=="ev_at-at_move_00","Walk animation did not start");
                const auto until=GetTickCount64()+450;
                do { Render_Menu_Input(); } while (GetTickCount64()<until);
                capture("walker-animation");
                search("ev_stardestroyer");capture("capital-hull");
                const auto hull=viewer.Triangles;
                click(ui::ViewerControl(5));capture("capital-assembled");
                Require_Menu(viewer.Attached && viewer.Triangles>hull,"Hardpoint assembly failed");
            }
            key(VK_ESCAPE);
            Require_Menu(ui::panel.Screen==ui::Page::Options,"Viewer escape failed");
            click(ui::MoreBox(ui::Row(int(Feature::Model_Viewer))));
            Render_Menu_Input();
            Require_Menu(viewer.Drawn,"Viewer reopen failed");
            click(ui::BackBox);
            if (request=="fidelity") {
                while (ui::panel.Scroll<int(Feature::Filtering) && ui::panel.Selectable(ui::Down)) click(ui::DownBox);
                auto row=[&](int n){return ui::Row(n-ui::First-ui::panel.Scroll);};
                for (int n:{ui::FilterRow,ui::AARow}) {
                    if (!ui::panel.Draft.Selected[n-ui::First]) click(row(n));
                    click(ui::ScaleButton(row(n),ui::Smaller));
                    click(ui::ScaleButton(row(n),ui::Larger));
                }
                Require_Menu(ui::panel.Draft.Filtering==8 && ui::panel.Draft.Samples==4,"Fidelity controls collided");
                click(ui::ApplyBox);reopen();
                while (ui::panel.Selectable(ui::Down)) click(ui::DownBox);
            }
        } else if (request == "renderer") {
            using Feature = prefs::Feature;
            auto row = [](Feature feature) { return ui::Row(static_cast<int>(feature)); };
            Require_Menu(!prefs::Applied().Master, "Renderer probe requires defaults");
            click(ui::MasterBox);
            click(row(Feature::Frame_Rate));
            const auto before = ui::panel.Draft;
            click(row(Feature::Native_4K));
            click(row(Feature::UI_Scaling));
            Require_Menu(ui::panel.Draft == before, "Direct3D 9 accepted Vulkan-only controls");
            click(row(Feature::Vulkan));
            click(row(Feature::Native_4K));
            click(row(Feature::UI_Scaling));
            click(ui::ScaleButton(row(Feature::UI_Scaling),ui::Smaller));
            Require_Menu(ui::panel.Draft.ScalePercent == 105, "UI scale decrement failed");
            SendMessageA(window,WM_KEYDOWN,VK_RIGHT,1);
            SendMessageA(window,WM_KEYUP,VK_RIGHT,0xc0000001);
            click(row(Feature::Vulkan));
            Require_Menu(!ui::panel.Draft.Enabled(Feature::Native_4K) &&
                         !ui::panel.Draft.Enabled(Feature::UI_Scaling), "Dependent settings still active");
            click(row(Feature::Vulkan));
            click(ui::ApplyBox);
            Require_Menu(fps() && prefs::Enabled(Feature::Vulkan) && prefs::Enabled(Feature::Native_4K) &&
                         prefs::Enabled(Feature::UI_Scaling) && prefs::Applied().ScalePercent == 110,
                         "Renderer settings not saved");
            later();
            reopen();
        } else if (request == "enhancements") {
            Require_Menu(!fps() && !prefs::Applied().Master, "Expected a fresh profile");
            click(ui::MasterBox);
            click(ui::Row(0));
            click(ui::CancelBox);
            Require_Menu(!fps() && !prefs::Applied().Master, "Cancel changed the profile");
            reopen();
            click(ui::MasterBox);
            click(ui::Row(0));
            click(ui::ApplyBox);
            Require_Menu(fps(), "Counter was not applied");
            reopen();
            click(ui::MasterBox);
            click(ui::ApplyBox);
            Require_Menu(!fps() && prefs::Applied().Selected[0], "Master lost the feature choice");
            reopen();
            click(ui::MasterBox);
            click(ui::ApplyBox);
            Require_Menu(fps(), "Master did not restore the feature choice");
            reopen();
        } else {
            Require_Menu(fps(), "Fresh process did not restore the counter");
        }
        engine::graphics::Request_Development_Stage_Capture();
        Render_Menu_Input();
        Require_Menu(ui::Is_Open(), "Enhancements renderer failed");
        Report_Display_State();
        if (request == "enhancements_reload") {
            click(ui::ResetBox);
            const bool prompt = engine::graphics::Restart_Required(ui::panel.Draft);
            click(ui::ApplyBox);
            if (prompt) later();
            Require_Menu(prefs::Applied() == prefs::Preferences{}, "Defaults did not clear selections");
        } else {
            SendMessageA(window,WM_KEYDOWN,VK_ESCAPE,1);
            SendMessageA(window,WM_KEYUP,VK_ESCAPE,0xc0000001);
        }
        Require_Menu(!ui::Is_Open() && ready(id), "Panel dismissed the underlying dialog");
        Click_Menu_Control(id,"IDC_OK_MAIN");
        step = Step::Return;
        return;
    }
    case Step::Settings: {
        static int action=0;
        const int options=engine::ui::Main_Options().Id;
        const int video=engine::ui::Video_Options().Id;
        const int audio=engine::ui::Audio_Options().Id;
        const int advanced=engine::ui::Advanced_Video_Options().Id;
        if(!ready(action==0 ? audio : action==1 || action==5 ? options : action==3 ? advanced : video)) return;
        Render_Menu_Input();
        switch(action++) {
        case 0: Click_Menu_Control(audio,"IDC_CANCEL"); break;
        case 1: Click_Menu_Control(options,"IDC_MAIN_OPTIONS_VIDEO"); break;
        case 2: Click_Menu_Control(video,"IDC_ADVANCED"); break;
        case 3: Click_Menu_Control(advanced,"IDC_CANCEL"); break;
        case 4: Click_Menu_Control(video,"IDC_CANCEL"); break;
        case 5: Click_Menu_Control(options,"IDC_OK_MAIN"); step=Step::Return; break;
        }
        return;
    }
    case Step::Keyboard: {
        static int action=0;
        auto& profile=player_profile::Global();
        const auto* draft=profile.KeySettingsCopy.Storage();
        const auto* live=profile.KeySettings.Storage();
        const int id=engine::ui::Keyboard_Options_Id();
        const auto& options=engine::ui::Main_Options();
        const auto& prompt=engine::ui::Deferred_Dialog();
        const bool back=action==12 || action==15;
        if(!ready(back ? options.Id : prompt.Active ? prompt.Id : id)) return;
        Require_Menu(back ? id==-1 : !options.Active, "Keyboard dialog stack incorrect");
        if(action==0 || action==2 || action==8 || action==10) engine::graphics::Request_Development_Stage_Capture();
        Render_Menu_Input();
        auto capture=[&](int key) {
            Click_Menu_Control(id,"IDC_EDIT_SELECT_ALL");
            SendMessageA(Current().Window,WM_KEYDOWN,key,1);
            SendMessageA(Current().Window,WM_KEYUP,key,0xc0000001);
        };
        std::fprintf(stderr,"Keyboard probe: action=%d draft=%u applied=%u prompt=%d\n",
                     action,draft->Vector[10].Keycode,live->Vector[10].Keycode,prompt.Active);
        switch(action++) {
        case 0: capture(VK_F11); break;
        case 1:
            Require_Menu(draft->Vector[10].Keycode==VK_F11 && live->Vector[10].Keycode=='A',"Keyboard capture failed");
            capture('F'); break;
        case 2: Require_Menu(prompt.Active,"Missing key conflict"); Click_Menu_Control(prompt.Id,"IDC_DIALOG_BOX_BUTTON_LEFT"); break;
        case 3: Require_Menu(!prompt.Active && draft->Vector[10].Keycode==VK_F11,"Cancel changed binding"); capture('F'); break;
        case 4: Require_Menu(prompt.Active,"Missing second conflict"); Click_Menu_Control(prompt.Id,"IDC_DIALOG_BOX_BUTTON_RIGHT"); break;
        case 5:
            Require_Menu(!prompt.Active && draft->Vector[10].Keycode=='F' && draft->Vector[12].Keycode==0xffffffffu,
                         "Reassignment did not clear the old action");
            Click_Menu_Control(id,"IDC_KEYBOARD_OPTIONS_2"); break;
        case 6: Click_Menu_Control(id,"IDC_KEYBOARD_OPTIONS_3"); break;
        case 7: Click_Menu_Control(id,"IDC_KEYBOARD_OPTIONS_4"); break;
        case 8: Click_Menu_Control(id,"IDC_KEYBOARD_OPTIONS_5"); break;
        case 9: Click_Menu_Control(id,"IDC_KEYBOARD_OPTIONS_1"); break;
        case 10:
            Require_Menu(draft->Vector[10].Keycode=='F' && live->Vector[10].Modifier==2,"Page switch lost edits");
            Click_Menu_Control(id,"IDC_APPLY"); break;
        case 11: Require_Menu(live->Vector[10].Keycode=='F',"Apply failed"); Click_Menu_Control(id,"IDC_OK"); break;
        case 12: Click_Menu_Control(options.Id,"IDC_MAIN_OPTIONS_KEYBOARD"); break;
        case 13: Require_Menu(draft->Vector[10].Keycode=='F',"Reopen lost changes"); Click_Menu_Control(id,"IDC_RESTORE_DEFAULTS"); break;
        case 14:
            Require_Menu(draft->Vector[10].Modifier==2 && draft->Vector[10].Keycode=='A' && live->Vector[10].Keycode=='F',
                         "Defaults changed applied keys");
            Click_Menu_Control(id,"IDC_OK"); break;
        case 15:
            Require_Menu(live->Vector[10].Keycode=='F',"Back applied unconfirmed changes");
            Click_Menu_Control(options.Id,"IDC_OK_MAIN");
            step=Step::Return;
            break;
        }
        return;
    }
    case Step::GameplayOpen:
        Check_Gameplay_Page(false);
        std::fprintf(stderr, "Menu input verified: Gameplay rendered\n");
        Click_Menu_Control(engine::ui::Gameplay_Options().Id, "IDC_DELAY_TOOLTIPS");
        step = Step::GameplayChanged;
        return;
    case Step::GameplayChanged:
        Check_Gameplay_Page(true);
        std::fprintf(stderr, "Menu input verified: pending tooltip delay enabled\n");
        Click_Menu_Control(engine::ui::Gameplay_Options().Id, "IDC_DEFAULTS_BUTTON");
        step = Step::GameplayDefaults;
        return;
    case Step::GameplayDefaults:
        Check_Gameplay_Page(false);
        std::fprintf(stderr, "Menu input verified: Defaults cleared tooltip delay\n");
        Click_Menu_Control(engine::ui::Gameplay_Options().Id, "IDC_DELAY_TOOLTIPS");
        step = Step::GameplayCancel;
        return;
    case Step::GameplayCancel:
        Check_Gameplay_Page(true);
        Require_Menu(Check_Gameplay_Profile("pending") == before_gameplay,
                     "Pending gameplay options changed the profile");
        std::fprintf(stderr, "Menu input verified: pending profile unchanged\n");
        Click_Menu_Control(engine::ui::Gameplay_Options().Id, "IDC_CANCEL_BUTTON");
        step = Step::GameplayReopen;
        return;
    case Step::GameplayReopen: {
        const auto& options = engine::ui::Main_Options();
        Require_Menu(options.Active && ready(options.Id) && !engine::ui::Gameplay_Options().Active &&
                     engine::ui::Gameplay_Options().Id == -1 && Check_Gameplay_Profile("cancel") == before_gameplay,
                     "Cancel did not restore Options unchanged");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Gameplay cancelled\n");
        Click_Menu_Control(options.Id, "IDC_MAIN_OPTIONS_GAMEPLAY");
        step = Step::GameplayAccept;
        return;
    }
    case Step::GameplayAccept:
        Check_Gameplay_Page(false);
        std::fprintf(stderr, "Menu input verified: Gameplay reopened unchanged\n");
        Click_Menu_Control(engine::ui::Gameplay_Options().Id, "IDC_DELAY_TOOLTIPS");
        step = Step::GameplaySaved;
        return;
    case Step::GameplaySaved:
        Check_Gameplay_Page(true);
        Require_Menu(Check_Gameplay_Profile("before_accept") == before_gameplay,
                     "Gameplay options changed before Accept");
        std::fprintf(stderr, "Menu input verified: Gameplay change ready\n");
        Click_Menu_Control(engine::ui::Gameplay_Options().Id, "IDC_BUTTON_ACCEPT");
        step = Step::Load;
        return;
    case Step::Load:
        if (request == "gameplay") {
            const auto& options = engine::ui::Main_Options();
            auto expected = before_gameplay;
            expected[3] = 1;
            Require_Menu(options.Active && ready(options.Id) && !engine::ui::Gameplay_Options().Active &&
                         engine::ui::Gameplay_Options().Id == -1 && Check_Gameplay_Profile("accept") == expected,
                         "Gameplay Accept did not save the single change");
            Render_Menu_Input();
            std::fprintf(stderr, "Menu input verified: Gameplay change saved\n");
            Click_Menu_Control(options.Id, "IDC_OK_MAIN");
            step = Step::Return;
            return;
        }
        Require_Menu(main() && !engine::ui::Main_Options().Active, "Options did not return to main");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: main after Options\n");
        Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_LOAD_GAME_MAIN");
        step = Step::LoadCancel;
        return;
    case Step::LoadCancel: {
        if(load_delete) {
            if(probe_delete()) {
                started=GetTickCount64();
                step=reload_survivor ? Step::Galaxy : Step::Return;
            }
            return;
        }
        const auto& load = engine::saves::Load_Dialog();
        Require_Menu(!main() && load.Active && load.From_Menu && visible(load.Dialog), "Load Game did not open");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Load Game rendered\n");
        Click_Menu_Control(load.Dialog, "IDC_LOAD_CANCEL_BUTTON");
        step = Step::Return;
        return;
    }
    case Step::Multiplayer:
        Require_Menu(!main() && visible(engine::ui::Multiplayer_Dialog_Id()), "Multiplayer did not open");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Multiplayer rendered\n");
        Click_Menu_Control(engine::ui::Multiplayer_Dialog_Id(), "IDC_OK_MAIN");
        step = Step::Return;
        return;
    case Step::Tutorial: {
        if (!ready(tutorial.Dialog)) {
            Require_Menu(GetTickCount64() - started < 15000, "Tutorial picker did not become ready");
            return;
        }
        auto find = [&](const std::string& key) {
            return engine::ui::Find_Named_Control(engine::ui::Primary_GUI_Manager(), tutorial.Dialog, &key);
        };
        const auto* list = static_cast<const engine::ui::Listbox*>(find("IDC_STAGING_MAP_LIST"));
        const auto* image = static_cast<const engine::ui::Custom_Image*>(find("IDC_IMAGE"));
        const auto* map = tutorial.Selected();
        Require_Menu(!main() && !single.Active && map && map->Flag260 && list &&
                     list->Rows.size() == tutorial.Maps.size() && list->Selected == 0 &&
                     image && image->Center.Texture, "Tutorial list or preview missing");
        Render_Menu_Input();
        std::fprintf(stderr, "Tutorial selection: name=%s rows=%zu markers=%zu\n",
                     map->Name.c_str(), tutorial.Maps.size(), engine::ui::Control_Images().size());
        std::fprintf(stderr, "Menu input verified: Tutorial picker rendered\n");
        if (request == "tutorial_play") {
            scenario = map->Name.c_str();
            started = GetTickCount64();
            Click_Menu_Control(tutorial.Dialog, "IDC_PLAY_BUTTON");
            step = Step::TutorialGame;
            return;
        }
        Click_Menu_Control(tutorial.Dialog, "IDC_CANCEL_BUTTON");
        step = Step::Return;
        return;
    }
    case Step::TutorialGame: {
        Require_Menu(GetTickCount64() - started < 45000, "Tutorial did not start");
        auto* mode = *engine::modes::Manager_Field<void*, 0x38>();
        if (!mode || main() || tutorial.Dialog != -1 || !Current().Input_Enabled || !players::Primary_Count()) return;
        if (reinterpret_cast<int(*)(void*)>((*static_cast<void***>(mode))[28])(mode) != 0) return;
        const auto& name = *reinterpret_cast<const game_stl::String*>(static_cast<const unsigned char*>(mode) + 0x348);
        Require_Menu(!_stricmp(name.c_str(), scenario.c_str()), "Tutorial world mismatch");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input complete: tutorial_play rendered %s\n", name.c_str());
        std::fflush(stderr);
        step = Step::Done;
        return;
    }
    case Step::Single:
        if(!ready(single.Dialog)) return;
        Require_Menu(!main() && single.Active && visible(single.Dialog), "Single Player did not open");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Single Player rendered\n");
        if (request == "single") {
            Click_Menu_Control(single.Dialog, "IDC_BACK_BUTTON_MAIN");
            step = Step::Return;
            return;
        }
        started = GetTickCount64();
        if (resize) {
            resize_client(2560,1440);
            started=GetTickCount64();
        }
        if (custom || skirmish) {
            Click_Menu_Control(single.Dialog, custom ? "IDC_CUSTOM_CAMPAIGN_BUTTON" : "IDC_SKIRMISH_GAMES_BUTTON");
            step = Step::Staging;
            return;
        }
        Click_Menu_Control(single.Dialog, "IDC_NEW_CAMPAIGN_BUTTON");
        step = Step::Campaign;
        return;
    case Step::ResizeBack:
        engine::graphics::Request_Development_Stage_Capture();
        Render_Menu_Input();
        step=Step::Factions;
        return;
    case Step::Factions: {
        static unsigned action = 0;
        Require_Menu(ready(staging.Dialog), "Faction popup lost the staging dialog");
        if (!Probe_Campaign_Factions(action, request == "conquest")) return;
        confirm_campaign();
        return;
    }
    case Step::SelectMode:
    case Step::Staging: {
        const int dialog = custom ? staging.Dialog : lobby.Dialog;
        if (!ready(dialog)) {
            Require_Menu(GetTickCount64() - started < 15000, "Staging dialog did not become ready");
            return;
        }
        const std::string list("IDC_STAGING_MAP_LIST"), preview("IDC_IMAGE");
        auto* gui = engine::ui::Primary_GUI_Manager();
        const auto* image = static_cast<const engine::ui::Custom_Image*>(engine::ui::Find_Named_Control(gui, dialog, &preview));
        const int rows = engine::ui::Named_Listbox_Row_Count_Signed(gui, dialog, &list);
        std::fprintf(stderr, "Staging state: rows=%d image=%d faction=%d scenario=%d\n",
                     rows, !!(image && image->Center.Texture), staging.Faction, !!staging.Scenario);
        Require_Menu(!main() && !single.Active && rows > 0 && image && image->Center.Texture, "Missing staging preview or maps");
        if (custom) {
            auto* map = staging.Selected();
            Require_Menu(map && !map->Flag260 && static_cast<size_t>(rows) == staging.Maps.size() && staging.Scenario &&
                         staging.Faction >= 0 && staging.Difficulty == 1, "Invalid custom campaign selection");
            if(resize) engine::graphics::Request_Development_Stage_Capture();
            Render_Menu_Input();
            if(resize) {
                resize_client(1280,720);
                step=Step::ResizeBack;
                return;
            }
            if (!resume) {
                if (camera_soak) {
                    // Leave the normal background battle running before testing the faction picker.
                    std::fprintf(stderr, "Conquest camera wait: frame=%d\n", *engine::simulation::Synchronizer_Field<int>());
                    due = GetTickCount64() + 150000;
                }
                step = Step::Factions;
                return;
            }
            confirm_campaign();
            return;
        }
        if (requested_mode != lobby.Mode && step == Step::Staging) {
            Click_Menu_Control(dialog, "IDC_GAME_TYPE_LIST", requested_mode);
            step = Step::SelectMode;
            return;
        }
        if (request=="battle" && engine::development::Environment("EAW_FORK_FIDELITY_MAP")=="dagobah") {
            int index=0;
            for (auto* map:lobby.Maps) {
                if (map && std::strstr(map->Filename.c_str(),"DAGOBAH")) break;
                ++index;
            }
            Require_Menu(index<int(lobby.Maps.size()),"Missing water map");
            if (lobby.Selected!=lobby.Maps[index]) {
                Click_Menu_Control(dialog,list.c_str(),index);
                Require_Menu(lobby.Selected==lobby.Maps[index],"Water map click failed");
            }
        }
        auto& roster = lobby.Players;
        auto choice = [&](const std::string& key) {
            return engine::ui::Named_Control_Selection_Index_Signed(gui, dialog, &key);
        };
        Require_Menu(lobby.Mode == requested_mode && lobby.Selected && static_cast<size_t>(rows) == lobby.Maps.size() &&
                     lobby.Selected->Type == (requested_mode == 3 ? 2u : 1u) && lobby.Slots >= 2 &&
                     roster.Count == 2 && !roster.Data[0].Computer && roster.Data[1].Computer &&
                     roster.Data[0].Team != roster.Data[1].Team && roster.Data[0].Color != roster.Data[1].Color,
                     "Skirmish map or roster mismatch");
        for (int i = 0; i < 2; ++i) {
            auto suffix = std::to_string(i);
            const auto& player = roster.Data[i];
            Require_Menu(choice("IDC_PLAYER_FACTION_" + suffix) == player.Faction &&
                         choice("IDC_PLAYER_TEAM_" + suffix) == player.Team &&
                         choice("IDC_PLAYER_COLOR_" + suffix) == player.Color &&
                         choice("IDC_PLAYER_NAME_" + suffix) == (i ? player.Difficulty + 2 : 0),
                         "Skirmish player controls do not reflect the roster");
        }
        if (request == "skirmish") {
            static unsigned action = 0;
            for (int i = 0; i < 2; ++i) {
                for (auto prefix : {"IDC_PLAYER_NAME_", "IDC_PLAYER_FACTION_", "IDC_PLAYER_COLOR_", "IDC_PLAYER_TEAM_"}) {
                    const std::string key = prefix + std::to_string(i);
                    auto* box = static_cast<engine::ui::Combobox*>(engine::ui::Find_Named_Control(gui, dialog, &key));
                    Require_Menu(box && box->Base.Vtable == engine::ui::Combobox_Table() && box->Child,
                                 "Missing skirmish dropdown");
                    auto* popup = static_cast<engine::ui::Listbox*>(box->Child);
                    const bool expanded = action == 1 && key == "IDC_PLAYER_FACTION_0";
                    Require_Menu(bool(box->Open) == expanded && bool(popup->Active) == expanded,
                                 "Skirmish dropdown visibility mismatch");
                }
            }
            engine::graphics::Request_Development_Stage_Capture();
            if (action < 2) {
                Render_Menu_Input();
                Click_Menu_Control(dialog, "IDC_PLAYER_FACTION_0", action ? roster.Data[0].Faction : -1);
                ++action;
                return;
            }
        }
        Render_Menu_Input();
        std::fprintf(stderr, "Skirmish selection: map=%s rows=%d mode=%d slots=%d human=%d ai=%d preview=%s\n",
                     lobby.Selected->Filename.c_str(), rows, lobby.Mode, lobby.Slots, roster.Data[0].Faction,
                     roster.Data[1].Faction, lobby.Preview ? "map" : "generic");
        std::fprintf(stderr, "Menu input verified: Skirmish rendered\n");
        if (play_skirmish) {
            battle_map = lobby.Selected->Filename.c_str();
            Click_Menu_Control(dialog, "IDC_SKIRMISH_START_GAME_BUTTON");
            started = GetTickCount64();
            step = Step::Battle;
        } else {
            Click_Menu_Control(dialog, "IDC_SELECT_OPTIONS");
            started = GetTickCount64();
            step = Step::Advanced;
        }
        return;
    }
    case Step::Advanced: {
        const auto id = engine::ui::Staging_Options_Dialog();
        if (!ready(id)) {
            Require_Menu(GetTickCount64() - started < 15000, "Advanced options did not open");
            return;
        }
        const std::string combo(custom ? "IDC_ALLOW_AUTORESOLVE_COMBO" : "IDC_WIN_CONDITION_COMBO");
        Require_Menu(engine::ui::Named_Control_Selection_Index_Signed(engine::ui::Primary_GUI_Manager(), id, &combo) >= 0,
                     "Advanced options selection missing");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: advanced options rendered\n");
        Click_Menu_Control(id, request == "control" ? "IDC_BUTTON_ACCEPT" : "IDC_CANCEL_BUTTON");
        step = Step::AdvancedReturn;
        return;
    }
    case Step::AdvancedReturn: {
        const auto id = custom ? staging.Dialog : lobby.Dialog;
        Require_Menu(engine::ui::Staging_Options_Dialog() == -1 && ready(id), "Advanced options did not restore staging");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: staging restored\n");
        Click_Menu_Control(id, "IDC_CANCEL_BUTTON");
        step = Step::Back;
        return;
    }
    case Step::CustomHard:
        Require_Menu(staging.Difficulty == 2 && staging.Scenario && scenario == staging.Scenario->Name.c_str(),
                     "Custom difficulty change failed");
        {
            const std::string hard("IDC_RADIO_CUSTOM_HARD");
            auto* radio = static_cast<engine::ui::Radio*>(engine::ui::Find_Named_Control(
                engine::ui::Primary_GUI_Manager(), staging.Dialog, &hard));
            Require_Menu(radio && radio->Selected, "Custom Hard radio is not checked");
        }
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Custom Hard rendered\n");
        if (resume || request == "conquest") {
            story_dialog = staging.Dialog;
            Click_Menu_Control(staging.Dialog, "IDC_PLAY_BUTTON");
            started = GetTickCount64();
            step = Step::Galaxy;
        } else {
            Click_Menu_Control(staging.Dialog, "IDC_SELECT_OPTIONS");
            started = GetTickCount64();
            step = Step::Advanced;
        }
        return;
    case Step::Battle:
    case Step::Fighting: {
        const auto& load = engine::ui::Battle_Load();
        auto* mode = *engine::modes::Manager_Field<void*, 0x38>();
        int kind = mode ? reinterpret_cast<int(*)(void*)>((*static_cast<void***>(mode))[28])(mode) : -1;
        std::fprintf(stderr, "Battle waiting: kind=%d dialog=%d ready=%d input=%d players=%d\n",
                     kind, load.Dialog, load.Ready, Current().Input_Enabled, players::Primary_Count());
        Require_Menu(GetTickCount64() - started < 90000, "Skirmish did not load");
        if (kind != (lobby.Space ? 2 : 1) || !Current().Input_Enabled || players::Primary_Count() < 2) return;
        if (visible(load.Dialog)) {
            if (step == Step::Fighting || !ready(load.Dialog)) return;
            Click_Menu_Control(load.Dialog, "IDC_BEGIN_BUTTON");
            step = Step::Fighting;
            return;
        }
        const auto& name = *reinterpret_cast<const game_stl::String*>(static_cast<const unsigned char*>(mode) + 0x70);
        std::fprintf(stderr, "Battle world: main=%d single=%d lobby=%d map=%s expected=%s mode=%d expected_mode=%d\n",
                     main(), single.Active, lobby.Dialog, name.c_str(), battle_map.c_str(),
                     *engine::modes::Manager_Field<int, 0x20>(), lobby.Mode);
        Require_Menu(!main() && !single.Active && lobby.Dialog == -1 && !_stricmp(name.c_str(), battle_map.c_str()) &&
                     *engine::modes::Manager_Field<int, 0x20>() == lobby.Mode, "Skirmish world mismatch");
        const auto& active = *players::Primary_Field<game_stl::Vector<const unsigned char*>>();
        Require_Menu(active.size() >= 2 && lobby.Players.Count == 2, "Skirmish roster was lost");
        for (int slot = 0; slot < 2; ++slot) {
            auto* player = active.First[slot];
            const auto& expected = lobby.Players.Data[slot];
            if (player) std::fprintf(stderr, "Battle player: slot=%d ai=%d team=%d faction_match=%d\n",
                slot, int(player[0x182]), *reinterpret_cast<const int*>(player + 0x54),
                *reinterpret_cast<void* const*>(player + 0x68) == engine::ui::Skirmish_Faction(expected.Faction));
            Require_Menu(player && player[0x182] == expected.Computer &&
                         *reinterpret_cast<const int*>(player + 0x54) == expected.Team &&
                         *reinterpret_cast<void* const*>(player + 0x68) == engine::ui::Skirmish_Faction(expected.Faction),
                         "Skirmish assigned a different team, faction or AI");
        }
        Render_Menu_Input();
        std::fprintf(stderr, "Skirmish battle ready: map=%s kind=%d players=%d human=%d ai=%d\n", name.c_str(), kind, players::Primary_Count(),
                     lobby.Players.Data[0].Faction, lobby.Players.Data[1].Faction);
        std::fprintf(stderr, "Menu input complete: %s rendered\n", request.c_str());
        std::fflush(stderr);
        step = engine::development::Environment("EAW_FORK_COMBAT")=="1" ? Step::Combat : Step::Done;
        return;
    }
    case Step::Combat:
    case Step::CombatOrder: {
        static const bool matched=request=="space" && engine::development::Current().Installed &&
            engine::development::Current().ID.starts_with("check-base-space-") &&
            !engine::development::Environment("EAW_FORK_SKIRMISH_SEED").empty() &&
            engine::development::Environment("EAW_FORK_FOLLOW_COMBAT")=="1";
        // The menu fade timer is unrelated to live combat. Recheck actual
        // input eligibility every pump and leave ordinary probes unchanged.
        if (matched) due=0;
        const auto* mode = *engine::modes::Manager_Field<const unsigned char*, 0x38>();
        if (!mode || !Current().Input_Enabled || *reinterpret_cast<const int*>(mode + 0x10) < 75) return;
        Require_Menu(engine::development::Current().ID.starts_with("check-"), "Combat probe requires a private profile");
        const auto sync=*engine::simulation::Synchronizer_Field<unsigned,0>();
        if (matched && sync<100) return;
        if (matched && step==Step::CombatOrder) {
            // Same minimap input and active-profile tether as test_combat.
            // Dispatch on simulation boundaries instead of polling a log.
            static unsigned next=0;
            constexpr unsigned schedule[]={360,366,374,380,383};
            if (sync<schedule[next]) return;
            const auto window=Current().Window;
            RECT area{};
            Require_Menu(!IsWindowVisible(window) && (GetWindowLongPtrW(window,GWL_EXSTYLE)&WS_EX_NOACTIVATE) &&
                GetClientRect(window,&area) && area.right==1280 && area.bottom==720 &&
                *engine::modes::Manager_Field<int,0x20>()==3 && lobby.Replay_Path.empty(),
                "Matched orders require the private local space fixture");
            auto* bindings=player_profile::Global().KeySettings.Storage();
            Require_Menu(bindings->Vector && bindings->ActiveCount>0x4d,"Missing matched tether binding");
            const auto key=bindings->Vector[0x4d].Keycode;
            Require_Menu(key && key<256 && leaf::Find_Key_Binding_BZ(bindings,key)==0x4d,"Matched tether conflict");
            const auto point=MAKELPARAM(156,561);
            const UINT messages[]={WM_MOUSEMOVE,WM_RBUTTONDOWN,WM_RBUTTONUP,WM_KEYDOWN,WM_KEYUP};
            const WPARAM buttons[]={0,MK_RBUTTON,0,WPARAM(key),WPARAM(key)};
            const LPARAM arguments[]={point,point,point,1,0xc0000001};
            // This hook runs just after Pump_Messages. A posted event could
            // otherwise land after an already-due simulation step. Dispatch
            // through the normal window procedure while still on its owner.
            Require_Menu(GetWindowThreadProcessId(window,nullptr)==GetCurrentThreadId() &&
                         sync==schedule[next],"Missed matched input boundary");
            SendMessageW(window,messages[next],buttons[next],arguments[next]);
            std::fprintf(stderr,"Fork matched input step=%u sync=%u\n",next,sync);
            if (++next==5) step=Step::Done;
            return;
        }
        // Some maps bring in the starting fleet after the camera flyby.
        if (!leaf::Select_All_Command_XN()) {
            due = GetTickCount64() + 500;
            return;
        }
        if (engine::development::Environment("EAW_FORK_FOLLOW_COMBAT")=="1") {
            auto* bindings=player_profile::Global().KeySettings.Storage();
            Require_Menu(bindings->Vector && bindings->ActiveCount>0x4d,"Missing tether binding");
            const auto key=bindings->Vector[0x4d].Keycode;
            Require_Menu(key && key<256 && leaf::Find_Key_Binding_BZ(bindings,key)==0x4d,"Tether key conflict");
            std::fprintf(stderr,"Fork combat camera binding=%u\n",unsigned(key));
        }
        std::fprintf(stderr, "Combat units selected\n");
        std::fflush(stderr);
        step = matched ? Step::CombatOrder : Step::Done;
        return;
    }
    case Step::Campaign: {
        // The optional prompt can finish on a later pump. Wait for its
        // replacement to finish fading in before checking the radio group.
        const auto& prompt = engine::ui::Deferred_Dialog();
        if (!ready(prompt.Active ? prompt.Id : campaign.Dialog)) {
            Require_Menu(GetTickCount64() - started < 15000, "Campaign dialog did not become ready");
            return;
        }
        if (prompt.Active) {
            Require_Menu(prompt.Callback == reinterpret_cast<std::uintptr_t>(&leaf::Tutorial_Map_Event_YN),
                         "Unexpected dialog instead of tutorial suggestion");
            if (request == "suggest") {
                Click_Menu_Control(prompt.Id, "IDC_DIALOG_BOX_BUTTON_LEFT");
                step = Step::Tutorial;
            } else Click_Menu_Control(prompt.Id, "IDC_DIALOG_BOX_BUTTON_RIGHT");
            return;
        }
        Require_Menu(request != "suggest", "Missing first-run tutorial suggestion");
        difficulty(1);
        Click_Menu_Control(campaign.Dialog, "IDC_RADIO_EASY");
        step = Step::Easy;
        return;
    }
    case Step::Easy:
        difficulty(0);
        Click_Menu_Control(campaign.Dialog, "IDC_RADIO_HARD");
        step = Step::Hard;
        return;
    case Step::Hard:
        difficulty(2);
        if (request == "story") {
            story_dialog = campaign.Dialog;
            Click_Menu_Control(campaign.Dialog, "IDC_MAIN_CAMPAIGN_START");
            started = GetTickCount64();
            step = Step::Galaxy;
            return;
        }
        Click_Menu_Control(campaign.Dialog, "IDC_RADIO_MEDIUM");
        step = Step::Cancel;
        return;
    case Step::Cancel:
        difficulty(1);
        Click_Menu_Control(campaign.Dialog, "IDC_CANCEL_BUTTON");
        step = Step::Back;
        return;
    case Step::Galaxy: {
        const char* expected = custom ? scenario.c_str() : engine::ui::Story_Campaign_Name;
        auto* graph = static_cast<unsigned char*>(engine::modes::Peek_Galactic_Pathfinder());
        auto* mode = *engine::modes::Manager_Field<void*, 0x38>();
        if (reload_survivor) {
            // Restoring an existing campaign does not run the new-game setup.
            // Check the live campaign, human player and simulation directly.
            const int kind=mode ? reinterpret_cast<int(*)(void*)>((*static_cast<void***>(mode))[28])(mode) : -1;
            const auto frame=mode ? *reinterpret_cast<const unsigned*>(static_cast<const char*>(mode)+0x10) : 0u;
            const auto nodes=graph ? reinterpret_cast<const game_stl::Vector<void*>*>(graph+0x40)->size() : 0;
            std::fprintf(stderr,"Delete reload: kind=%d frame=%u nodes=%zu ready=%d players=%d main=%d load=%d prompt=%d input=%d\n",
                         kind,frame,nodes,graph ? graph[0x12c] : -1,players::Primary_Count(),int(main()),
                         engine::saves::Load_Dialog().Active,engine::ui::Deferred_Dialog().Active,Current().Input_Enabled);
            Require_Menu(GetTickCount64()-started<30000,"Campaign reload did not resume");
            if(kind!=0 || !players::Primary_Count() || main() || engine::saves::Load_Dialog().Active ||
               engine::ui::Deferred_Dialog().Active || !Current().Input_Enabled) return;
            const int paused=*engine::modes::Manager_Field<int,0x2c>();
            std::fprintf(stderr,"Reload clock: pause=%d sync=%u menu=%u summary=%d\n",paused,
                         *engine::simulation::Synchronizer_Field<unsigned,0>(),
                         unsigned(*engine::modes::Manager_Field<unsigned char,0x1e4>()),
                         int(engine::ui::Dialog_Input_Activity().Story_Summary));
            static unsigned first=frame;
            static unsigned samples=0;
            ++samples;
            if(samples==1)engine::graphics::Request_Development_Stage_Capture();
            if(paused==1 && samples==3) {
                auto* bar=static_cast<unsigned char*>(engine::ui::Peek_Command_Bar());
                auto* widget=engine::ui::Named_Binding(0x26a);
                Require_Menu(bar&&widget,"Missing galactic pause button");
                auto* bounds=(*reinterpret_cast<void*(***)(void*)>(widget))[76](widget);
                float x=0,y=0;
                Require_Menu(bounds&&leaf::Project_World_Point_BW(*reinterpret_cast<void**>(bar+0xfc0),
                             static_cast<const char*>(bounds)+8,&x,&y,nullptr),"Missing pause position");
                RECT area{};
                GetClientRect(Current().Window,&area);
                float pixel[]={x*area.right,y*area.bottom};
                void* hit=nullptr;
                leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
                Require_Menu(hit==widget,"Galactic pause button obscured");
                auto point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
                SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
                leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
                SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
                SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
                std::fprintf(stderr,"Reload clicked galactic pause\n");
                return;
            }
            if(frame<=first+5) return;
            const auto& saved=*reinterpret_cast<const game_stl::String*>(static_cast<const char*>(mode)+0x348);
            const auto* local=static_cast<const unsigned char*>(leaf::Current_Pointer(players::Primary_Field<void>()));
            Require_Menu(saved.Size && local && !local[0x182],"Missing restored campaign or human player");
            Render_Menu_Input();
            std::fprintf(stderr,"Delete survivor loaded: name=%s before=%u after=%u\n",saved.c_str(),first,frame);
            std::fprintf(stderr,"Menu input complete: delete_reload galaxy rendered\n");
            std::fflush(stderr);
            step=Step::Done;
            return;
        }
        if (!graph || !mode || !graph[0x12c] || !players::Primary_Count() ||
            reinterpret_cast<int(*)(void*)>((*static_cast<void***>(mode))[28])(mode) != 0) {
            Require_Menu(GetTickCount64() - started < 45000, "Campaign start did not publish a galaxy");
            std::fprintf(stderr, "Campaign waiting: dialog=%d active=%d pending=%d mode=%d players=%d\n",
                         campaign.Dialog, engine::ui::Menu_Dialogs().Main_Campaign, !!campaign.Pending, !!mode, players::Primary_Count());
            std::fflush(stderr);
            return;
        }
        if (visible(story_dialog) && GetTickCount64() - started < 10000) return;
        const auto& nodes = *reinterpret_cast<const game_stl::Vector<void*>*>(graph + 0x40);
        std::fprintf(stderr, "Story transition: id=%d active=%d visible=%d pending=%d input=%d difficulty=%d\n",
                     campaign.Dialog, engine::ui::Menu_Dialogs().Main_Campaign, visible(story_dialog),
                     !!campaign.Pending, Current().Input_Enabled, *engine::modes::Manager_Field<int, 0xb8>());
        // Start_Game_Mode_AAP copies the authored campaign name into the galactic mode.
        const auto& name = *reinterpret_cast<const game_stl::String*>(static_cast<const unsigned char*>(mode) + 0x348);
        std::fprintf(stderr, "Story mode: name=%s nodes=%zu ready=%u modecount=%d\n", name.c_str(), nodes.size(),
                     unsigned(graph[0x12c]), *engine::modes::Manager_Field<int, 0x50>());
        Require_Menu(nodes.size() && graph[0x12c] == 1 && *engine::modes::Manager_Field<int, 0xb8>() == 2 &&
                     !_stricmp(name.c_str(), expected), "Campaign world mismatch");
        if (request == "conquest") {
            auto* local = static_cast<const unsigned char*>(leaf::Current_Pointer(players::Primary_Field<void>()));
            const auto& factions = engine::factions::Primary().Objects;
            Require_Menu(local && !local[0x182] && factions.ActiveCount > 1 &&
                         *reinterpret_cast<void* const*>(local + 0x68) == factions.Vector[1],
                         "Selected Empire did not become the local campaign faction");
            std::fprintf(stderr, "Faction launch: local=Empire scenario=%s\n", name.c_str());
        }
        Require_Menu(!main() && !single.Active && !engine::ui::Menu_Dialogs().Main_Campaign &&
                     staging.Dialog == -1 && !staging.Scenario && !campaign.Pending && !visible(story_dialog) && Current().Input_Enabled,
                     "Campaign did not release dialog or restore input");
        Render_Menu_Input();
        std::fprintf(stderr, "Campaign galaxy ready: name=%s difficulty=2 players=%d nodes=%zu\n",
                     expected, players::Primary_Count(), nodes.size());
        if(resume) {
            started=GetTickCount64();
            step=Step::PauseTest;
            return;
        }
        std::fprintf(stderr, "Menu input complete: %s galaxy rendered\n", request.c_str());
        std::fflush(stderr);
        step = Step::Done;
        return;
    }
    case Step::PauseTest: {
        Require_Menu(GetTickCount64()-started<120000,"Conquest menu did not resume");
        static int action=0;
        static auto* galaxy=*engine::modes::Manager_Field<void*,0x38>();
        Require_Menu(galaxy && galaxy==*engine::modes::Manager_Field<void*,0x38>() &&
                     !Current().Quit && !main(),"Conquest mode changed during pause");
        const auto frame=*reinterpret_cast<const unsigned*>(static_cast<const char*>(galaxy)+0x10);
        static unsigned before=0;
        const auto& activity=engine::ui::Dialog_Input_Activity();
        const auto& pause=engine::ui::Ingame_Options();
        const auto& options=engine::ui::Main_Options();
        const auto& prompt=engine::ui::Deferred_Dialog();
        auto* gui=engine::ui::Primary_GUI_Manager();
        const auto keys=engine::ui::Keyboard_Options_Id();
        const auto* draft=player_profile::Global().KeySettingsCopy.Storage();
        const auto* live=player_profile::Global().KeySettings.Storage();
        auto press=[&](int code) {
            SendMessageA(Current().Window,WM_KEYDOWN,code,1);
            SendMessageA(Current().Window,WM_KEYUP,code,0xc0000001);
        };
        if(activity.Story_Summary) {
            const auto id=engine::ui::Story_Summary().Dialog;
            if(ready(id)) Click_Menu_Control(id,"IDC_SUMMARY_DIALOG_CLOSE_BUTTON");
            return;
        }
        if (request=="planet_keys") {
            if (!Current().Input_Enabled || engine::ui::Has_Dialogs(gui)) return;
            // D and F cycle within the current ownership group. Start on a
            // selectable foreign planet so both directions take the non-local path.
            auto* bar=static_cast<unsigned char*>(engine::ui::Peek_Command_Bar());
            Require_Menu(bar && live->Vector[13].Keycode=='D' && live->Vector[12].Keycode=='F',
                         "Planet navigation requires default bindings");
            auto* rows=*reinterpret_cast<unsigned char**>(bar+0xde0);
            const int count=*reinterpret_cast<int*>(bar+0xde8);
            const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
            auto planet=[&](int i) { return *reinterpret_cast<void**>(rows+i*0x188); };
            auto foreign=[&](void* object) {
                auto* owner=static_cast<unsigned char*>(leaf::Get_Cached_Owner_Value_KR(object));
                return *reinterpret_cast<int*>(owner+4)!=local;
            };
            auto index=[&] { return *reinterpret_cast<int*>(bar+0xdf8); };
            static int start=-1, previous=-1;
            if (action==0) {
                for (int i=0; i<count; ++i) {
                    auto* object=planet(i);
                    if (!object || !foreign(object)) continue;
                    auto* data=*reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(object)+0xb8);
                    if (data && data[0x2c9] && leaf::Select_Campaign_Planet_AAO(bar,object,0)) {
                        start=i;
                        break;
                    }
                }
                Require_Menu(start>=0 && index()==start,"No foreign planet selected");
            } else if (action<=4) {
                const int key=action%2 ? 'D' : 'F';
                std::fprintf(stderr,"Planet navigation: key=%c from=%d frame=%u\n",key,index(),frame);
                std::fflush(stderr);
                press(key);
                const int current=index();
                Require_Menu(current>=0 && current<count && planet(current) &&
                             planet(current)==*reinterpret_cast<void**>(bar+0x2150) && foreign(planet(current)),
                             "Planet hotkey lost the selection or changed ownership group");
                if (action==1) previous=current;
                Require_Menu(previous!=start && current==(action%2 ? previous : start),
                             "Planet hotkeys did not round-trip");
                before=frame;
                engine::graphics::Request_Development_Stage_Capture();
                Render_Menu_Input();
            } else {
                if (frame<=before+5) return;
                Require_Menu(index()==start,"Planet selection changed after navigation");
                std::fprintf(stderr,"Menu input complete: planet_keys start=%d previous=%d before=%u after=%u\n",
                             start,previous,before,frame);
                std::fflush(stderr);
                step=Step::Done;
                PostMessageA(Current().Window,WM_CLOSE,0,0);
                return;
            }
            ++action;
            return;
        }
        constexpr const char* fields[]={"IDC_EDIT_SCROLL_UP","IDC_EDIT_SCROLL_DOWN",
                                       "IDC_EDIT_SCROLL_LEFT","IDC_EDIT_SCROLL_RIGHT"};
        constexpr unsigned wasd[]={'W','S','A','D'};
        constexpr int cleared[]={18,16,15,13};
        auto verify=[&](const profile_keys::Storage* bindings) {
            for(int i=0;i<4;++i) {
                const auto& row=bindings->Vector[69+i];
                Require_Menu(row.Keycode==wasd[i] && !row.Modifier &&
                             bindings->Vector[cleared[i]].Keycode==0xffffffffu,"Conquest lost WASD bindings");
            }
        };
        if(action==0) {
            if(!Current().Input_Enabled || engine::ui::Has_Dialogs(gui)) return;
            if(request=="conquest_resume") verify(live);
            press(VK_ESCAPE);
        } else if(action==1) {
            if(!ready(pause.Dialog)) return;
            Require_Menu(activity.Game_Options && pause.Audio_Paused,"Conquest did not pause");
            if(request=="conquest_resume") {
                Click_Menu_Control(pause.Dialog,"IDC_GAME_OPTIONS_QUIT");
                action=15;
                return;
            }
            Click_Menu_Control(pause.Dialog,deleting ? "IDC_SAVE_GAME" : "IDC_INGAME_OPTIONS");
        } else if(deleting && action<16) {
            if(probe_delete()) action=16;
            return;
        } else if(action==2) {
            if(!ready(options.Id)) return;
            if (pause_enhancements) {
                namespace panel = engine::ui::enhancements;
                const std::string network("IDC_IN_GAME_OPTIONS_NETWORK");
                Require_Menu(engine::ui::Find_Named_Control(gui,options.Id,&network) != nullptr,
                             "Network is missing from in-game Options");
                engine::graphics::Request_Development_Stage_Capture();
                Render_Menu_Input();
                Click_Menu_Control(options.Id,panel::ButtonName);
                Require_Menu(panel::Is_Open() && pause.Audio_Paused,"Enhancements lost campaign pause");
                Report_Display_State();
                engine::graphics::Request_Development_Stage_Capture();
                Render_Menu_Input();
                if (request=="restart_pause") {
                    // Enable the master switch and Vulkan, then navigate up to Apply.
                    Require_Menu(!engine::enhancements::Applied().Master,"Expected fresh pause settings");
                    for (int key : {VK_DOWN,VK_RETURN,VK_DOWN,VK_DOWN,VK_RETURN,VK_UP,VK_UP,VK_UP,VK_RETURN})
                        press(key);
                    engine::graphics::Request_Development_Stage_Capture();
                    Render_Menu_Input();
                    Require_Menu(panel::panel.RestartShown && pause.Audio_Paused,"Restart prompt lost campaign pause");
                    press(VK_RETURN);
                    Require_Menu(!Current().Quit && pause.Audio_Paused,"Later closed the campaign");
                } else press(VK_ESCAPE);
                Require_Menu(!panel::Is_Open() && ready(options.Id),"Did not return to Options");
                action = 14;
                return;
            }
            Click_Menu_Control(options.Id,"IDC_IN_GAME_OPTIONS_KEYBOARD");
        } else if(action==3) {
            if(!ready(keys)) return;
            Click_Menu_Control(keys,"IDC_KEYBOARD_OPTIONS_4");
        } else if(action<12) {
            const int row=(action-4)/2;
            if(action%2==0) {
                if(!ready(keys)) return;
                Click_Menu_Control(keys,fields[row]);
                press(wasd[row]);
            } else {
                if(!ready(prompt.Id)) return;
                Click_Menu_Control(prompt.Id,"IDC_DIALOG_BOX_BUTTON_RIGHT");
            }
        } else if(action==12) {
            if(!ready(keys)) return;
            verify(draft);
            Require_Menu(live->Vector[69].Keycode==VK_UP,"Unsaved scrolling change became live");
            Click_Menu_Control(keys,"IDC_APPLY");
        } else if(action==13) {
            if(!ready(keys)) return;
            verify(live);
            Click_Menu_Control(keys,"IDC_OK");
        } else if(action==14) {
            if(!ready(options.Id)) return;
            Click_Menu_Control(options.Id,"IDC_OK_IN_GAME");
        } else if(action==15) {
            if(request=="conquest_resume") {
                if(!ready(prompt.Id)) return;
                Click_Menu_Control(prompt.Id,"IDC_DIALOG_BOX_BUTTON_RIGHT");
            }
        } else if(action==16) {
            if(!ready(pause.Dialog)) return;
            Require_Menu(activity.Game_Options && pause.Audio_Paused,"Pause lost on return from settings");
            if(!deleting && !pause_enhancements) verify(live);
            before=frame;
            Click_Menu_Control(pause.Dialog,"IDC_GAME_OPTIONS_RESUME");
        } else {
            if(activity.Game_Options || engine::ui::Has_Dialogs(gui) || !Current().Input_Enabled ||
               frame<=before+5) return;
            Require_Menu(pause.Dialog==-1 && !pause.Audio_Paused && !options.Active && keys==-1 &&
                         !prompt.Active,"Conquest still paused");
            if(!deleting && !pause_enhancements) verify(live);
            Render_Menu_Input();
            if(pause_enhancements) {
                std::fprintf(stderr,"Enhancements resumed: before=%u after=%u dialogs=0 audio_paused=0\n",before,frame);
                PostMessageA(Current().Window,WM_CLOSE,0,0);
            } else if(deleting) std::fprintf(stderr,"Delete resumed: before=%u after=%u\n",before,frame);
            else std::fprintf(stderr,"Conquest resumed: before=%u after=%u WASD=1 dialogs=0 audio_paused=0\n",before,frame);
            std::fprintf(stderr,"Menu input complete: %s galaxy rendered\n",request.c_str());
            std::fflush(stderr);
            step=Step::Done;
            return;
        }
        std::fprintf(stderr,"Conquest pause step=%d frame=%u\n",action,frame);
        std::fflush(stderr);
        ++action;
        return;
    }
    case Step::Back:
        Require_Menu(single.Active && visible(single.Dialog) && !engine::ui::Menu_Dialogs().Main_Campaign &&
                     campaign.Dialog == -1 && !campaign.Pending && staging.Dialog == -1 && staging.Maps.empty() &&
                     lobby.Dialog == -1 && lobby.Maps.empty(), "Campaign Cancel did not restore Single Player");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Cancel rendered Single Player\n");
        Click_Menu_Control(single.Dialog, "IDC_BACK_BUTTON_MAIN");
        step = Step::Return;
        return;
    case Step::Credits:
        Require_Menu(main() && !single.Active && single.Dialog == -1, "Expected main menu before Credits");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: main before Credits\n");
        Click_Menu_Control(engine::ui::Main_Menu_Dialog_Id(), "IDC_MENU_CREDITS");
        step = Step::Escape;
        return;
    case Step::Escape: {
        const auto* movie = engine::video::Field<engine::video::Playback_State, 0x140b30688>();
        std::fprintf(stderr, "Menu movie state: main=%d handle=%d font=%d lines=%llu callback=%d\n",
                     main(), !!movie->Handle, !!movie->Credits_Raster, movie->Subtitles.Size,
                     movie->Completion == &leaf::Show_Main_Menu_AAY);
        Require_Menu(!main() && movie->Handle && movie->Credits_Raster && movie->Subtitles.Size &&
                     movie->Completion == &leaf::Show_Main_Menu_AAY, "Credits playback did not open");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input verified: Credits rendered\n");
        std::fflush(stderr);
        SendMessageA(Current().Window, WM_KEYDOWN, VK_ESCAPE, 1);
        SendMessageA(Current().Window, WM_KEYUP, VK_ESCAPE, 0xc0000001);
        step = Step::Return;
        return;
    }
    case Step::Return:
        if(!ready(engine::ui::Main_Menu_Dialog_Id())) return;
        if (request == "gameplay") {
            auto expected = before_gameplay;
            expected[3] = 1;
            Require_Menu(!engine::ui::Main_Options().Active && !engine::ui::Gameplay_Options().Active &&
                         Check_Gameplay_Profile("return") == expected, "Lost accepted Gameplay profile");
        }
        Require_Menu(main() && !single.Active && single.Dialog == -1 && !Current().Quit &&
                     tutorial.Dialog == -1 && tutorial.Maps.empty() && !engine::ui::Deferred_Dialog().Active &&
                     !engine::saves::Load_Dialog().Active && engine::ui::Multiplayer_Dialog_Id() == -1 &&
                     (request != "credits" || !*engine::video::Field<void*, 0x140b30690>()),
                     "Menu input did not return to main menu");
        Render_Menu_Input();
        std::fprintf(stderr, "Menu input complete: %s returned to main menu\n", request.c_str());
        if (enhancements_test) PostMessageA(Current().Window,WM_CLOSE,0,0);
        std::fflush(stderr);
        step = Step::Done;
        return;
    case Step::Done: return;
    }
}
}
