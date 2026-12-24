#include "game/ui/dialog_storage.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/profile/player_profile.hpp"
// Original names unknown; ModelAnimType conversion table factory.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xh/leaf_api_xh.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace leaf {
void* Create_Model_Animation_Conversion_XH() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Model_Animation);}
REIMPL_REPLACE(0x140279010,leaf::Create_Model_Animation_Conversion_XH);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/ui/gameplay_options.hpp"
#include <bit>
#include <string>

namespace {
struct Gameplay_Check_XH {
    const char* Name;
    bool PlayerProfileClass::* Field;
    bool Default;
};
constexpr Gameplay_Check_XH Checks_XH[] = {
    {"IDC_ALTERNATE_MOUSE_CONTROLS", &PlayerProfileClass::AlternateMouseControl, false},
    {"IDC_AUTORESOLVE", &PlayerProfileClass::AutoResolve, false},
    {"IDC_ABSOLUTE_SCROLLING", &PlayerProfileClass::AbsoluteScroll, true},
    {"IDC_DELAY_TOOLTIPS", &PlayerProfileClass::TooltipDelayed, false},
    {"IDC_RIGHT_BUTTON_SCROLL", &PlayerProfileClass::RMBScroll, false},
    {"IDC_BOTH_MOUSE_BUTTONS_ROTATE", &PlayerProfileClass::BothButtonsRotate, false},
    {"IDC_SIMPLIFIED_FACTION_COLORS", &PlayerProfileClass::RedGreenFactionColors, false},
    {"IDC_ABILITIES_DEFAULT_TO_AUTOFIRE", &PlayerProfileClass::AbilitiesDefaultToAutofire, true},
};
constexpr const char* Difficulties_XH[] = {"IDC_RADIO_EASY","IDC_RADIO_MEDIUM","IDC_RADIO_HARD"};

void Set_Options_Values_XH(bool defaults) {
    auto* gui = engine::ui::Primary_GUI_Field<void,0>();
    const auto& state = engine::ui::Gameplay_Options();
    const auto& profile = player_profile::Global();
    for (const auto& box : Checks_XH) {
        const std::string name(box.Name);
        engine::ui::Set_Named_Checkbox_State(gui, state.Id, &name, defaults ? box.Default : profile.*box.Field);
    }
    leaf::Set_Tactical_Speed_Slider_CW(defaults ? 2 : -1);
    leaf::Set_Strategic_Speed_Slider_CW(defaults ? 2 : -1);
    leaf::Set_Scroll_Speed_Slider_CW(defaults ? 1.0f : std::bit_cast<float>(profile.ScrollSpeed));
    if (state.Difficulty_Visible) {
        const int value = defaults ? 1 : *engine::modes::Manager_Field<std::int32_t,0xb8>();
        const int selected = value == 0 || value == 2 ? value : 1;
        for (int i = 0; i < 3; ++i) {
            const std::string name(Difficulties_XH[i]);
            leaf::Dispatch_Gadget_Flag21_BS(gui, state.Id, &name, i == selected);
        }
    }
}

void Init_Gameplay_Controls_XH() {
    auto* gui = engine::ui::Primary_GUI_Field<void,0>();
    auto& state = engine::ui::Gameplay_Options();
    const std::string close("IDC_DIALOG_CLOSE_BUTTON");
    leaf::Set_Gadget_Visible_NY(gui, state.Id, &close, 0);
    const std::string tactical("IDC_GAME_SPEED_SLIDER"), strategic("IDC_STRATEGIC_GAME_SPEED_SLIDER"),
                      scroll("IDC_SCROLL_SPEED_SLIDER");
    engine::ui::Set_Named_Slider_Steps(gui, state.Id, &tactical, 5.0f);
    engine::ui::Set_Named_Slider_Steps(gui, state.Id, &strategic, 5.0f);
    engine::ui::Set_Named_Slider_Steps(gui, state.Id, &scroll, 10.0f);

    // Difficulty belongs to an active, non-linked galactic campaign.
    struct Mode { std::uint8_t Pad[0xc]; std::int32_t Type; };
    const auto* mode = *engine::modes::Manager_Field<Mode*,0x38>();
    state.Difficulty_Visible = mode && mode->Type == 0 &&
        !*engine::modes::Manager_Field<std::uint8_t,0x1e4>() &&
        !leaf_f::Has_Kind3_Pointer_Not_Kind1(engine::modes::Manager_Field<leaf_f::KindOwner,0>());
    for (const char* label : Difficulties_XH) {
        const std::string name(label);
        if (state.Difficulty_Visible) {
            engine::ui::Set_Named_Listbox_Visible_Count(gui, state.Id, &name, 0);
            leaf::Named_Control_Slot11_RA(gui, state.Id, &name);
        } else {
            leaf::Invoke_Named_Control_Slot12_RD(gui, state.Id, &name);
        }
        leaf::Set_Gadget_Visible_NY(gui, state.Id, &name, state.Difficulty_Visible);
    }
    for (const char* label : {"IDC_RADIO_BLANK1","IDC_RADIO_BLANK2","IDC_RADIO_BLANK3","IDC_RADIO_BLANK"}) {
        const std::string name(label);
        if (engine::ui::Find_Named_Control(gui, state.Id, &name))
            leaf::Set_Gadget_Visible_NY(gui, state.Id, &name, state.Difficulty_Visible);
    }
    Set_Options_Values_XH(false);
    leaf::Update_Speed_Sliders_RJ();
}
}

namespace engine::ui {
void Set_Gameplay_Defaults() { Set_Options_Values_XH(true); }

void Read_Gameplay_Checkboxes() {
    auto* gui = Primary_GUI_Field<void,0>();
    const auto id = Gameplay_Options().Id;
    auto& profile = player_profile::Global();
    for (const auto& box : Checks_XH) {
        const std::string name(box.Name);
        if (Find_Named_Control(gui, id, &name))
            profile.*box.Field = Named_Checkbox_State(gui, id, &name) != 0;
    }
}

int Selected_Gameplay_Difficulty() {
    const auto& state = Gameplay_Options();
    if (!state.Difficulty_Visible) return -1;
    for (int i = 0; i < 3; ++i) {
        const std::string name(Difficulties_XH[i]);
        if (Named_Checkbox_State(Primary_GUI_Field<void,0>(), state.Id, &name)) return i;
    }
    return -1;
}

void Close_Gameplay_Options() {
    auto& state = Gameplay_Options();
    if (!state.Active) return;
    const auto id = state.Id;
    state.Id = -1;
    state.Active = false;
    state.Difficulty_Visible = false;
    leaf::Disable_Entry_By_Id_BP(Primary_GUI_Field<void,0>(), id, 1);
}

void Reset_Gameplay_Speed_History() { Gameplay_Options().Speed = {}; }
}

namespace leaf {
void Open_Gameplay_Options_XH() {
    auto* gui = engine::ui::Primary_GUI_Field<void,0>();
    auto& state = engine::ui::Gameplay_Options();
    if (state.Active && engine::ui::Find_Visible_Dialog_By_Id(gui, state.Id)) return;
    const std::string name("IDD_GAMEPLAY_OPTIONS_DIALOG");
    state.Id = engine::ui::Create_Named_Dialog_Signed(gui, &name,
        reinterpret_cast<void*>(&Handle_Game_Options_XR), 0, 1, 1.0f, 1);
    state.Active = state.Id >= 0;
    if (!state.Active) {
        Initialize_Options_Dialog_VB();
        return;
    }
    Init_Gameplay_Controls_XH();
}
REIMPL_REPLACE(0x14009f320,leaf::Open_Gameplay_Options_XH);
}
