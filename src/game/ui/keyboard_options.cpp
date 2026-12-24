#include "game/application/development_session.hpp"
#include <array>
#include <fstream>
#include "keyboard_options.hpp"
#include "dialog_storage.hpp"
#include "deferred_dialog.hpp"
#include "gui_manager_runtime.hpp"
#include "named_control.hpp"
#include "game/localization/database.hpp"
#include "game/profile/player_profile.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include <string_view>
#include <utility>

namespace engine::ui {
namespace {
// FoC profile order, independent of the order in the dialog resources.
// Only rows 0..122 are editable. The remaining 30 are control group chords.
struct Action { const char* control; const char* label; };
constexpr Action actions[] = {
    {"IDC_EDIT_GROUP_1_SELECT", "TEXT_GROUP_1_SELECT"},
    {"IDC_EDIT_GROUP_2_SELECT", "TEXT_GROUP_2_SELECT"},
    {"IDC_EDIT_GROUP_3_SELECT", "TEXT_GROUP_3_SELECT"},
    {"IDC_EDIT_GROUP_4_SELECT", "TEXT_GROUP_4_SELECT"},
    {"IDC_EDIT_GROUP_5_SELECT", "TEXT_GROUP_5_SELECT"},
    {"IDC_EDIT_GROUP_6_SELECT", "TEXT_GROUP_6_SELECT"},
    {"IDC_EDIT_GROUP_7_SELECT", "TEXT_GROUP_7_SELECT"},
    {"IDC_EDIT_GROUP_8_SELECT", "TEXT_GROUP_8_SELECT"},
    {"IDC_EDIT_GROUP_9_SELECT", "TEXT_GROUP_9_SELECT"},
    {"IDC_EDIT_GROUP_0_SELECT", "TEXT_GROUP_0_SELECT"},
    {"IDC_EDIT_SELECT_ALL", "TEXT_SELECT_ALL"},
    {"IDC_EDIT_SELECT_LIKE", "TEXT_SELECT_LIKE"},
    {"IDC_EDIT_NEXT_UNIT", "TEXT_NEXT_UNIT"},
    {"IDC_EDIT_PREV_UNIT", "TEXT_PREV_UNIT"},
    {"IDC_EDIT_GUARD", "TEXT_GUARD"},
    {"IDC_EDIT_ATTACK", "TEXT_ATTACK"},
    {"IDC_EDIT_STOP", "TEXT_STOP"},
    {"IDC_EDIT_MOVE", "TEXT_MOVE"},
    {"IDC_EDIT_WAYPOINT", "TEXT_WAYPOINT"},
    {"IDC_EDIT_RETREAT", "TEXT_RETREAT"},
    {"IDC_EDIT_REINFORCE", "TEXT_REINFORCE"},
    {"IDC_EDIT_PLACE_BEACON", "TEXT_PLACE_BEACON"},
    {"IDC_EDIT_SUPER_WEAPON", "TEXT_SUPER_WEAPON"},
    {"IDC_EDIT_ATTACK_MOVE", "TEXT_ATTACK_MOVE"},
    {"IDC_EDIT_DEPLOY", "TEXT_TOOLTIP_ABILITY_DEPLOY_NAME"},
    {"IDC_EDIT_SPREAD_OUT", "TEXT_TOOLTIP_ABILITY_SPREAD_OUT_NAME"},
    {"IDC_EDIT_JET_PACK", "TEXT_TOOLTIP_ABILITY_JET_PACK_NAME"},
    {"IDC_EDIT_THERMAL_DETONATOR", "TEXT_TOOLTIP_ABILITY_STICKY_BOMB_NAME"},
    {"IDC_EDIT_THERMAL_DETONATOR_DROP", "TEXT_TOOLTIP_ABILITY_UNTARGETED_STICKY_BOMB_NAME"},
    {"IDC_EDIT_ROCKET_ATTACK", "TEXT_TOOLTIP_ABILITY_ROCKET_ATTACK_NAME"},
    {"IDC_EDIT_CABLE_ATTACK", "TEXT_TOOLTIP_ABILITY_CABLE_ATTACK_NAME"},
    {"IDC_EDIT_SENSOR_PING", "TEXT_TOOLTIP_ABILITY_FOW_REVEAL_PING_NAME"},
    {"IDC_EDIT_BOOST_WEAPON_POWER", "TEXT_TOOLTIP_ABILITY_POWER_TO_WEAPONS_NAME"},
    {"IDC_EDIT_SELF_DESTRUCT", "TEXT_TOOLTIP_ABILITY_SELF_DESTRUCT_NAME"},
    {"IDC_EDIT_DEPLOY_STORMTROOPERS", "TEXT_TOOLTIP_ABILITY_DEPLOY_TROOPERS_NAME"},
    {"IDC_EDIT_MAXIMUM_FIREPOWER", "TEXT_TOOLTIP_ABILITY_MAXIMUM_FIREPOWER_NAME"},
    {"IDC_EDIT_SPRINT", "TEXT_TOOLTIP_ABILITY_SPRINT_NAME"},
    {"IDC_EDIT_SYSTEM_CONTROL", "TEXT_TOOLTIP_SYSTEM_CONTROL"},
    {"IDC_EDIT_REMOTE_EXPLOSIVE", "TEXT_TOOLTIP_ABILITY_PLACE_REMOTE_BOMB_NAME"},
    {"IDC_EDIT_DETONATE_REMOTE", "TEXT_TOOLTIP_ABILITY_DETONATE_REMOTE_BOMB_NAME"},
    {"IDC_EDIT_MAGNEPULSE_SHOT", "TEXT_TOOLTIP_ABILITY_FIRE_LOBBING_SUPERWEAPON_NAME"},
    {"IDC_EDIT_LASER_DEFENSE", "TEXT_TOOLTIP_ABILITY_LASER_DEFENSE_NAME"},
    {"IDC_EDIT_STIM_PACK", "TEXT_TOOLTIP_ABILITY_STIM_PACK_NAME"},
    {"IDC_EDIT_SWAP_WEAPONS", "TEXT_TOOLTIP_ABILITY_SWAP_WEAPONS_NAME"},
    {"IDC_EDIT_MINOR_LIFE_DRAIN", "TEXT_TOOLTIP_ABILITY_MINOR_DRAIN_LIFE_NAME"},
    {"IDC_EDIT_PROXIMITY_MINES", "TEXT_TOOLTIP_ABILITY_PROXIMITY_MINES_NAME"},
    {"IDC_EDIT_DEFEND", "TEXT_TOOLTIP_ABILITY_DEFEND_NAME"},
    {"IDC_EDIT_TRACTOR_BEAM", "TEXT_TOOLTIP_ABILITY_TRACTOR_BEAM_NAME"},
    {"IDC_EDIT_GRAVITY_WELL", "TEXT_TOOLTIP_ABILITY_INTERDICT_NAME"},
    {"IDC_EDIT_BARRAGE_AREA", "TEXT_TOOLTIP_ABILITY_BARRAGE_NAME"},
    {"IDC_EDIT_HUNT_ENEMIES", "TEXT_TOOLTIP_ABILITY_HUNT_NAME"},
    {"IDC_EDIT_BOOST_ENGINE_POWER", "TEXT_TOOLTIP_ABILITY_TURBO_NAME"},
    {"IDC_EDIT_LURE_FIGHTERS", "TEXT_TOOLTIP_ABILITY_LURE_NAME"},
    {"IDC_EDIT_MISSILE_JAMMING_FIELD", "TEXT_TOOLTIP_ABILITY_MISSILE_SHIELD_NAME"},
    {"IDC_EDIT_LOCK_WINGS", "TEXT_TOOLTIP_ABILITY_SPOLIER_LOCK_NAME"},
    {"IDC_EDIT_ION_CANON_SHOT", "TEXT_TOOLTIP_ABILITY_ION_CANON_SHOT_NAME"},
    {"IDC_EDIT_DESTROY_PLANET", "TEXT_TOOLTIP_ABILITY_DESTROY_PLANET_NAME"},
    {"IDC_EDIT_SENSOR_JAMMING", "TEXT_TOOLTIP_ABILITY_SENSOR_JAMMING_NAME"},
    {"IDC_EDIT_STEALTH", "TEXT_TOOLTIP_ABILITY_STEALTH_NAME"},
    {"IDC_EDIT_LEECH_SHIELDS", "TEXT_TOOLTIP_ABILITY_LEECH_SHIELDS_NAME"},
    {"IDC_EDIT_BUZZ_DROIDS", "TEXT_TOOLTIP_ABILITY_BUZZ_DROIDS_NAME"},
    {"IDC_EDIT_SUPER_LASER", "TEXT_TOOLTIP_ABILITY_SUPER_LASER_NAME"},
    {"IDC_EDIT_CLUSTER_BOMB", "TEXT_TOOLTIP_ABILITY_CLUSTER_BOMB_NAME"},
    {"IDC_EDIT_SPACE_LASER_DEFENSE", "TEXT_TOOLTIP_ABILITY_SPACE_LASER_DEFENSE_NAME"},
    {"IDC_EDIT_SPACE_SELF_DESTRUCT", "TEXT_TOOLTIP_ABILITY_SPACE_SELF_DESTRUCT_NAME"},
    {"IDC_EDIT_FULL_SALVO", "TEXT_TOOLTIP_ABILITY_FULL_SALVO_NAME"},
    {"IDC_EDIT_DEPLOY_SQUADRON", "TEXT_TOOLTIP_ABILITY_DEPLOY_SQUAD_NAME"},
    {"IDC_EDIT_DROID_ADVISOR", "TEXT_GAME_DROID_ADVISOR_KEYBOARD"},
    {"IDC_EDIT_INITIATE_CHAT", "TEXT_INITIATE_CHAT"},
    {"IDC_EDIT_SCROLL_UP", "TEXT_SCROLL_UP"},
    {"IDC_EDIT_SCROLL_DOWN", "TEXT_SCROLL_DOWN"},
    {"IDC_EDIT_SCROLL_LEFT", "TEXT_SCROLL_LEFT"},
    {"IDC_EDIT_SCROLL_RIGHT", "TEXT_SCROLL_RIGHT"},
    {"IDC_EDIT_CAMERA_RESET", "TEXT_CAMERA_RESET"},
    {"IDC_EDIT_CAMERA_CENTER", "TEXT_CAMERA_CENTER"},
    {"IDC_EDIT_CAMERA_HOME", "TEXT_CAMERA_HOME"},
    {"IDC_EDIT_TACTICAL_OVERVIEW", "TEXT_TACTICAL_OVERVIEW"},
    {"IDC_EDIT_TETHER_CAMERA", "TEXT_CAMERA_TETHER"},
    {"IDC_EDIT_BATTLE_CAM", "TEXT_MOVIE_MODE"},
    {"IDC_EDIT_CINEMATIC_PREVIEW", "TEXT_CINEMATIC_VIEW"},
    {"IDC_EDIT_SCREEN_SHOT", "TEXT_SCREEN_SHOT"},
    {"IDC_EDIT_QUICK_SAVE", "TEXT_QUICK_SAVE"},
    {"IDC_EDIT_QUICK_LOAD", "TEXT_QUICK_LOAD"},
    {"IDC_EDIT_MISSION_HOLOCRON", "TEXT_MISSION_HOLOCRON"},
    {"IDC_EDIT_TAUNT_ONE", "TEXT_TAUNT_ONE"},
    {"IDC_EDIT_TAUNT_TWO", "TEXT_TAUNT_TWO"},
    {"IDC_EDIT_TAUNT_THREE", "TEXT_TAUNT_THREE"},
    {"IDC_EDIT_GIVE_CREDITS", "TEXT_GIVE_CREDITS"},
    {"IDC_EDIT_TOGGLE_INTERFACE", "TEXT_TOGGLE_INTERFACE"},
    {"IDC_EDIT_TOGGLE_PLAYER_LIST", "TEXT_TOGGLE_PLAYER_LIST"},
    {"IDC_EDIT_LUCKY_SHOT", "TEXT_TOOLTIP_ABILITY_LUCKY_SHOT_NAME"},
    {"IDC_EDIT_CALL_WINGMEN", "TEXT_TOOLTIP_ABILITY_REPLENISH_WINGMEN_NAME"},
    {"IDC_EDIT_FORCE_CRUSH", "TEXT_TOOLTIP_ABILITY_FORCE_TELEKINESIS_NAME"},
    {"IDC_EDIT_FORCE_PUSH", "TEXT_TOOLTIP_ABILITY_FORCE_WHIRLWIND_NAME"},
    {"IDC_EDIT_FORCE_LIGHTNING", "TEXT_TOOLTIP_ABILITY_FORCE_LIGHTNING_NAME"},
    {"IDC_EDIT_FORCE_CORRUPT", "TEXT_TOOLTIP_ABILITY_AREA_EFFECT_CONVERT_NAME"},
    {"IDC_EDIT_FORCE_PROTECT", "TEXT_TOOLTIP_ABILITY_TARGETED_INVULNERABILITY_NAME"},
    {"IDC_EDIT_CAPTURE_VEHICLE", "TEXT_TOOLTIP_ABILITY_CAPTURE_VEHICLE_NAME"},
    {"IDC_EDIT_EJECT_VEHICLE_THIEF", "TEXT_TOOLTIP_ABILITY_EJECT_VEHICLE_THIEF_NAME"},
    {"IDC_EDIT_PROTON_BEAM", "TEXT_TOOLTIP_ABILITY_ENERGY_WEAPON_NAME"},
    {"IDC_EDIT_SEISMIC_CHARGE", "TEXT_TOOLTIP_ABILITY_HARMONIC_BOMB_NAME"},
    {"IDC_EDIT_WEAKEN", "TEXT_TOOLTIP_ABILITY_WEAKEN_ENEMY_NAME"},
    {"IDC_EDIT_INVULNERABILITY", "TEXT_TOOLTIP_ABILITY_INVULNERABILITY_NAME"},
    {"IDC_EDIT_AOE_STUN", "TEXT_TOOLTIP_ABILITY_AREA_EFFECT_STUN_NAME"},
    {"IDC_EDIT_COMMAND_TURRET", "TEXT_TOOLTIP_ABILITY_TARGETED_HACK_NAME"},
    {"IDC_EDIT_REPAIR_VEHICLE", "TEXT_TOOLTIP_ABILITY_TARGETED_REPAIR_NAME"},
    {"IDC_EDIT_FLAME_THROWER", "TEXT_TOOLTIP_ABILITY_FLAME_THROWER_NAME"},
    {"IDC_EDIT_REDIRECT_FIREPOWER", "TEXT_TOOLTIP_ABILITY_HOME_ONE_NAME"},
    {"IDC_EDIT_LIGHTSABER_THROW", "TEXT_TOOLTIP_ABILITY_SABER_THROW_NAME"},
    {"IDC_EDIT_HERO_CLOAK", "TEXT_TOOLTIP_ABILITY_FORCE_CLOAK_NAME"},
    {"IDC_EDIT_FORCE_CONFUSE", "TEXT_TOOLTIP_ABILITY_FORCE_CONFUSE_NAME"},
    {"IDC_EDIT_FORCE_SIGHT", "TEXT_TOOLTIP_ABILITY_FORCE_SIGHT_NAME"},
    {"IDC_EDIT_BERSERKER", "TEXT_TOOLTIP_ABILITY_BERSERKER_NAME"},
    {"IDC_EDIT_CONTAMINATE", "TEXT_TOOLTIP_ABILITY_RADIOACTIVE_CONTAMINATE_NAME"},
    {"IDC_EDIT_INFECTION", "TEXT_TOOLTIP_ABILITY_INFECTION_NAME"},
    {"IDC_EDIT_DRAIN_LIFE", "TEXT_TOOLTIP_ABILITY_DRAIN_LIFE_NAME"},
    {"IDC_EDIT_SUMMON_RANCOR", "TEXT_TOOLTIP_ABILITY_SUMMON_NAME"},
    {"IDC_EDIT_BLAST", "TEXT_TOOLTIP_ABILITY_BLAST_NAME"},
    {"IDC_EDIT_SHIELD_FLARE", "TEXT_TOOLTIP_ABILITY_SHIELD_FLARE_NAME"},
    {"IDC_EDIT_SONIC_STUN", "TEXT_TOOLTIP_ABILITY_STUN_NAME"},
    {"IDC_EDIT_BRIBE", "TEXT_TOOLTIP_ABILITY_TACTICAL_BRIBE_NAME"},
    {"IDC_EDIT_ASSAULT", "TEXT_TOOLTIP_ABILITY_FULL_SALVO_NAME"},
    {"IDC_EDIT_SENSOR_JAM", "TEXT_TOOLTIP_ABILITY_SENSOR_JAMMING_NAME"},
};
static_assert(std::size(actions) + 30 == profile_keys::kBindingCount);
struct Page { const char* dialog; const char* tab; int first, end; };
constexpr Page pages[] = {
    {"IDD_KEYBOARD_OPTIONS_DIALOG",   "IDC_KEYBOARD_OPTIONS_1", 0,24},
    {"IDD_KEYBOARD_OPTIONS_DIALOG_2", "IDC_KEYBOARD_OPTIONS_2",24,46},
    {"IDD_KEYBOARD_OPTIONS_DIALOG_3", "IDC_KEYBOARD_OPTIONS_3",46,67},
    {"IDD_KEYBOARD_OPTIONS_DIALOG_4", "IDC_KEYBOARD_OPTIONS_4",67,90},
    {"IDD_KEYBOARD_OPTIONS_DIALOG_5", "IDC_KEYBOARD_OPTIONS_5",90,123}
};
struct KeyboardEvent {
    std::uint32_t kind, padding;
    game_stl::String name;
    std::uint8_t checked;
    std::uint32_t key, unused, modifier;
};
static_assert(offsetof(KeyboardEvent,key)==0x2c && offsetof(KeyboardEvent,modifier)==0x34);

struct KeyboardState {
    int id=-1;
    const Page* page=nullptr;
    int pending=-1;
    KeySetting chord{};
};
KeyboardState state;
auto* Draft() { return player_profile::Global().KeySettingsCopy.Storage(); }
auto* Applied() { return player_profile::Global().KeySettings.Storage(); }

// Only the private launcher may stage bindings. Keep the original FoC
// registry and other development sessions out of the import/export path.
using BindingRows=std::array<KeySetting,profile_keys::kBindingCount>;
void ExportBindings() {
    const auto& session=engine::development::Current();
    if(!session.Enabled || session.Installed) return;
    std::ofstream out(session.Root/"accepted-keys.bin",std::ios::binary);
    out.write(reinterpret_cast<const char*>(Applied()->Vector),sizeof(BindingRows));
    out.close();
    if(!out) std::fputs("Could not export accepted preview bindings\n",stderr);
}

struct WideText {
    game_stl::WString value{};
    WideText() { value.Capacity=7; }
    ~WideText() { game_stl::Tidy(&value); }
    WideText(const WideText&)=delete;
};
void Refresh() {
    auto* gui=Primary_GUI_Manager();
    for(int i=state.page->first;i<state.page->end;++i) {
        const std::string name(actions[i].control);
        WideText text;
        leaf::Dispatch_Gadget_Flag28_BS(gui,state.id,&name,1,1,1);
        leaf::Format_Key_Binding_AAS(&Draft()->Vector[i],&text.value);
        leaf::Set_Named_Control_Text_UC(gui,state.id,&name,&text.value);
    }
    const std::string apply("IDC_APPLY");
    if(profile_keys::Prefix_Equal(Draft(),Applied()))
        leaf::Invoke_Named_Control_Slot12_RD(gui,state.id,&apply);
    else leaf::Named_Control_Slot11_RA(gui,state.id,&apply);
}
void Close() {
    const int id=state.id;
    state={};
    if(id>=0) leaf::Disable_Entry_By_Id_BP(Primary_GUI_Manager(),id,1);
}
void OnEvent(void*);
void OpenPage(const Page& page) {
    auto* gui=Primary_GUI_Manager();
    const std::string dialog(page.dialog), close("IDC_DIALOG_CLOSE_BUTTON"), selected(page.tab);
    state.page=&page;
    state.id=static_cast<int>(leaf::Create_Named_Dialog_UZ(gui,&dialog,reinterpret_cast<void*>(&OnEvent),0,1,1.f,0));
    if(state.id<0) {
        state={};
        leaf::Initialize_Options_Dialog_VB();
        return;
    }
    leaf::Set_Gadget_Visible_NY(gui,state.id,&close,0);
    for(const auto& item:pages) {
        const std::string tab(item.tab);
        Set_Named_Listbox_Visible_Count(gui,state.id,&tab,1);
    }
    leaf::Dispatch_Gadget_Flag21_BS(gui,state.id,&selected,1);
    Refresh();
}
std::wstring Localized(const char* token) {
    const auto* text=static_cast<const game_stl::WString*>(
        leaf::Find_Localized_Text_UP(localization::Master_As<void>(),token));
    return {text->c_str(),text->Size};
}
std::uintptr_t Confirm(std::uint32_t result) {
    const int row=std::exchange(state.pending,-1);
    if(!state.page || row<0) return 0;
    if(result==3) profile_keys::Set_Unique_Pair(Draft(),row,&state.chord);
    OpenPage(*state.page);
    return 0;
}
void Bind(int row, KeySetting chord) {
    if(chord.Keycode==0 || chord.Keycode>255 || chord.Modifier>3) return;
    WideText key;
    if(!leaf::Format_Key_Binding_AAS(&chord,&key.value)) return;
    int conflict=profile_keys::Find_Conflict(Draft(),row,&chord);
    if(conflict<0) {
        profile_keys::Set_Unique_Pair(Draft(),row,&chord);
        Refresh();
        return;
    }
    if(conflict>=123) conflict=(conflict-123)%10;
    std::wstring message=Localized("TEXT_KEYBIND_WARNING_0")+L"  "+Localized("TEXT_KEYBIND_WARNING_1");
    auto replace=[&](const wchar_t* marker,const std::wstring& value) {
        for(size_t pos=0;(pos=message.find(marker,pos))!=std::wstring::npos;pos+=value.size())
            message.replace(pos,3,value);
    };
    replace(L"##0",key.value.c_str());
    replace(L"##1",Localized(actions[conflict].label));
    replace(L"##2",Localized(actions[row].label));
    WideText body;
    leaf::Assign_Wide_Text_TC(&body.value,message.c_str(),message.size());
    // Caption and button tokens are passed to Find_Or_Add_Wide_Text_UU.
    const std::wstring title(L"TEXT_KEYBOARD_OPTIONS"), cancel(L"TEXT_BUTTON_CANCEL"), ok(L"TEXT_BUTTON_OK"), blank;
    if(Deferred_Dialog().Active) return;
    state.pending=row;
    state.chord=chord;
    leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(&Confirm),&title,&cancel,&blank,&ok,
                             &body.value,nullptr,nullptr,nullptr,0);
    // Edit controls have their own draw layer. Retire the underlying dialog
    // while the warning is visible, retaining the page and the uncommitted keys.
    if(Deferred_Dialog().Active)
        leaf::Disable_Entry_By_Id_BP(Primary_GUI_Manager(),std::exchange(state.id,-1),1);
    else state.pending=-1;
}
void OnEvent(void* raw) {
    auto* gui=Primary_GUI_Manager();
    if(state.id<0 || !leaf::Back_Entry_Has_Id(gui,state.id)) return;
    const auto& event=*static_cast<const KeyboardEvent*>(raw);
    const auto& page=*state.page;
    if(event.kind==0) {
        for(int i=page.first;i<page.end;++i) {
            const std::string control(actions[i].control);
            if(leaf::Find_Gadget_Flag_KJ(gui,state.id,&control)) {
                leaf::Select_Named_Gadget_PC(gui,state.id,&control,0);
                Refresh();
                return;
            }
        }
        Close();
        leaf::Initialize_Options_Dialog_VB();
        return;
    }
    if(event.kind!=1 && event.kind!=2 && event.kind!=14) return;
    const std::string_view name(event.name.c_str(),event.name.Size);
    if(event.kind==1) {
        if(name=="IDC_OK") {
            Close();
            leaf::Initialize_Options_Dialog_VB();
        } else if(name=="IDC_RESTORE_DEFAULTS") {
            profile_keys::Initialize_Defaults(Draft());
            Refresh();
        } else if(name=="IDC_APPLY") {
            profile_keys::Copy_Assign(Applied(),Draft());
            player_profile::Global().PlayerProfileClass::Save();
            ExportBindings();
            Refresh();
        }
    } else if(event.kind==2 && event.checked) {
        for(const auto& next:pages) if(&next!=&page && name==next.tab) {
            Close();
            OpenPage(next);
            return;
        }
    } else if(event.kind==14) {
        for(int i=page.first;i<page.end;++i) if(name==actions[i].control) {
            Bind(i,{event.key,event.modifier});
            return;
        }
    }
}
}
void Restore_Preview_Bindings() {
    const auto& session=engine::development::Current();
    if(!session.Enabled || session.Installed) return;
    std::ifstream in(session.Root/"initial-keys.bin",std::ios::binary);
    if(!in) return;
    BindingRows rows{};
    if(!in.read(reinterpret_cast<char*>(rows.data()),sizeof(rows)) || in.peek()!=EOF) return;
    for(const auto& row:rows)
        if((row.Keycode>255 && row.Keycode!=0xffffffffu) || row.Modifier>3) return;
    std::copy(rows.begin(),rows.end(),Applied()->Vector);
    profile_keys::Copy_Assign(Draft(),Applied());
    player_profile::Global().PlayerProfileClass::Save();
    std::fputs("Preview keyboard profile restored\n",stderr);
}
int Keyboard_Options_Id() noexcept { return state.id; }
void Open_Keyboard_Options() {
    profile_keys::Copy_Assign(Draft(),Applied());
    OpenPage(pages[0]);
}
}
