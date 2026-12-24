#include "game/application/space_restore_trace.hpp"
#include "game/text/line_wrap.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/credit_queues.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/menu_state.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/render/weather_system.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/simulation/random_state.hpp"
#include <cstdio>
#include "game/foundation/type_directory.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/action_settings.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/net/primary_network.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using String_ABB = game_stl::String;
// StoryEventClass derived records, evidenced by 0x140453e20..0x140455cd5.
struct Story_Lists_ABB {
    std::uint8_t Prefix[0x360];
    game_stl::Vector<String_ABB> Names;
    game_stl::Vector<String_ABB> Context_Names;
    std::int32_t* Remaining;
    std::uint8_t Gap[0x28];
    std::uint32_t Faction_Mode;
};
static_assert(offsetof(Story_Lists_ABB, Names) == 0x360);
static_assert(offsetof(Story_Lists_ABB, Context_Names) == 0x378);
static_assert(offsetof(Story_Lists_ABB, Remaining) == 0x390);
static_assert(offsetof(Story_Lists_ABB, Faction_Mode) == 0x3c0);
struct Named_Type_ABB { std::uint8_t Prefix[0xf8]; String_ABB Name; };
static_assert(offsetof(Named_Type_ABB, Name) == 0xf8);
struct Typed_Object_ABB { std::uint8_t Prefix[0x298]; Named_Type_ABB* Type; };
static_assert(offsetof(Typed_Object_ABB, Type) == 0x298);
struct Compare_Event_ABB { std::uint8_t Prefix[0x360]; std::int32_t Threshold; std::uint32_t Comparison; };
static_assert(offsetof(Compare_Event_ABB, Threshold) == 0x360);
static_assert(offsetof(Compare_Event_ABB, Comparison) == 0x364);
struct Variable_Event_ABB { std::uint8_t Prefix[0x360]; game_stl::Vector<String_ABB> Names; std::int32_t Threshold; std::uint32_t Comparison; };
static_assert(offsetof(Variable_Event_ABB, Names) == 0x360);
static_assert(offsetof(Variable_Event_ABB, Threshold) == 0x378);
static_assert(offsetof(Variable_Event_ABB, Comparison) == 0x37c);
struct Base_Event_ABB { std::uint8_t Prefix[0x18]; String_ABB Name; std::uint8_t Gap[0x328]; std::int32_t Kind; std::uint32_t Mode; game_stl::Vector<String_ABB> Names; std::uint32_t Faction_Mode; };
static_assert(offsetof(Base_Event_ABB, Name) == 0x18);
static_assert(offsetof(Base_Event_ABB, Kind) == 0x360);
static_assert(offsetof(Base_Event_ABB, Names) == 0x368);
static_assert(offsetof(Base_Event_ABB, Faction_Mode) == 0x380);
struct Credit_Player_ABB { std::uint8_t Prefix[0x8a0]; std::uint32_t Credits; };
static_assert(offsetof(Credit_Player_ABB, Credits) == 0x8a0);
bool Equal_ABB(const String_ABB& a, const String_ABB& b) { return a.Size == b.Size && std::memcmp(a.c_str(), b.c_str(), a.Size) == 0; }
bool Compare_ABB(std::int32_t value, std::int32_t threshold, std::uint32_t mode) {
    switch (mode) { case 0: case 1: return value > threshold; case 2: return value < threshold; case 3: return value == threshold; case 5: return value >= threshold; case 6: return value <= threshold; default: return false; }
}
}
namespace leaf {
void Benchmark_Render_Effects_Forward_ABB(double* results) { Benchmark_Render_Effects_AAU(results); }
REIMPL_REPLACE(0x14013f410, leaf::Benchmark_Render_Effects_Forward_ABB);
void Story_Compare_Value_ABB(void* object, const std::int32_t* value) {
    auto* self = static_cast<Compare_Event_ABB*>(object);
    // Table 0x14045400c: >, >, <, ==, no-op, >=, <=.
    if (value && Compare_ABB(*value, self->Threshold, self->Comparison)) Trigger_Story_Event_AAN(object, nullptr, 0);
}
REIMPL_REPLACE(0x140453f80, leaf::Story_Compare_Value_ABB);
void Story_Difficulty_ABB(void* object) {
    auto* self = static_cast<Compare_Event_ABB*>(object);
    if (*engine::modes::Manager_Field<std::int32_t,0xb8>() == self->Threshold) {
        Story_Log_Printf_NL("STORY EVENT - Difficulty level %s triggered\015\012", self->Threshold);
        Trigger_Story_Event_AAN(object, nullptr, 0);
    }
}
REIMPL_REPLACE(0x140454940, leaf::Story_Difficulty_ABB);
void Story_Variable_Comparison_ABB(void* object) {
    auto* self = static_cast<Variable_Event_ABB*>(object);
    for (std::uint32_t i = 0; i < self->Names.size(); ++i) {
        auto value = reimpl::original<std::int32_t (*)(const char*)>(0x140327d00)(self->Names.First[i].c_str());
        // Switch table 0x140454ce4 has the same comparison order as 0x14045400c.
        if (value != -99999999 && Compare_ABB(value, self->Threshold, self->Comparison)) Trigger_Story_Event_AAN(object, nullptr, 0);
    }
}
REIMPL_REPLACE(0x140454c00, leaf::Story_Variable_Comparison_ABB);
void Story_Match_Name_ABB(void* object, const void* name, void* context) {
    if (!name) return;
    auto* self = static_cast<Story_Lists_ABB*>(object);
    auto* text = static_cast<const String_ABB*>(name);
    bool found = false;
    for (std::uint32_t i = 0; i < self->Names.size(); ++i) {
        if (_stricmp(self->Names.First[i].c_str(), text->c_str()) == 0) { found = true; break; }
    }
    if (!found) return;
    if (!context) { if (self->Context_Names.size() != 0) return; }
    else {
        found = false;
        for (std::uint32_t i = 0; i < self->Context_Names.size(); ++i) {
            if (_stricmp(static_cast<Typed_Object_ABB*>(context)->Type->Name.c_str(), self->Context_Names.First[i].c_str()) == 0) { found = true; break; }
        }
        if (!found) return;
    }
    Trigger_Story_Event_AAN(object, context, 0);
}
REIMPL_REPLACE(0x140453e20, leaf::Story_Match_Name_ABB);
void Story_Count_Type_ABB(void* object, void* type, void* context) {
    if (!type) return;
    auto* self = static_cast<Story_Lists_ABB*>(object);
    auto* context_name = context ? &static_cast<Typed_Object_ABB*>(context)->Type->Name : nullptr;
    const auto count = self->Names.size();
    for (std::uint32_t i = 0; i < count; ++i) {
        if (!Equal_ABB(self->Names.First[i], static_cast<Named_Type_ABB*>(type)->Name)) continue;
        if (self->Context_Names.First == self->Context_Names.Last) {
            if (--self->Remaining[i] <= 0) Trigger_Story_Event_AAN(object, context, 0);
        } else {
            for (std::uint32_t j = 0; j < self->Context_Names.size(); ++j) {
                if (context_name && Equal_ABB(self->Context_Names.First[j], *context_name) && Faction_Selection_Mode_Matches_CC(object, context, self->Faction_Mode)) {
                    if (--self->Remaining[j] <= 0) Trigger_Story_Event_AAN(object, context, 0);
                    break;
                }
            }
        }
        return;
    }
}
REIMPL_REPLACE(0x140454780, leaf::Story_Count_Type_ABB);
void Story_Base_Destruction_ABB(void* object, void* target, const std::int32_t* kind) {
    if (!target) return;
    auto* self = static_cast<Base_Event_ABB*>(object);
    auto* type = static_cast<Typed_Object_ABB*>(target)->Type;
    const auto event_kind = *kind;
    auto trigger = [&] {
        if (Faction_Selection_Mode_Matches_CC(object, target, self->Faction_Mode) && (event_kind == self->Kind || self->Kind == 2)) {
            Story_Log_Printf_NL("STORY MODE - Base destruction event %s triggered\015\012", self->Name.c_str());
            Trigger_Story_Event_AAN(object, target, 0);
            return true;
        }
        return false;
    };
    if (self->Names.First == self->Names.Last) { trigger(); return; }
    for (std::uint32_t i = 0; i < self->Names.size(); ++i) if (Equal_ABB(self->Names.First[i], type->Name) && trigger()) return;
}
REIMPL_REPLACE(0x1404545f0, leaf::Story_Base_Destruction_ABB);
void Story_Credit_Threshold_ABB(void* object, void* target, void* player) {
    if (!target) return;
    auto* self = static_cast<Base_Event_ABB*>(object);
    auto* type = static_cast<Typed_Object_ABB*>(target)->Type;
    for (std::uint32_t i = 0; i < self->Names.size(); ++i) {
        if (!Equal_ABB(self->Names.First[i], type->Name)) continue;
        if (self->Mode <= 1 && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(player), self->Mode == 0 ? 0x5b : 0x5c, -1)) continue;
        if (static_cast<std::uint32_t>(self->Kind) <= static_cast<Credit_Player_ABB*>(player)->Credits) Trigger_Story_Event_AAN(object, target, 0);
    }
}
REIMPL_REPLACE(0x1404543b0, leaf::Story_Credit_Threshold_ABB);
}

#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include <xmmintrin.h>
namespace {
// Tactical mode fields read by 0x1403b7af0.
struct Tactical_Mode_ABB { void** Vtable; std::int32_t Index; std::uint8_t Gap[0x32c]; void* Reference; };
static_assert(offsetof(Tactical_Mode_ABB, Index) == 8);
static_assert(offsetof(Tactical_Mode_ABB, Reference) == 0x338);
// Two key-binding dialogs differ only in range, name table and live dialog id.
void Refresh_Bindings_ABB(std::int32_t first, std::int32_t last, std::uintptr_t table, std::uintptr_t dialog) {
    for (auto i = first; i < last; ++i) {
        String_ABB name;
        game_stl::Construct_Empty(&name);
        auto* text = reimpl::at<const char>(table) + static_cast<std::int64_t>(i) * 32;
        leaf::Assign_String_TA(&name, text, std::strlen(text));
        leaf::Dispatch_Gadget_Flag28_BS(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&name), 1, 1, 1);
        game_stl::Tidy(&name);
    }
    game_stl::WString binding;
    binding.Pointer = nullptr; binding.Size = 0; binding.Capacity = 7;
    for (auto i = first; i < last; ++i) {
        auto* record = leaf::Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy), i);
        if (leaf::Format_Key_Binding_AAS(record, &binding)) {
            String_ABB name;
            game_stl::Construct_Empty(&name);
            auto* text = reimpl::at<const char>(table) + static_cast<std::int64_t>(i) * 32;
            leaf::Assign_String_TA(&name, text, std::strlen(text));
            leaf::Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(dialog), &name, &binding);
            game_stl::Tidy(&name);
        }
    }
    const bool equal = profile_keys::Prefix_Equal(player_profile::Global().KeySettingsCopy.Storage(),player_profile::Global().KeySettings.Storage());
    String_ABB apply;
    std::memcpy(apply.Buffer, "IDC_APPLY", 10); apply.Size = 9; apply.Capacity = 15;
    if (equal) leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&apply));
    else leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&apply));
    game_stl::Tidy(&apply);
    game_stl::Tidy(&binding);
}
struct Hardpoint_Type_ABB { std::uint8_t Prefix[0x4d]; std::uint8_t Destructible; };
static_assert(offsetof(Hardpoint_Type_ABB, Destructible) == 0x4d);
struct Hardpoint_ABB { std::uint8_t Prefix[0x20]; Hardpoint_Type_ABB* Type; float Health; };
static_assert(offsetof(Hardpoint_ABB, Type) == 0x20);
static_assert(offsetof(Hardpoint_ABB, Health) == 0x28);
struct Hardpoint_List_ABB { std::uint8_t Prefix[8]; Hardpoint_ABB** Data; std::int32_t Count; };
static_assert(offsetof(Hardpoint_List_ABB, Data) == 8);
static_assert(offsetof(Hardpoint_List_ABB, Count) == 0x10);
struct Hardpoint_Object_ABB { std::uint8_t Prefix[0x2d0]; Hardpoint_List_ABB* Points; std::uint8_t Gap[0xc8]; std::uint8_t Flags; };
static_assert(offsetof(Hardpoint_Object_ABB, Points) == 0x2d0);
static_assert(offsetof(Hardpoint_Object_ABB, Flags) == 0x3a0);
struct Campaign_Node_ABB { std::uint8_t Prefix[0x78]; float Position[3]; std::uint8_t Gap[0x22c]; Campaign_Node_ABB* Parent; std::uint8_t Gap2[0x7d]; std::int8_t Planet; };
static_assert(offsetof(Campaign_Node_ABB, Position) == 0x78);
static_assert(offsetof(Campaign_Node_ABB, Parent) == 0x2b0);
static_assert(offsetof(Campaign_Node_ABB, Planet) == 0x335);
struct Campaign_UI_ABB { std::uint8_t Prefix[0x2038]; std::uint8_t Selection; std::uint8_t Gap[0x117]; void* Panel; std::uint8_t Gap2[0x8db]; std::uint8_t Disabled; };
static_assert(offsetof(Campaign_UI_ABB, Selection) == 0x2038);
static_assert(offsetof(Campaign_UI_ABB, Panel) == 0x2150);
static_assert(offsetof(Campaign_UI_ABB, Disabled) == 0x2a33);
struct Manager_ABB { std::uint8_t Prefix[0x18]; void* Objects; };
static_assert(offsetof(Manager_ABB, Objects) == 0x18);
struct Object_List_ABB { std::uint8_t Prefix[8]; Campaign_Node_ABB** Data; std::int32_t Count; };
static_assert(offsetof(Object_List_ABB, Data) == 8);
static_assert(offsetof(Object_List_ABB, Count) == 0x10);
struct Selection_Flags_ABB { std::uint8_t Prefix[0x44]; std::uint32_t Flags; };
static_assert(offsetof(Selection_Flags_ABB, Flags) == 0x44);
}
namespace leaf {
std::uintptr_t Load_Standalone_Map_ABB(const void* filename) {
    if (engine::ui::Main_Menu_Active() == 1) Clear_Global_Render_State_RG(1);
    Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
    Pop_Active_Mode_WQ(engine::modes::Manager_Field<void,0x0>(), 1);
    Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
    Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
    engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
    foundation::set_load_flag(1);
    Load_Map_AAP(filename, 0, 0xffffffff, 3, 1);
    foundation::set_load_flag(0);
    return Reset_Cursor_UU();
}
REIMPL_REPLACE(0x140065a30, leaf::Load_Standalone_Map_ABB);
void Tactical_Mode_Activate_ABB(void* object) {
    auto* self = static_cast<Tactical_Mode_ABB*>(object);
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(), 3);
    Reset_Tactical_Panel_ZZ(engine::ui::Command_Bar_At<void,0x140b27f60>());
    // signature from call site 0x1403b7b1c: rcx=self, other argument registers volatile.
    reinterpret_cast<void (*)(void*)>(self->Vtable[0x2b0 / 8])(object);
    Configure_Radar_Map_WJ(engine::graphics::Radar_Field<void,0x0>(), 1, self->Index, self->Reference);
    // signature from call site 0x1403b7b44: rcx=self only.
    reinterpret_cast<void (*)(void*)>(self->Vtable[0x2b8 / 8])(object);
    Prepare_Tactical_Player_Records_AAT(object);
}
REIMPL_REPLACE(0x1403b7af0, leaf::Tactical_Mode_Activate_ABB);
void Refresh_Land_Key_Bindings_ABB() { Refresh_Bindings_ABB(0x18, 0x2e, 0x1408097d0, 0x140a11570); }
REIMPL_REPLACE(0x1400ac260, leaf::Refresh_Land_Key_Bindings_ABB);
void Refresh_Space_Key_Bindings_ABB() { Refresh_Bindings_ABB(0x5a, 0x7b, 0x1408122c0, 0x140a11660); }
REIMPL_REPLACE(0x1400b0640, leaf::Refresh_Space_Key_Bindings_ABB);
void Story_Planet_ABB(void* object, void* target) {
    if (!target) return;
    auto* self = static_cast<Story_Lists_ABB*>(object);
    if (self->Names.First == self->Names.Last) {
        Story_Log_Printf_NL("STORY EVENT - No planet specified in script.  Assuming any planet will trigger event\015\012");
        Trigger_Story_Event_AAN(object, target, 0); return;
    }
    for (std::uint32_t i = 0; i < self->Names.size(); ++i) {
        if (Equal_ABB(self->Names.First[i], static_cast<Typed_Object_ABB*>(target)->Type->Name)) Trigger_Story_Event_AAN(object, target, 0);
    }
}
REIMPL_REPLACE(0x1405dc4f0, leaf::Story_Planet_ABB);
void Update_Hardpoint_Damage_ABB(void* object, std::uint32_t frame) {
    auto* self = static_cast<Hardpoint_Object_ABB*>(object);
    if (!self->Points || (self->Flags & 0x40)) return;
    const auto count = self->Points->Count;
    if (count <= 0) return;
    std::int32_t destructible = 0;
    for (std::int32_t i = 0; i < count; ++i) { auto* point = self->Points->Data[i]; if (point && point->Type->Destructible == 1) ++destructible; }
    if (destructible > 0) {
        float total = 0.0f;
        for (std::int32_t i = 0; i < count; ++i) { auto* point = self->Points->Data[i]; if (point && point->Type->Destructible == 1) total += Get_Mode_Scaled_Value_OT(point->Type); }
        float fraction = Get_Speed_Fraction_RN(object) + *engine::config::Game_Constants_Field<float,0x1578>();
        fraction = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fraction), _mm_set_ss(1.0f)));
        float damage = (Get_Level_Hardpoint_Ratio_RO(object) - fraction) * total;
        damage = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(damage), _mm_setzero_ps()));
        if (damage > 0.0f) for (std::int32_t i = 0; i < count; ++i) {
            auto* point = self->Points->Data[i];
            if (point && point->Type->Destructible == 1 && (!point->Type || !(0.0f >= point->Health))) {
                const float part = (point->Health / total) * damage;
                if (part > 0.0f) Damage_Hard_Point_ZI(point, object, 1, part);
            }
        }
    }
    for (std::int32_t i = 0; i < count; ++i) { auto* point = self->Points->Data[i]; if (point) Update_Hardpoint_AAU(point, frame); }
}
REIMPL_REPLACE(0x1403a76b0, leaf::Update_Hardpoint_Damage_ABB);
void Select_Parent_Planet_ABB(void* object, void* gadget) {
    auto* self = static_cast<Campaign_UI_ABB*>(object);
    if (self->Disabled) return;
    const auto type = reimpl::original<std::uint64_t (*)(void*, std::int32_t)>(0x14034c770)(gadget, 0);
    if (!type || static_cast<std::uint32_t>(reimpl::original<std::uint64_t (*)(void*, std::int32_t)>(0x14034c770)(gadget, 1))) return;
    auto* manager = *engine::modes::Manager_Field<Manager_ABB*,0x38>();
    auto* list = static_cast<Object_List_ABB*>(Collect_Objects_Of_Type_BQ(manager->Objects, reinterpret_cast<void*>(type), nullptr));
    if (list->Count <= 0 || !list->Data[0]) return;
    auto* planet = list->Data[0]->Parent;
    if (!planet) return;
    while (planet->Planet == -1) { planet = planet->Parent; if (!planet) return; }
    float position[3] = {planet->Position[0], planet->Position[1], planet->Position[2]};
    Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0), position);
    Select_Campaign_Planet_AAO(object, planet, 0);
    if (self->Selection && self->Panel) {
        if ((engine::graphics::Galactic_Camera<Selection_Flags_ABB>())->Flags & 0xfffffffd) Select_Campaign_Object_AAL(object);
        else Refresh_Campaign_Selection_AAO(object);
    }
}
REIMPL_REPLACE(0x1403cd1b0, leaf::Select_Parent_Planet_ABB);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include <windows.h>
#include <cmath>
namespace {
struct Battle_Player_ABB { std::uint8_t Prefix[0x4c]; std::int32_t Id; };
static_assert(offsetof(Battle_Player_ABB, Id) == 0x4c);
struct Battle_Plot_ABB { std::uint8_t Prefix[0x638]; Battle_Player_ABB* Player; };
static_assert(offsetof(Battle_Plot_ABB, Player) == 0x638);
struct Battle_Event_ABB {
    std::uint8_t Prefix[0x18]; String_ABB Name; std::uint8_t Gap[0x1f0]; Battle_Plot_ABB* Plot;
    std::uint8_t Gap2[0x130]; std::int32_t Won; std::int32_t Required; std::int32_t Kind; std::uint32_t Faction_Mode;
    std::uint8_t Gap3[8]; std::int32_t* Required_Types; std::int32_t Type_Count; std::uint8_t Gap4[4]; game_stl::Vector<String_ABB> Planets;
};
static_assert(offsetof(Battle_Event_ABB, Name) == 0x18);
static_assert(offsetof(Battle_Event_ABB, Plot) == 0x228);
static_assert(offsetof(Battle_Event_ABB, Won) == 0x360);
static_assert(offsetof(Battle_Event_ABB, Required) == 0x364);
static_assert(offsetof(Battle_Event_ABB, Kind) == 0x368);
static_assert(offsetof(Battle_Event_ABB, Faction_Mode) == 0x36c);
static_assert(offsetof(Battle_Event_ABB, Required_Types) == 0x378);
static_assert(offsetof(Battle_Event_ABB, Type_Count) == 0x380);
static_assert(offsetof(Battle_Event_ABB, Planets) == 0x388);
struct Dword_List_ABB { std::uint8_t Prefix[8]; std::int32_t* Data; std::int32_t Count; };
static_assert(offsetof(Dword_List_ABB, Data) == 8);
static_assert(offsetof(Dword_List_ABB, Count) == 0x10);
struct Tactical_Resources_ABB {
    std::uint8_t Prefix[0x328]; void* Scene; std::uint8_t Gap[8]; void* Reference;
    std::uint8_t Gap2[0x48]; void* Formation; void* Collisions; void* Waypoints; std::uint8_t Gap3[0x70]; void* Active;
};
static_assert(offsetof(Tactical_Resources_ABB, Scene) == 0x328);
static_assert(offsetof(Tactical_Resources_ABB, Reference) == 0x338);
static_assert(offsetof(Tactical_Resources_ABB, Formation) == 0x388);
static_assert(offsetof(Tactical_Resources_ABB, Collisions) == 0x390);
static_assert(offsetof(Tactical_Resources_ABB, Waypoints) == 0x398);
static_assert(offsetof(Tactical_Resources_ABB, Active) == 0x410);
void Release_ABB(void* object) {
    // signature from call sites 0x1403bbda7 / 0x1403bbe1a: rcx only, slot 1.
    using Fn = void (*)(void*);
    (*static_cast<Fn**>(object))[1](object);
}
struct Matrix_ABB { float Row[3][4]; };
static_assert(sizeof(Matrix_ABB) == 0x30);
struct Render_Transforms_ABB { std::uint8_t Prefix[0x164]; Matrix_ABB Current; Matrix_ABB Previous; };
static_assert(offsetof(Render_Transforms_ABB, Current) == 0x164);
static_assert(offsetof(Render_Transforms_ABB, Previous) == 0x194);
struct Surface_Type_ABB { std::uint8_t Prefix[0x630]; game_stl::Vector<String_ABB> Names; };
static_assert(offsetof(Surface_Type_ABB, Names) == 0x630);
struct Surface_Object_ABB { std::uint8_t Prefix[0xa8]; Render_Transforms_ABB* Render; std::uint8_t Gap[0x198]; Matrix_ABB Transform; std::uint8_t Gap2[0x20]; Surface_Type_ABB* Type; };
static_assert(offsetof(Surface_Object_ABB, Render) == 0xa8);
static_assert(offsetof(Surface_Object_ABB, Transform) == 0x248);
static_assert(offsetof(Surface_Object_ABB, Type) == 0x298);
struct Surface_Behavior_ABB { std::uint8_t Prefix[0x40]; game_stl::Vector<void*> Records; std::uint8_t Ready; };
static_assert(offsetof(Surface_Behavior_ABB, Records) == 0x40);
static_assert(offsetof(Surface_Behavior_ABB, Ready) == 0x58);
struct Confuse_State_ABB { std::uint8_t Prefix[0x33c]; float Radius; float Radius2; std::uint8_t Applied; };
static_assert(offsetof(Confuse_State_ABB, Radius) == 0x33c);
static_assert(offsetof(Confuse_State_ABB, Radius2) == 0x340);
static_assert(offsetof(Confuse_State_ABB, Applied) == 0x344);
struct Confuse_Type_ABB { std::uint8_t Prefix[0x11]; std::uint8_t Unrestricted; };
static_assert(offsetof(Confuse_Type_ABB, Unrestricted) == 0x11);
struct Confuse_Behavior_ABB { void** Vtable; std::uint8_t Prefix[0x168]; Confuse_Type_ABB* Type; float Min_Range; float Max_Range; float Unknown180; float Radius; float Duration; };
static_assert(offsetof(Confuse_Behavior_ABB, Type) == 0x170);
static_assert(offsetof(Confuse_Behavior_ABB, Min_Range) == 0x178);
static_assert(offsetof(Confuse_Behavior_ABB, Max_Range) == 0x17c);
static_assert(offsetof(Confuse_Behavior_ABB, Radius) == 0x184);
static_assert(offsetof(Confuse_Behavior_ABB, Duration) == 0x188);
struct Confuse_Object_ABB { std::uint8_t Prefix[0x78]; float Position[3]; std::uint8_t Gap[0x6c]; void* Shields; std::uint8_t Gap2[8]; Confuse_State_ABB* State; };
static_assert(offsetof(Confuse_Object_ABB, Position) == 0x78);
static_assert(offsetof(Confuse_Object_ABB, Shields) == 0xf0);
static_assert(offsetof(Confuse_Object_ABB, State) == 0x100);
struct Dynamic_Pointers_ABB { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Pointers_ABB, Data) == 8);
static_assert(offsetof(Dynamic_Pointers_ABB, Count) == 0x10);
static_assert(offsetof(Dynamic_Pointers_ABB, Capacity) == 0x14);
void Free_Dynamic_ABB(Dynamic_Pointers_ABB& list) {
    if (!list.Data) return;
    if (list.Capacity & 0x80000000) {
        const auto heap = (*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<BOOL (*)(HANDLE, DWORD, LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, list.Data);
    } else game_stl::Game_Delete(list.Data, 0);
}
}
namespace leaf {
void Story_Battle_Won_ABB(void* object, const std::int32_t* kind, void* planet) {
    if (!kind) return;
    auto* self = static_cast<Battle_Event_ABB*>(object);
    const auto event_kind = *kind;
    if (event_kind == 1 && self->Faction_Mode != 0) {
        if (!planet) return;
        const auto id = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        const bool own = self->Plot->Player->Id == id;
        auto* list = static_cast<Dword_List_ABB*>(reimpl::original<void* (*)(void*, std::uint8_t)>(0x140447170)(engine::tutorial::Field<void>(0x0), self->Faction_Mode - 1U < 2 ? own : !own));
        if (self->Faction_Mode == 1 || self->Faction_Mode == 3) {
            for (std::int32_t i = 0; i < self->Type_Count; ++i) {
                bool found = false;
                for (std::int32_t j = 0; j < list->Count; ++j) if (list->Data[j] == self->Required_Types[i]) { found = true; break; }
                if (!found) return;
            }
        } else if (self->Faction_Mode == 2 || self->Faction_Mode == 4) {
            for (std::int32_t i = 0; i < list->Count; ++i) {
                bool found = false;
                for (std::int32_t j = 0; j < self->Type_Count; ++j) if (list->Data[i] == self->Required_Types[j]) { found = true; break; }
                if (!found) return;
            }
        }
    }
    if (event_kind != self->Kind && self->Kind != 2) return;
    ++self->Won;
    if (self->Won < self->Required) { Story_Log_Printf_NL("Event %s didn't trigger because only %d of %d battles won\015\012", self->Name.c_str(), self->Won, self->Required); return; }
    Story_Log_Printf_NL("Event %s triggered because %d of %d battles were won\015\012", self->Name.c_str(), self->Won, self->Required);
    if (self->Planets.First == self->Planets.Last) { Trigger_Story_Event_AAN(object, planet, 0); return; }
    auto* type = static_cast<Typed_Object_ABB*>(planet)->Type;
    const auto first = self->Planets.First;
    const auto length = type->Name.Size;
    const auto capacity = type->Name.Capacity;
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(self->Planets.Last - first); ++i) {
        const char* text = capacity >= 16 ? type->Name.Pointer : type->Name.Buffer;
        if (first[i].Size == length && std::memcmp(first[i].c_str(), text, length) == 0) { Trigger_Story_Event_AAN(object, planet, 0); return; }
    }
}
REIMPL_REPLACE(0x140455a50, leaf::Story_Battle_Won_ABB);
void Tactical_Mode_Deactivate_ABB(void* object) {
    auto* self = static_cast<Tactical_Resources_ABB*>(object);
    Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
    reimpl::original<void (*)(void*)>(0x1405a17d0)(reimpl::original<void* (*)()>(0x1403b7cb0)());
    if (self->Reference) { Release_ABB(self->Reference); self->Reference = nullptr; }
    if (self->Scene) Scene_Assign_Reference_QW(self->Scene, nullptr);
    if (self->Waypoints) Clear_Waypoint_Collections_VV(self->Waypoints);
    if (self->Formation) Clear_Formation_Vector_AAB(self->Formation);
    if (self->Collisions) Clear_Collision_System_RC(self->Collisions);
    ModeClass_Clear_Resources_AAU(object);
    Release_Buffer_And_Collisions_QQ(&engine::modes::Terrain_Grid(), 0); // rule 8: size forwarded only to delete.
    if (self->Scene) { Release_ABB(self->Scene); self->Scene = nullptr; }
    self->Active = nullptr;
    Set_Weather_Source_ZT(static_cast<void*>(&engine::graphics::Weather_System()), nullptr);
    engine::modes::Clear_Land_Player_Settings(object);
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0);
    reimpl::original<void (*)(void*)>(0x1405a8230)(engine::modes::Land_Region_Pathfinder());
    // Virtual slot's callers ignore rax; final helper returns no meaningful value.
}
REIMPL_REPLACE(0x1403bbd70, leaf::Tactical_Mode_Deactivate_ABB);
std::uint32_t Surface_Progress_Update_ABB(void* object, void* target, std::int32_t frame) {
    auto* self = static_cast<Surface_Behavior_ABB*>(object);
    auto* owner = static_cast<Surface_Object_ABB*>(target);
    static_cast<::BehaviorClass*>(object)->BehaviorClass::Update(static_cast<::GameObjectClass*>(target), frame);
    if (!self->Ready) {
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(owner->Type->Names.size()); ++i) {
            auto* lookup = static_cast<void*>(foundation::Surface_Enum_Slot());
            // signature from call site 0x140645118: rcx lookup, rdx name, r8 type.
            using Lookup = std::int32_t (*)(void*, const String_ABB*, Surface_Type_ABB*);
            const auto index = (*static_cast<Lookup**>(lookup))[3](lookup, owner->Type->Names.First + i, owner->Type);
            void* record = engine::graphics::Create_Surface_FX_Runtime(engine::graphics::Surface_FX_Database(),index);
            if (self->Records.Last == self->Records.End) Insert_Qword_SV(&self->Records, self->Records.Last, &record);
            else *self->Records.Last++ = record;
            self->Ready = 1;
        }
    } else {
        const auto* current = owner->Render ? &owner->Render->Current : &owner->Transform;
        const auto* previous = owner->Render ? &owner->Render->Previous : &owner->Transform;
        const float y = current->Row[1][3] - previous->Row[1][3];
        const float x = current->Row[0][3] - previous->Row[0][3];
        const float z = current->Row[2][3] - previous->Row[2][3];
        const float distance2 = (y * y + x * x) + z * z;
        const float speed = collision::Collision_Type_Speed(owner->Type, target);
        const float progress = foundation::Square_Root(distance2 / (speed * speed));
        for (std::uint32_t i = 0; i < self->Records.size(); ++i) if (self->Records.First[i]) Update_Object_Surface_State_AAT(self->Records.First[i], target, progress);
    }
    return 0x650000;
}
REIMPL_REPLACE(0x1406450b0, leaf::Surface_Progress_Update_ABB);
bool Confuse_Activate_ABB(void* object, void* source, void* context) {
    auto* self = static_cast<Confuse_Behavior_ABB*>(object);
    auto* owner = static_cast<Confuse_Object_ABB*>(source);
    // signature from call site 0x140716ca1: own rcx, rdx and r8 parameters survive unchanged.
    if (!reinterpret_cast<bool (*)(void*, void*, void*)>(self->Vtable[5])(object, source, context) || !owner->State) return false;
    auto* state = owner->State;
    if (owner->Shields && ::leaf::Ratio_110_At_Most_Limit_Entry(owner->Shields)) {
        // signature from call site 0x140716cd8: rcx self, rdx source, r8d=3.
        reinterpret_cast<void (*)(void*, void*, std::uint32_t)>(self->Vtable[15])(object, source, 3); return false;
    }
    if (!self->Type->Unrestricted && context) {
        if (state->Applied == 1) return true;
        auto* other = static_cast<Confuse_Object_ABB*>(context);
        const float y = owner->Position[1] - other->Position[1];
        const float x = owner->Position[0] - other->Position[0];
        const float z = owner->Position[2] - other->Position[2];
        const float distance2 = (x * x + y * y) + z * z;
        if (self->Min_Range * self->Min_Range > distance2 || distance2 > self->Max_Range * self->Max_Range) return false;
        Dynamic_Pointers_ABB gathered;
        reimpl::use_original_vtable(&gathered, 0x140800488);
        gathered.Data = nullptr; gathered.Count = 0; gathered.Capacity = 0x80000000;
        const bool success = reimpl::original<bool (*)(void*, void*, float, void*)>(0x140717110)(object, source, self->Radius, &gathered);
        Free_Dynamic_ABB(gathered);
        if (!success) return false;
    }
    const float initial_radius = self->Radius;
    bool ramped = false;
    if (self->Duration > 0.0f) {
        // signature from call site 0x140716e57: rcx self, no other defined args.
        const auto elapsed = reinterpret_cast<std::int32_t (*)(void*)>(self->Vtable[3])(object);
        const float radius = ((static_cast<float>(elapsed) / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())) / self->Duration) * self->Radius;
        if (self->Radius >= radius) {
            // Header AAS currently calls xmm2 a pointer; actual callee forwards xmm2 to 0x140717110.
            reimpl::original<std::uint32_t (*)(void*, void*, float)>(0x140716ef0)(object, source, radius);
            state->Radius = radius; state->Radius2 = radius; state->Applied = 1; ramped = true;
        }
    }
    if (!ramped) reimpl::original<std::uint32_t (*)(void*, void*, float)>(0x140716ef0)(object, source, initial_radius);
    Apply_Effect_To_Two_Objects_CG(object, source, context);
    Set_Interface_46_Value(static_cast<GameObjectClass*>(source), 0x39);
    return true;
}
REIMPL_REPLACE(0x140716c80, leaf::Confuse_Activate_ABB);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
namespace {
struct Speech_Event_ABB { std::uint8_t Prefix[0x18]; String_ABB Name; std::uint8_t Gap[0x14]; std::uint8_t Disabled; std::uint8_t Enabled; std::uint8_t Cross_Mode; std::uint8_t Complete; };
static_assert(offsetof(Speech_Event_ABB, Name) == 0x18);
static_assert(offsetof(Speech_Event_ABB, Disabled) == 0x4c);
static_assert(offsetof(Speech_Event_ABB, Enabled) == 0x4d);
static_assert(offsetof(Speech_Event_ABB, Cross_Mode) == 0x4e);
static_assert(offsetof(Speech_Event_ABB, Complete) == 0x4f);
struct Speech_Events_ABB { std::uint8_t Prefix[0x330]; Speech_Event_ABB** Events; std::int32_t Count; };
static_assert(offsetof(Speech_Events_ABB, Events) == 0x330);
static_assert(offsetof(Speech_Events_ABB, Count) == 0x338);
bool Speech_Eligible_ABB(Speech_Event_ABB* event) {
    if (!event || !event->Enabled || event->Disabled || event->Complete) return false;
    const auto mode = *engine::modes::Manager_Field<std::int32_t,0x18>();
    return mode == 0 || mode == 3 || event->Cross_Mode;
}
struct Ability_State_ABB { std::uint8_t Prefix[0x300]; std::uint8_t Active; std::uint8_t Turned; std::uint8_t Gap[2]; std::int32_t Start; std::int32_t End; };
static_assert(offsetof(Ability_State_ABB, Active) == 0x300);
static_assert(offsetof(Ability_State_ABB, Turned) == 0x301);
static_assert(offsetof(Ability_State_ABB, Start) == 0x304);
static_assert(offsetof(Ability_State_ABB, End) == 0x308);
struct Ability_Object_ABB { void** Vtable; std::uint8_t Prefix[0x70]; float Position[3]; float Heading[3]; std::uint8_t Gap[0x70]; Ability_State_ABB* State; std::uint8_t Gap2[0x198]; void* Model; };
static_assert(offsetof(Ability_Object_ABB, Position) == 0x78);
static_assert(offsetof(Ability_Object_ABB, Heading) == 0x84);
static_assert(offsetof(Ability_Object_ABB, State) == 0x100);
static_assert(offsetof(Ability_Object_ABB, Model) == 0x2a0);
struct Ability_Behavior_ABB { void** Vtable; std::uint8_t Prefix[0x10]; String_ABB Name; std::uint8_t Gap[0x140]; float Damage; std::uint8_t Gap2[8]; float Threshold; std::uint32_t Animation; std::uint8_t Gap3[0x3c]; std::uint8_t Turn; std::uint8_t Gap4[7]; float Angle; };
static_assert(offsetof(Ability_Behavior_ABB, Name) == 0x18);
static_assert(offsetof(Ability_Behavior_ABB, Damage) == 0x178);
static_assert(offsetof(Ability_Behavior_ABB, Threshold) == 0x184);
static_assert(offsetof(Ability_Behavior_ABB, Animation) == 0x188);
static_assert(offsetof(Ability_Behavior_ABB, Turn) == 0x1c8);
static_assert(offsetof(Ability_Behavior_ABB, Angle) == 0x1d0);
struct Ability_Record_ABB { std::uint8_t Prefix[0x1a0]; void* Audio; };
static_assert(offsetof(Ability_Record_ABB, Audio) == 0x1a0);
struct Frame_Manager_ABB { std::uint8_t Prefix[0x10]; std::int32_t Frame; std::uint8_t Gap[4]; void* Objects; };
static_assert(offsetof(Frame_Manager_ABB, Frame) == 0x10);
static_assert(offsetof(Frame_Manager_ABB, Objects) == 0x18);
struct Target_Id_ABB { std::uint8_t Prefix[0x10]; std::uint32_t Id; };
static_assert(offsetof(Target_Id_ABB, Id) == 0x10);
struct Target_Result_ABB { Target_Id_ABB** First; std::uint64_t Count; };
static_assert(offsetof(Target_Result_ABB, Count) == 8);
void* Interface_ABB(void* object, std::uint32_t id) {
    // signature from call sites 0x1407156ac, 0x1407156dd, 0x140715777: rcx, edx.
    using Fn = void* (*)(void*, std::uint32_t);
    return (*static_cast<Fn**>(object))[2](object, id);
}
void Ability_End_ABB(Ability_Behavior_ABB* self, void* source, void* target) {
    // signature from call sites 0x14071558e / 0x1407155a5: rcx, rdx, r8.
    reinterpret_cast<void (*)(void*, void*, void*)>(self->Vtable[31])(self, source, target);
}
}
namespace leaf {
void Cancel_Speech_Events_ABB(void* object) {
    auto* self = static_cast<Speech_Events_ABB*>(object);
    Speech_Event_ABB** selected = nullptr;
    std::int32_t count = 0;
    std::int32_t capacity = 0;
    for (std::int32_t i = 0; i < self->Count; ++i) {
        auto* event = self->Events[i];
        if (!Speech_Eligible_ABB(event)) continue;
        if (count >= capacity) {
            const std::int32_t increment = capacity / 10 < 10 ? 10 : capacity / 10;
            const std::int32_t next = static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(increment));
            if (next == 0) {
                if (selected) { game_stl::Game_Delete(selected, 0); selected = nullptr; capacity = 0; count = 0; }
            } else {
                const auto n = static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
                const auto bytes = n > UINT64_MAX / 8 ? UINT64_MAX : n * 8;
                auto** replacement = static_cast<Speech_Event_ABB**>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(bytes));
                if (selected) { const auto copied = next < capacity ? next : capacity; for (std::int32_t j = 0; j < copied; ++j) replacement[j] = selected[j]; game_stl::Game_Delete(selected, 0); if (count > next) count = next; }
                else count = 0;
                selected = replacement; capacity = next;
            }
        }
        selected[count++] = event;
    }
    for (std::int32_t i = 0; i < count; ++i) if (Speech_Eligible_ABB(selected[i])) {
        Story_Log_Printf_NL("- Speech cancelled - Triggering %s\015\012", selected[i]->Name.c_str());
        Trigger_Story_Event_AAN(selected[i], nullptr, 0);
    }
    if (selected) game_stl::Game_Delete(selected, 0);
}
REIMPL_REPLACE(0x1405303b0, leaf::Cancel_Speech_Events_ABB);
void Update_Ability_Target_ABB(void* object, void* source) {
    if (!source) return;
    auto* self = static_cast<Ability_Behavior_ABB*>(object);
    auto* owner = static_cast<Ability_Object_ABB*>(source);
    auto* state = owner->State;
    if (!state) return;
    auto* record = static_cast<Ability_Record_ABB*>(Scan_Records_From_Index_Entry(source, 0x37));
    if (!record) return;
    void* target = nullptr;
    bool timed = true;
    if (state->End == -1) {
        if (!owner->State) return;
        auto* result = static_cast<Target_Result_ABB*>(Find_Crc_Keyed_Entry(owner->State, reinterpret_cast<const std::string&>(self->Name)));
        if (result->Count == 0) return;
        auto* manager = *engine::modes::Manager_Field<Frame_Manager_ABB*,0x38>();
        target = ::collision::Find_Object_By_Id(manager->Objects, result->First[0]->Id);
        timed = false;
        if (!target) return;
    }
    if (!Is_Unit_Ability_Enabled_VU(source, 0x37, 1) || (!timed && (!Check_Target_With_Script_Override(object, source, target, nullptr) || Check_Target_Exclusion_With_Script_Override(object, source, target, nullptr)))) {
        Ability_End_ABB(self, source, target); return;
    }
    if (!timed && !target) return;
    const auto kind = ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(source));
    if (!state->Active) {
        if (!target) { Ability_End_ABB(self, source, nullptr); return; }
        if ((*engine::modes::Manager_Field<Frame_Manager_ABB*,0x38>())->Frame < state->Start) return;
        if (self->Turn && !state->Turned) {
            float heading[4]; Direction_To_Euler_BV(heading, owner->Position, static_cast<Ability_Object_ABB*>(target)->Position);
            float current[3] = {owner->Heading[0], owner->Heading[1], owner->Heading[2]};
            if (!Heading_Difference_Within(heading, current, self->Angle)) return;
            Set_Model_Animation_State_RO(owner->Model, 5, self->Animation, 0, 0.0f, 1.0f, static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()), 0);
            state->Turned = 1;
            reimpl::original<void (*)(void*, std::uint32_t)>(0x14042b420)(Interface_ABB(source, 0x2c), 0); return;
        }
        const float fraction = ::gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(source));
        if (kind == 5 && !(fraction >= self->Threshold)) return; // comiss/jb includes unordered.
        reimpl::original<void (*)(void*, std::int32_t)>(0x14042fde0)(Interface_ABB(source, 0x46), 0x37);
        if (record->Audio) { Set_Object_Loop_Audio_BU(source, 1, record->Audio); Set_Object_Loop_Audio_BU(target, 1, record->Audio); }
        state->Active = 1;
    } else if (!timed) {
        auto* ability = Interface_ABB(source, 0x46);
        if (!ability) return;
        if (Slot_Flag_Clear_Or_Value_Ordered(ability, 0x37)) { Ability_End_ABB(self, source, target); return; }
        Take_Damage_ZT(target, 1, self->Damage, source, nullptr, nullptr, nullptr, 0, 0, 0xffffffff, 0, nullptr, 0, nullptr);
        Update_Ability_Ray_AAU(object, source, target);
        if (record->Audio) { Set_Object_Loop_Audio_BU(source, 1, record->Audio); Set_Object_Loop_Audio_BU(target, 1, record->Audio); }
        return;
    } else if (state->End <= (*engine::modes::Manager_Field<Frame_Manager_ABB*,0x38>())->Frame) {
        Ability_End_ABB(self, source, nullptr); state->End = -1; return;
    }
    Update_Ability_Ray_AAU(object, source, target);
}
REIMPL_REPLACE(0x140715450, leaf::Update_Ability_Target_ABB);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
namespace {
struct Dialog_Event_ABB { std::int32_t Kind; std::uint8_t Gap[4]; String_ABB Name; std::uint8_t State; };
static_assert(offsetof(Dialog_Event_ABB, Name) == 8);
static_assert(offsetof(Dialog_Event_ABB, State) == 0x28);
struct Income_Row_ABB { Campaign_Node_ABB* Object; std::uint8_t Rest[0x1a0]; };
static_assert(sizeof(Income_Row_ABB) == 0x1a8);
bool Control_Name_ABB(const String_ABB& name, const char* text, std::uint64_t size) { return name.Size == size && std::memcmp(name.c_str(), text, size) == 0; }
std::int32_t Income_Last_ABB() {
    auto* rows = reimpl::at<game_stl::Vector<Income_Row_ABB>>(0x140a62538);
    const auto last = static_cast<std::int32_t>(rows->size()) - 6;
    return last < 0 ? 0 : last;
}
}
namespace leaf {
void Planet_Income_Event_ABB(void* event) {
    auto* input = static_cast<Dialog_Event_ABB*>(event);
    if (!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a12228))) return;
    auto& name = input->Name;
    if (input->Kind == 0) { Close_Planet_Income_Dialog(); return; }
    if (input->Kind == 1) {
        if (Control_Name_ABB(name, "IDC_BUTTON_EXIT", 15)) Close_Planet_Income_Dialog();
        if (Control_Name_ABB(name, "IDC_BUTTON_NEXT", 15)) {
            const auto last = Income_Last_ABB(); auto& current = *reimpl::at<std::int32_t>(0x140a62560);
            ++current; if (current < 0) current = 0; else if (current > last) current = last;
            Update_Income_Summary_YK();
        }
        if (Control_Name_ABB(name, "IDC_BUTTON_BACK", 15)) {
            const auto last = Income_Last_ABB(); auto& current = *reimpl::at<std::int32_t>(0x140a62560);
            const auto previous = current - 1; current = 0; if (previous >= 0) current = previous > last ? last : previous;
            Update_Income_Summary_YK();
        }
        if (Control_Name_ABB(name, "IDC_BUTTON_PLANETARY", 20)) { Sort_Inspection_By_Key_VU(1); Update_Income_Summary_YK(); }
        if (Control_Name_ABB(name, "IDC_BUTTON_TOTAL_INCOME", 23)) { Sort_Inspection_By_Key_VU(5); Update_Income_Summary_YK(); }
        if (Control_Name_ABB(name, "IDC_BUTTON_BASE_CREDIT_VALUE", 28)) { Sort_Inspection_By_Key_VU(2); Update_Income_Summary_YK(); }
        if (Control_Name_ABB(name, "IDC_BUTTON_TRADE_ROUTE_INCOME", 29)) { Sort_Inspection_By_Key_VU(3); Update_Income_Summary_YK(); }
        if (Control_Name_ABB(name, "IDC_BUTTON_MINING_FACILITY_INCOME", 33)) { Sort_Inspection_By_Key_VU(4); Update_Income_Summary_YK(); }
        return;
    }
    if (input->Kind == 4) {
        if (!Control_Name_ABB(name, "IDC_SCROLLBAR_SLIDER", 20)) return;
        String_ABB slider; slider.Pointer = static_cast<char*>(game_stl::Game_New(32)); slider.Size = 20; slider.Capacity = 31;
        std::memcpy(slider.Pointer, "IDC_SCROLLBAR_SLIDER", 21);
        const float fraction = Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a12228), reinterpret_cast<const std::string*>(&slider));
        game_stl::Tidy(&slider);
        const auto* rows = reimpl::at<game_stl::Vector<Income_Row_ABB>>(0x140a62538);
        const auto position = _mm_cvttss_si32(_mm_set_ss(static_cast<float>(static_cast<std::int32_t>(rows->size()) - 6) * fraction + 0.5f));
        if (position != *reimpl::at<std::int32_t>(0x140a62560)) { *reimpl::at<std::int32_t>(0x140a62560) = position; Update_Income_Summary_YK(); }
        return;
    }
    if (input->Kind != 2) {
        if (input->Kind != 0x11) return;
        if (input->State == 1 && std::strstr(name.c_str(), "IDC_PLANET_ICON") && !*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a993>()) {
            const auto index = *reimpl::at<std::int32_t>(0x140a62560) + static_cast<std::int8_t>(name.c_str()[name.Size - 1]) - 0x30;
            const auto* objects = reimpl::at<game_stl::Vector<void*>>(0x140a62370);
            if (index >= 0 && index < static_cast<std::int32_t>(objects->size())) {
                auto* rows = reimpl::at<game_stl::Vector<Income_Row_ABB>>(0x140a62538);
                auto* planet = rows->First[index].Object;
                Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(), planet, 0);
                float position[3] = {planet->Position[0], planet->Position[1], planet->Position[2]};
                Set_Camera_Ray_Target_TB(engine::tutorial::Field<void>(0x0), position);
                Close_Planet_Income_Dialog();
            }
        }
    }
    if (!input->State) return;
    if (Control_Name_ABB(name, "IDC_DROID_LOG_RADIO", 19)) { Close_Planet_Income_Dialog(); Show_Droid_Log_Dialog_VG(); }
    else if (Control_Name_ABB(name, "IDC_DATA_CHART_RADIO", 20)) { Close_Planet_Income_Dialog(); Show_Campaign_Chart_XK(); }
    else if (Control_Name_ABB(name, "IDC_TECH_TREE_RADIO", 19)) { Close_Planet_Income_Dialog(); Initialize_Tech_Tree_Dialog_VB(); }
    else if (!Control_Name_ABB(name, "IDC_SUMMARY_SCREEN_RADIO", 24)) {
        if (Control_Name_ABB(name, "IDC_PRODUCTION_RADIO", 20)) { Close_Planet_Income_Dialog(); Show_Production_Summary_YX(*engine::modes::Manager_Field<void*,0x38>()); }
        else if (Control_Name_ABB(name, "IDC_FLEETS_RADIO", 16)) { Close_Planet_Income_Dialog(); Open_Fleet_Summary_YY(*engine::modes::Manager_Field<void*,0x38>()); }
    }
}
REIMPL_REPLACE(0x14010fd30, leaf::Planet_Income_Event_ABB);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
// Task and fleet records, fields evidenced by 0x140648370.
struct Fleet_Target_ABB;
struct Fleet_List_ABB { std::uint8_t Prefix[0x68]; std::int32_t Count; };
struct Fleet_Mode_ABB { std::uint8_t Prefix[0x18]; Fleet_List_ABB* Objects; };
struct Fleet_State_ABB { std::uint8_t Prefix[0x10]; Fleet_Target_ABB** Members; std::uint8_t Gap[0x7c]; std::uint8_t Enabled; };
struct Fleet_Target_ABB {
    void** Vtable; std::uint8_t Prefix[0xb]; std::uint8_t Special;
    std::uint8_t Gap[0x38]; std::uint32_t Id; std::uint8_t Gap2[0x6c]; Fleet_State_ABB* Fleet;
    std::uint8_t Gap3[0x1d0]; void* Type; std::uint8_t Gap4[0x10]; Fleet_Target_ABB* Parent;
    std::uint8_t Gap5[0x7d]; std::int8_t Has_Team; std::uint8_t Gap6; std::int8_t Has_Parent_Fleet;
};
struct Fleet_Policy_ABB { std::uint8_t Prefix[0xa9]; std::uint8_t Replace; };
struct Fleet_Owner_ABB { std::uint8_t Prefix[0x60]; Fleet_Policy_ABB* Policy; std::uint8_t Gap[0x20]; void* AI; };
struct Fleet_Plan_ABB { std::uint8_t Prefix[0xf0]; Fleet_Owner_ABB* Owner; };
struct Fleet_Task_ABB { std::uint8_t Prefix[0xc]; std::int32_t State; std::uint8_t Gap[0x18]; std::uint8_t Complete; std::uint8_t Gap2[0x5f]; Fleet_Target_ABB* Type; std::uint8_t Gap3[8]; Fleet_Target_ABB* Planet; Fleet_Plan_ABB* Plan; };
struct Fleet_Player_ABB { std::uint8_t Prefix[0x4c]; std::uint32_t Id; std::uint8_t Gap[0x310]; void* Map; };
struct Fleet_Link_ABB { std::uint8_t Prefix[8]; Fleet_Link_ABB* Next; std::uint8_t Gap[8]; Fleet_Target_ABB* Member; };
struct Fleet_Record_List_ABB { std::uint8_t Prefix[8]; Fleet_Link_ABB Sentinel; };
struct Fleet_Event_ABB { std::uint8_t Prefix[0x24]; std::uint32_t Player; std::uint8_t Gap[8]; Dynamic_Pointers_ABB Targets; std::uint8_t Rest[0x1c]; };
struct Fleet_AI_ABB { std::uint8_t Prefix[0x68]; void* Plan; };
struct Fleet_Iterator_ABB { void* Value; std::uint64_t Rest; };
struct Fleet_Dwords_ABB { void* Vtable; std::uint32_t* Data; std::int32_t Count; std::uint32_t Capacity; };
struct Fleet_Map_Value_ABB { std::uint8_t Prefix[0x18]; Fleet_Dwords_ABB Values; };
struct Fleet_Persistent_ABB { std::uint8_t Prefix[0x40]; std::uint8_t Map[0x40]; };
struct Fleet_Controller_ABB { std::uint8_t Prefix[0x38]; void* Controller; };
struct Fleet_Control_Record_ABB { std::uint8_t Prefix[0x50]; Fleet_Controller_ABB* Control; };
static_assert(offsetof(Fleet_Target_ABB, Special)==0x13);
static_assert(offsetof(Fleet_Target_ABB, Id)==0x4c);
static_assert(offsetof(Fleet_Target_ABB, Fleet)==0xc0);
static_assert(offsetof(Fleet_Target_ABB, Type)==0x298);
static_assert(offsetof(Fleet_Target_ABB, Parent)==0x2b0);
static_assert(offsetof(Fleet_Target_ABB, Has_Team)==0x335);
static_assert(offsetof(Fleet_Target_ABB, Has_Parent_Fleet)==0x337);
static_assert(offsetof(Fleet_State_ABB, Members)==0x10);
static_assert(offsetof(Fleet_State_ABB, Enabled)==0x94);
static_assert(offsetof(Fleet_Task_ABB, State)==0xc);
static_assert(offsetof(Fleet_Task_ABB, Complete)==0x28);
static_assert(offsetof(Fleet_Task_ABB, Type)==0x88);
static_assert(offsetof(Fleet_Task_ABB, Planet)==0x98);
static_assert(offsetof(Fleet_Task_ABB, Plan)==0xa0);
static_assert(offsetof(Fleet_Owner_ABB, Policy)==0x60);
static_assert(offsetof(Fleet_Owner_ABB, AI)==0x88);
static_assert(offsetof(Fleet_Policy_ABB, Replace)==0xa9);
static_assert(offsetof(Fleet_Plan_ABB, Owner)==0xf0);
static_assert(offsetof(Fleet_Player_ABB, Id)==0x4c);
static_assert(offsetof(Fleet_Player_ABB, Map)==0x360);
static_assert(offsetof(Fleet_Event_ABB, Player)==0x24);
static_assert(offsetof(Fleet_Event_ABB, Targets)==0x30);
static_assert(sizeof(Fleet_Event_ABB)==0x68);
static_assert(offsetof(Fleet_Map_Value_ABB, Values)==0x18);
static_assert(offsetof(Fleet_Map_Value_ABB, Values)+offsetof(Fleet_Dwords_ABB, Capacity)==0x2c);
static_assert(offsetof(Fleet_Persistent_ABB, Map)==0x40);
static_assert(offsetof(Fleet_AI_ABB, Plan)==0x68);
static_assert(offsetof(Fleet_Mode_ABB, Objects)==0x18);
static_assert(offsetof(Fleet_List_ABB, Count)==0x68);
static_assert(offsetof(Fleet_Link_ABB, Next)==8);
static_assert(offsetof(Fleet_Link_ABB, Member)==0x18);
static_assert(offsetof(Fleet_Control_Record_ABB, Control)==0x50);
static_assert(offsetof(Fleet_Controller_ABB, Controller)==0x38);
void* Fleet_Component_ABB(Fleet_Target_ABB* object, std::uint32_t id) {
    // signature from call site: 0x1406484d1/4f3/582/5b9/6a3/6ba: rcx receiver, edx component; rax read.
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,id);
}
std::int32_t Fleet_Mode_Kind_ABB(void* mode) {
    // signature from call site 0x1406483d0/3f2/7ff: rcx only; eax compared.
    return (*static_cast<std::int32_t(***)(void*)>(mode))[0xe0/8](mode);
}
Fleet_Player_ABB* Fleet_Player_ABB_Get(Fleet_Task_ABB* task) { return reimpl::original<Fleet_Player_ABB*(*)(void*)>(0x1405f7020)(task->Plan->Owner); }
Fleet_Mode_ABB* Fleet_Mode_ABB_Get() { return static_cast<Fleet_Mode_ABB*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0)); }
}
namespace leaf {
void Resolve_Fleet_Target_ABB(void* object) {
    auto* self=static_cast<Fleet_Task_ABB*>(object);
    auto* child=Get_Target_Child_Value_UB(self->Plan->Owner);
    struct Child_ABB { std::uint8_t Prefix[0x28]; void* Owner; }; struct Owner_ABB { std::uint8_t Prefix[0x34]; std::int32_t Id; };
    static_assert(offsetof(Child_ABB,Owner)==0x28); static_assert(offsetof(Owner_ABB,Id)==0x34);
    void* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),static_cast<Owner_ABB*>(static_cast<Child_ABB*>(child)->Owner)->Id);
    auto* successor=static_cast<Fleet_Mode_ABB*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),mode));
    auto* planet=self->Planet;
    if(Fleet_Mode_Kind_ABB(mode)==2 && successor) planet=static_cast<Fleet_Target_ABB*>(collision::Find_Object_By_Id(successor->Objects,*static_cast<std::uint32_t*>(Get_Item_470_If_Count_Positive_Entry(successor->Objects))));
    else if(Fleet_Mode_Kind_ABB(mode)==1 && successor) planet=static_cast<Fleet_Target_ABB*>(collision::Find_Object_By_Id(successor->Objects,*static_cast<std::uint32_t*>(Get_Head_If_Count_Entry(successor->Objects))));
    if(self->Plan->Owner->Policy->Replace || self->Type->Special) {
        auto* player=Fleet_Player_ABB_Get(self);
        auto* list=static_cast<Fleet_Record_List_ABB*>(Record72_At_Index_Entry(Fleet_Mode_ABB_Get()->Objects,player->Id));
        for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
            auto* target=node->Member?reinterpret_cast<Fleet_Target_ABB*>(reinterpret_cast<std::uint8_t*>(node->Member)-0x18):nullptr;
            if(!target || GameObject_Get_Effective_Type_OV(target)!=self->Type) continue;
            auto* proxy=target->Parent; bool remove=!proxy;
            if(proxy) { if(Fleet_Component_ABB(proxy,4)) { proxy=proxy->Parent; if(!proxy) remove=true; }
                if(!remove) remove=!Fleet_Component_ABB(proxy,3) || proxy!=planet || self->Type->Special;
            }
            if(remove) { Destroy_Object_ZI(target,1); break; }
        }
    }
    for(std::int32_t i=0;i<Fleet_Mode_ABB_Get()->Objects->Count;++i) {
        auto* item=static_cast<Fleet_Target_ABB*>(Cached_List_Element_At_Entry(Fleet_Mode_ABB_Get()->Objects,i));
        if(item && item->Has_Team!=-1) Erase_Node_By_Key_Entry(Fleet_Component_ABB(item,3),reinterpret_cast<std::uint64_t>(self->Type));
    }
    void* component=Fleet_Component_ABB(planet,6);
    auto* target=static_cast<Fleet_Target_ABB*>(Create_Constructed_Object_AAC(component,self->Type,planet,Fleet_Player_ABB_Get(self)->Id));
    if(!target) { self->State=7;self->Complete=1;return; }
    for(auto tag:{0x5f,0x60,0x5b,0x5c}) if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(self->Type),tag,-1)) { self->State=8;self->Complete=1;return; }
    bool fleet=target->Type==Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Fleet_Type_Name);
    if(!fleet && target->Parent && Fleet_Component_ABB(target->Parent,3)) {
        auto* team=Fleet_Component_ABB(planet,3);
        if(team && First_Eligible_Team_Object_Is_Hostile_CC(team,planet)) { self->State=7;self->Complete=1;return; }
        Fleet_Event_ABB event,source;
        Construct_FleetManagementEvent_Entry(&event);
        struct Target_Id50_ABB { std::uint8_t Prefix[0x50];std::uint32_t Id; }; static_assert(offsetof(Target_Id50_ABB,Id)==0x50);
        const auto target_id=static_cast<Target_Id50_ABB*>(static_cast<void*>(target))->Id;
        const auto planet_id=static_cast<Target_Id50_ABB*>(static_cast<void*>(planet))->Id;
        Set_Object_Reference_Ids(&event,planet_id,0x3fffff,target_id,4,0,0x3fffff,0x3fffff);
        event.Player=Fleet_Player_ABB_Get(self)->Id; FleetManagementEvent_Execute_AAU(&event);
        Record100_Copy_Entry(&event,Construct_FleetManagementEvent_Entry(&source));
        ::engine::modes::Destroy_Indices(&source.Targets);
        Set_Object_Reference_Ids(&event,planet_id,0x3fffff,target_id,0,0,0x3fffff,0x3fffff);
        event.Player=Fleet_Player_ABB_Get(self)->Id; FleetManagementEvent_Execute_AAU(&event);
        ::engine::modes::Destroy_Indices(&event.Targets);
        fleet=true;
    }
    if(fleet) { auto* state=target->Parent && target->Has_Parent_Fleet!=-1?target->Parent->Fleet:target->Fleet; if(state)state->Enabled=0; }
    if(!Fleet_Mode_Kind_ABB(mode)||!successor) { Resolve_Target_State_UK(self,target);return; }
    if(fleet)target=*target->Fleet->Members;
    auto* player=Fleet_Player_ABB_Get(self); Fleet_Iterator_ABB iterator;
    auto** result=static_cast<void**>(Find_Element_Iterator_By_Key_Entry(player->Map,&iterator,reinterpret_cast<std::uint64_t>(Fleet_Mode_ABB_Get())));
    auto* control=static_cast<Fleet_Control_Record_ABB*>(*static_cast<void**>(*result));
    auto* receiver=control->Control->Controller;
    // signature from call site 0x140648877: rcx receiver, rdx target, no result read.
    (*static_cast<void(***)(void*,void*)>(receiver))[0x98/8](receiver,target);
    struct Target_Id50_ABB { std::uint8_t Prefix[0x50]; std::uint32_t Id; }; static_assert(offsetof(Target_Id50_ABB,Id)==0x50);
    const auto id=static_cast<Target_Id50_ABB*>(static_cast<void*>(target))->Id;
    auto* persistent=static_cast<Fleet_Persistent_ABB*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),mode));
    auto player_id=Fleet_Player_ABB_Get(self)->Id; Fleet_Iterator_ABB out;
    auto* values=*static_cast<Fleet_Map_Value_ABB**>(Insert_Persistent_Units_QP(persistent->Map,&out,&player_id));
    const auto old_count=values->Values.Count;
    const auto capacity=static_cast<std::int32_t>(values->Values.Capacity<<1)>>1;
    if(old_count>=capacity) foundation::set_dword_vector_capacity(&values->Values,capacity+(capacity/10<10?10:capacity/10),0,1);
    values->Values.Data[values->Values.Count]=id;++values->Values.Count;
    Assign_AI_Plan_Slot_Index_CW(static_cast<Fleet_AI_ABB*>(self->Plan->Owner->AI)->Plan,old_count,self->Type);
    self->State=8;self->Complete=1;
}
REIMPL_REPLACE(0x140648370, leaf::Resolve_Fleet_Target_ABB);
}

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
namespace {
struct Connect_State_ABB {
    std::uint8_t Active, Network, Flag, Ready;
    std::uint32_t Start, Attempts, Status, Phase, Mode, Session, Progress, Count, Pending, Unknown34, Settings;
};
static_assert(offsetof(Connect_State_ABB,Active)==0);static_assert(offsetof(Connect_State_ABB,Network)==1);
static_assert(offsetof(Connect_State_ABB,Flag)==2);static_assert(offsetof(Connect_State_ABB,Ready)==3);
static_assert(offsetof(Connect_State_ABB,Start)==4);static_assert(offsetof(Connect_State_ABB,Attempts)==8);
static_assert(offsetof(Connect_State_ABB,Status)==0xc);static_assert(offsetof(Connect_State_ABB,Phase)==0x10);
static_assert(offsetof(Connect_State_ABB,Mode)==0x14);static_assert(offsetof(Connect_State_ABB,Session)==0x18);
static_assert(offsetof(Connect_State_ABB,Progress)==0x1c);static_assert(offsetof(Connect_State_ABB,Count)==0x20);
static_assert(offsetof(Connect_State_ABB,Pending)==0x24);static_assert(offsetof(Connect_State_ABB,Unknown34)==0x28);
struct Connect_Config_ABB { std::uint8_t Prefix[0x214];std::uint32_t Mode;std::uint8_t Gap[0x128];std::int32_t Session; };
static_assert(offsetof(Connect_Config_ABB,Mode)==0x214);static_assert(offsetof(Connect_Config_ABB,Session)==0x340);
String_ABB Connect_Name_ABB(const char* bytes,std::uint64_t size) {
    String_ABB name;name.Pointer=static_cast<char*>(game_stl::Game_New(32));name.Size=size;name.Capacity=31;
    std::memcpy(name.Pointer,bytes,size+1);return name;
}
void Move_Connect_Text_ABB(game_stl::WString* destination,game_stl::WString* source) {
    if(destination!=source) {game_stl::Tidy(destination);std::memcpy(destination,source,sizeof(*source));source->Size=0;source->Capacity=7;source->Buffer[0]=0;}
}
}
namespace leaf {
void Open_Multiplayer_Connect_ABB(std::int32_t kind,std::uint8_t flag) {
    auto* state=reimpl::at<Connect_State_ABB>(0x140a62010);
    auto* manager=engine::ui::Primary_GUI_Field<void,0>();
    auto& id=*reimpl::at<std::int32_t>(0x140a118f8);
    if(state->Active==1 && engine::ui::Find_Visible_Dialog_By_Id(manager,id))return;
    auto name=Connect_Name_ABB("IDD_MP_CONNECT_DIALOG",0x15);
    id=Create_Named_Dialog_UZ(manager,&name,reimpl::at<void>(0x1400c9900),0,1,1.0f,1);game_stl::Tidy(&name);
    name=Connect_Name_ABB("IDC_DIALOG_CLOSE_BUTTON",0x17);Set_Gadget_Visible_NY(manager,id,reinterpret_cast<const std::string*>(&name),0);game_stl::Tidy(&name);
    name=Connect_Name_ABB("IDC_LAN_CANCEL_BUTTON",0x15);Invoke_Named_Control_Slot12_RD(manager,id,reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
    auto time=engine::timing::Clock_Ticks();
    *reimpl::at<std::int32_t>(0x140a118fc)=kind;
    state->Start=time-engine::timing::Clock_Origin();
    state->Attempts=0;state->Active=1;state->Status=0;state->Phase=0;state->Pending=0;state->Ready=0;
    Assign_String_TA(reimpl::at<void>(0x140a11928),"",0);
    Reset_Players_And_Colors_AAP(::players::Alternate_Field<void>(),0);
    Reset_Shift_Table_Owner_KK(engine::simulation::Synchronizer_Field<void,0x0>());
    OutgoingEventQueueClass_Clear_ME(events::Outgoing_Field<void>());
    Clear_Queue_Owner_TH(events::Scheduled_Field<void,0x0>());
    *reimpl::at<std::uint32_t>(0x140a61e7c)=0;*engine::modes::Manager_Field<std::uint32_t,0x80>()=1;
    Shutdown_Script_Globals_ZB();Reset_Lua_Debugger_RB();
    *engine::modes::Manager_Field<std::uint32_t,0xe0>()=*reimpl::at<std::uint8_t>(0x140a61aaf)?Resolve_Changed_Name_CB(events::Scheduled_Field<void,0x0>(),reimpl::at<const std::string>(0x140a10bc0)):Query_Perf_Counter_Low();
    state->Flag=flag;state->Network=0;state->Session=0;state->Progress=0;state->Count=0;
    name=Connect_Name_ABB("IDC_NAT_PROGRESS_BAR",0x14);
    engine::ui::Set_Named_Progressbar_Progress(manager,id,&name,0.0f);game_stl::Tidy(&name);
    if(state->Network)Clear_Connections_QD(net::Primary_Connections());
    else if(*reimpl::at<void*>(0x140a7c4f8))Drain_Keyed_Queue_OU(*reimpl::at<void*>(0x140a7c4f8));
    state->Mode=0;state->Unknown34=0;
    auto* first=reimpl::at<game_stl::WString>(0x140a11948);auto* second=reimpl::at<game_stl::WString>(0x140a119c0);
    first->Size=0;const_cast<wchar_t*>(first->c_str())[0]=0;second->Size=0;const_cast<wchar_t*>(second->c_str())[0]=0;
    *reimpl::at<std::int32_t>(0x140a11900)=-1;
    if(kind==4) {
        auto get=[](){return static_cast<Connect_Config_ABB*>(static_cast<void*>(engine::steam::Get_Lobby()));};
        game_stl::WString local;
        auto* result=reimpl::original<game_stl::WString*(*)(void*,void*)>(0x14006e210)(get(),&local);
        Move_Connect_Text_ABB(first,result);game_stl::Tidy(&local);
        state->Mode=reimpl::original<std::uint32_t(*)(void*)>(0x140070800)(get());
        state->Unknown34=get()->Mode;
        result=reimpl::original<game_stl::WString*(*)(void*,void*)>(0x14006e1c0)(get(),&local);
        Move_Connect_Text_ABB(second,result);game_stl::Tidy(&local);
        *reimpl::at<std::int32_t>(0x140a11900)=get()->Session;
        Assign_Internet_Players_WP(reimpl::at<void>(0x140a119a8),Merge_Internet_Player_Lists_UW(get()));
    }
}
REIMPL_REPLACE(0x1400c7680, leaf::Open_Multiplayer_Connect_ABB);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Production_Type_ABB { std::uint8_t Prefix[0xf0];std::int32_t Id;std::uint8_t Gap[0x4c];game_stl::WString Name;std::uint8_t Gap2[0x16c0];String_ABB Icon; };
static_assert(offsetof(Production_Type_ABB,Id)==0xf0);static_assert(offsetof(Production_Type_ABB,Name)==0x140);static_assert(offsetof(Production_Type_ABB,Icon)==0x1820);
struct Production_Item_ABB { Production_Type_ABB* Type;float Cost;std::uint8_t Padding[4]; };static_assert(sizeof(Production_Item_ABB)==0x10);
struct Production_Panel_ABB {std::uint8_t Prefix[0x28c0];game_stl::Vector<Production_Item_ABB> Items;std::uint8_t Gap[8];void* Panel;};
static_assert(offsetof(Production_Panel_ABB,Items)==0x28c0);static_assert(offsetof(Production_Panel_ABB,Panel)==0x28e0);
struct Production_Credits_ABB {std::uint8_t Prefix[0x70];float Credits;};static_assert(offsetof(Production_Credits_ABB,Credits)==0x70);
struct Production_Control_ABB {void** Vtable;std::uint8_t Prefix[0x98];std::uint32_t Id;};static_assert(offsetof(Production_Control_ABB,Id)==0xa0);
template<class R,class... A> R Panel_Call_ABB(void* receiver,std::uint32_t slot,A... args) {return reinterpret_cast<R(*)(void*,A...)>((*static_cast<void***>(receiver))[slot])(receiver,args...);}
void* Production_Control_ABB_Get(std::int32_t id) {return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
void Production_Flag_ABB(void* receiver,std::uint32_t slot,std::uint32_t flag){Panel_Call_ABB<void>(receiver,slot,flag);}
}
namespace leaf {
void Refresh_Production_Panel_ABB(void* object) {
    auto* self=static_cast<Production_Panel_ABB*>(object);if(!self->Panel)return;
    void* panel=Production_Control_ABB_Get(0x242);if(!panel)return;
    const auto credits=_mm_cvttss_si32(_mm_set_ss(static_cast<Production_Credits_ABB*>(Current_Pointer(::players::Primary_Field<void>()))->Credits+0.5f));
    for(std::uint32_t i=0;i<self->Items.size();++i) {
        void* icon=Production_Control_ABB_Get(i+0x246);if(!icon)continue;
        if(!self->Items.First[i].Type) {
            // signature from call site 0x1403ede06/15: rcx receiver, dl flag (the first call), edx flag (the second).
            Panel_Call_ABB<void>(icon,0x80/8,std::uint8_t{1});Panel_Call_ABB<void>(icon,0x78/8,std::uint8_t{1});continue;
        }
        String_ABB image;Copy_String_Construct(&image,&self->Items.First[i].Type->Icon);
        // signature from call site 0x1403ede53: rcx receiver, rdx text, r8d zero.
        Panel_Call_ABB<void>(icon,0xa0/8,image.Size?image.c_str():"i_button_temporary.tga",std::uint32_t{0});
        Production_Flag_ABB(icon,0x78/8,0);
        Set_Pointer_Slot_RX(icon,reinterpret_cast<void*>(static_cast<std::intptr_t>(self->Items.First[i].Type->Id)),0);
        Set_Pointer_Slot_RX(icon,reinterpret_cast<void*>(static_cast<std::uintptr_t>(i)),1);
        void* cost_control=Production_Control_ABB_Get(i+0x25e);
        game_stl::WString cost;cost.Pointer=nullptr;cost.Size=0;cost.Capacity=7;
        const auto price=_mm_cvttss_si32(_mm_set_ss(self->Items.First[i].Cost+0.5f));
        Format_Wide_String_TZ(&cost,L"$ %d",price);
        // signature from call site 0x1403edef5: rcx receiver, rdx WString, r8b line, r9d zero.
        Panel_Call_ABB<void>(cost_control,0x148/8,&cost,std::uint8_t{1},std::uint32_t{0});Production_Flag_ABB(cost_control,0x78/8,0);
        void* label=Production_Control_ABB_Get(i+0x252);
        const auto& source=self->Items.First[i].Type->Name;
        game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=0;
        if(source.Size<8){std::memcpy(text.Buffer,source.c_str(),16);text.Capacity=7;}
        else {auto capacity=source.Size|7;if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text,capacity+1));std::memmove(text.Pointer,source.c_str(),source.Size*2+2);text.Capacity=capacity;}
        text.Size=source.Size;
        engine::text::Owned_Wide_Lines lines;
        auto* size=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(label));
        // signature from call site 0x1403edfe5: rcx, rdx text, xmm2 width (r8 is the vtable scratch), r9d height, stack output.
        Panel_Call_ABB<void>(label,0x1c8/8,&text,size[0],_mm_cvttss_si32(_mm_set_ss(size[1])),lines.Storage());
        Panel_Call_ABB<void>(label,0x148/8,lines.Vector,std::uint8_t{1},std::uint32_t{0});
        auto* second=lines.ActiveCount>1?lines.Vector+1:nullptr;
        Panel_Call_ABB<void>(label,0x148/8,second,std::uint32_t{0},std::uint32_t{0});Production_Flag_ABB(label,0x78/8,0);
        const bool disabled=credits<price;
        if(disabled)Panel_Call_ABB<void>(icon,0x80/8,std::uint8_t{1});else Production_Flag_ABB(icon,0x80/8,0);
        float color[4];const std::uint32_t shade=disabled?0x80:0xff;
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,shade,shade,shade,0xff);
        // signature from call site 0x1403ee078/113: rcx receiver, rdx color.
        Panel_Call_ABB<void>(icon,2,color);
        // signature from call site 0x1403ee097/b8/d9 and 132/153/174: rcx, edx/r8d RGB, r9b blue, byte alpha and line on stack.
        Panel_Call_ABB<void>(cost_control,0x128/8,shade,shade,static_cast<std::uint8_t>(shade),std::uint8_t{0xff},std::uint8_t{1});
        Panel_Call_ABB<void>(label,0x128/8,shade,shade,static_cast<std::uint8_t>(shade),std::uint8_t{0xff},std::uint8_t{1});
        Panel_Call_ABB<void>(label,0x128/8,shade,shade,static_cast<std::uint8_t>(shade),std::uint8_t{0xff},std::uint8_t{0});

        game_stl::Tidy(&text);game_stl::Tidy(&cost);game_stl::Tidy(&image);
    }
    for(auto id=static_cast<std::int32_t>(self->Items.size())+0x252;id<0x25e;++id){
        void* control=Production_Control_ABB_Get(id-12);if(!control)continue;
        Panel_Call_ABB<void>(control,0x80/8,std::uint8_t{1});Panel_Call_ABB<void>(control,0x78/8,std::uint8_t{1});
        control=Production_Control_ABB_Get(id);if(!control)continue;Panel_Call_ABB<void>(control,0x78/8,std::uint8_t{1});
        control=Production_Control_ABB_Get(id+12);if(control)Panel_Call_ABB<void>(control,0x78/8,std::uint8_t{1});
    }
    auto rows=(static_cast<std::int32_t>(self->Items.size())-1)/2;if(rows<0)rows=0;if(rows>5)rows=5;
    // signature from call site 0x1403ee399: rcx receiver, edx rows.
    Panel_Call_ABB<void>(panel,0x300/8,static_cast<std::uint32_t>(rows));
    Matrix_ABB transform={{{1,0,0,0},{0,1,0,static_cast<float>(5-rows)*43.0f},{0,0,1,0}}};
    for(auto id:{0x244,0x245})if(auto* control=static_cast<Production_Control_ABB*>(Production_Control_ABB_Get(id))){const auto key=control->Id;leaf::Forward_Index_Flag_To_Sub_C8_Entry(panel,static_cast<std::int32_t>(key),1);leaf::Store_Record_Via_Field_C8_R(panel,std::bit_cast<std::int32_t>(key),&transform);}
}
REIMPL_REPLACE(0x1403edd00, leaf::Refresh_Production_Panel_ABB);
}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include <intrin.h>
namespace {
struct Combat_Selection_ABB {std::uint8_t Prefix[0x3d];std::uint8_t Space,Scale;std::uint8_t Gap[0x79];void* Ground;std::uint8_t Gap2[0xb0];void* Air;};
static_assert(offsetof(Combat_Selection_ABB,Space)==0x3d);static_assert(offsetof(Combat_Selection_ABB,Scale)==0x3e);static_assert(offsetof(Combat_Selection_ABB,Ground)==0xb8);static_assert(offsetof(Combat_Selection_ABB,Air)==0x170);
struct Combat_Budget_ABB {std::uint8_t Prefix[8];double Ground;std::uint8_t Gap[0x10];double Space;};
static_assert(offsetof(Combat_Budget_ABB,Ground)==8);static_assert(offsetof(Combat_Budget_ABB,Space)==0x20);
struct Combat_Object_ABB {void** Vtable;std::uint8_t Prefix[0x4c];std::uint32_t Parent_Id,Player;std::uint8_t Gap[0x23c];void* Type;std::uint8_t Gap2[0x90];std::uint8_t Killer;std::uint8_t Gap3[4];std::int8_t Team;std::uint8_t Gap4;std::int8_t Parent_Fleet;};
static_assert(offsetof(Combat_Object_ABB,Parent_Id)==0x54);static_assert(offsetof(Combat_Object_ABB,Player)==0x58);static_assert(offsetof(Combat_Object_ABB,Type)==0x298);static_assert(offsetof(Combat_Object_ABB,Killer)==0x330);static_assert(offsetof(Combat_Object_ABB,Team)==0x335);static_assert(offsetof(Combat_Object_ABB,Parent_Fleet)==0x337);
struct Combat_Player_Config_ABB {std::uint8_t Prefix[0x20a8];std::uint8_t Auto;};static_assert(offsetof(Combat_Player_Config_ABB,Auto)==0x20a8);
struct Combat_Player_ABB {std::uint8_t Prefix[0x68];Combat_Player_Config_ABB* Config;std::uint8_t Gap[0x14];std::uint32_t Category;std::uint8_t Gap2[0x2d8];void* Map;};
static_assert(offsetof(Combat_Player_ABB,Config)==0x68);static_assert(offsetof(Combat_Player_ABB,Category)==0x84);static_assert(offsetof(Combat_Player_ABB,Map)==0x360);
struct Combat_Type_ABB {std::uint8_t Prefix[0x67];std::uint8_t Special;std::uint8_t Gap[0x838];std::uint32_t Owner;std::uint8_t Gap2[0xb4];void** Children;std::int32_t Child_Count;};
static_assert(offsetof(Combat_Type_ABB,Special)==0x67);static_assert(offsetof(Combat_Type_ABB,Owner)==0x8a0);static_assert(offsetof(Combat_Type_ABB,Children)==0x958);static_assert(offsetof(Combat_Type_ABB,Child_Count)==0x960);
struct Combat_Entry_ABB {std::uint8_t Prefix[0x58];void* Entry;};static_assert(offsetof(Combat_Entry_ABB,Entry)==0x58);
struct Combat_Flags_ABB {std::uint8_t Prefix[0x3a2];std::uint8_t Flags;};static_assert(offsetof(Combat_Flags_ABB,Flags)==0x3a2);
struct Thread_Epoch_ABB {std::uint8_t Prefix[0xd4];std::int32_t Epoch;};static_assert(offsetof(Thread_Epoch_ABB,Epoch)==0xd4);
void Combat_Release_ABB(void* value){if(value)Panel_Call_ABB<void>(value,1);}
void Combat_Addref_ABB(void* value){if(value)Panel_Call_ABB<void>(value,0);}
struct Survivor_Selection_ABB {
    game_stl::Vector<void*> Values{};
    ~Survivor_Selection_ABB(){for(auto* p=Values.First;p!=Values.Last;++p)Combat_Release_ABB(*p);game_stl::Free_Storage(&Values);}
};
void Combat_Append_ABB(game_stl::Vector<void*>* values,void** item){if(values->Last==values->End)leaf::Insert_Combatant_Vector_TB(values,values->Last,item);else{*values->Last=*item;Combat_Addref_ABB(*item);++values->Last;}}
void Combat_Clear_Flag_ABB(void* value){if(Panel_Call_ABB<void*>(value,0x178/8)){auto* flags=static_cast<Combat_Flags_ABB*>(Panel_Call_ABB<void*>(value,0x178/8));flags->Flags&=0xdf;}}
}
namespace leaf {
bool Select_Combat_Survivors_ABB(void* object,void* input,void* budget_pointer,void** preserved,std::uint8_t filter,std::int32_t layer,void** killer) {
    auto* self=static_cast<Combat_Selection_ABB*>(object);auto* values=static_cast<game_stl::Vector<void*>*>(input);auto** budgets=static_cast<Combat_Budget_ABB**>(budget_pointer);
    const float scale=*engine::config::Game_Constants_Field<float,0x158c>();const bool space=self->Space!=0;bool preserved_rejected=false;
    auto amount=[&]()->double&{return space?(*budgets)->Space:(*budgets)->Ground;};
    if(self->Scale)amount()=static_cast<double>(*engine::config::Game_Constants_Field<float,0x11ec8>())*amount();
    // Per-call owning scratch replaces the original guarded reference vector.
    // Normal transfer below keeps surviving references in values; unwind also
    // releases any references staged before a failed survivor operation.
    Survivor_Selection_ABB scratch;auto* selected=&scratch.Values;
    while(values->First!=values->Last){
        bool special=false;std::int32_t index=-1;std::uint32_t scanned=0;
        for(;scanned<values->size();++scanned){
            // signature from call site 0x14060a24a: rcx receiver, edx scan index, rax read.
            auto* candidate=static_cast<Combat_Object_ABB*>(Panel_Call_ABB<void*>(values->First[scanned],0x170/8,scanned));
            if(candidate){if(Find_Selectable_In_Hierarchy_VM(candidate,nullptr)){index=static_cast<std::int32_t>(scanned);break;}if(Panel_Call_ABB<void*>(candidate,2,std::uint32_t{0x5f})){special=true;index=static_cast<std::int32_t>(scanned);break;}}
        }
        if(index==-1)index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(values->size())-1);
        auto* target=static_cast<Combat_Object_ABB*>(Panel_Call_ABB<void*>(values->First[index],0x170/8));
        void* temporary=values->First[index];Combat_Addref_ABB(temporary);
        auto* type=static_cast<Combat_Type_ABB*>(Choose_Combat_Type_PC(self,&temporary));
        auto* player=::players::Native_Index_Lookup<Combat_Player_ABB*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),target->Player);
        bool rejected=false,consumed=false;
        if(self->Space && target->Parent_Fleet!=-1)goto retain;
        if(filter && !player->Config->Auto && target->Team==-1)rejected=true;
        else if(Has_Super_Category_NF(type)==1){
            if(filter && (layer?self->Ground:self->Air)){
                rejected=true;
                // The original compares against the scan index, which can differ from the random index.
                if(*preserved==values->First[scanned] && *preserved){Combat_Release_ABB(*preserved);*preserved=nullptr;}
            }
        }else if(filter && target->Team!=-1){
            void* team=Panel_Call_ABB<void*>(target,2,std::uint32_t{3});
            if(*killer)target->Killer=static_cast<Combat_Object_ABB*>(Panel_Call_ABB<void*>(*killer,0x170/8))->Player&0xff;
            Append_Object_Records_TW(self,target);Update_Production_Owner_VX(team,target,0,nullptr);Process_Owner_Pending_RW(team,target);
            if(!self->Space)Remove_Contained_From_Object_AAS(team,target);
            consumed=true;
        }else if(filter && special)rejected=true;
        else {
            const bool standalone=target->Parent_Id==0x3fffff;
            if(standalone && leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(target->Type),0x5c,-1) && self->Scale){
                reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140373f40)(type,player->Category);
            }else{
                const auto category=player->Category;
                const auto count=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140373f40)(type,category);
                if(standalone)for(std::int32_t i=0;i<count;++i)if(void* child=Category_Value_With_Fallback_BZ(type,category,i)){
                    const auto quantity=Find_Tier_Value_BW(type,category,child);const auto cost=Get_Type_Scaled_Value_MC(child);
                    const double remaining=amount()-static_cast<double>(cost*static_cast<float>(quantity));amount()=remaining>0.0?remaining:0.0;
                }
            }
            rejected=true;
            void* team=Panel_Call_ABB<void*>(target,2,std::uint32_t{3});
            if(team){
                if(self->Space){
                    auto* replacement=static_cast<Combat_Type_ABB*>(Find_Affordable_Upgrade_Type_TV(team,target,0,static_cast<float>(amount()),scale));
                    if(replacement!=type){if(*killer)target->Killer=static_cast<Combat_Object_ABB*>(Panel_Call_ABB<void*>(*killer,0x170/8))->Player&0xff;Update_Production_Owner_VX(team,target,replacement?replacement->Owner:0,replacement);}
                    if(!replacement){consumed=true;rejected=false;}
                    else{auto* current=*budgets;const float cost=Get_Type_Scaled_Value_MC(replacement);(space?current->Space:current->Ground)-=static_cast<double>(cost);rejected=false;}
                }else rejected=false;
            }else{
                auto* current=*budgets;
                const float cost=Get_Type_Scaled_Value_MC(type);
                if((space?current->Space:current->Ground)-static_cast<double>(cost*scale)>0.0){
                    current=*budgets;const float actual=Get_Type_Scaled_Value_MC(type);auto* after=*budgets;
                    (space?current->Space:current->Ground)-=static_cast<double>(actual);
                    auto& remaining=space?after->Space:after->Ground;remaining=remaining>0.0?remaining:0.0;rejected=false;
                }
            }
        }
        if(!self->Scale && player &&  ::players::Control_Source_Present<bool, void*>(player))if(auto* entry=static_cast<Combat_Entry_ABB*>(Find_Current_Global_Child_ST(player->Map,0))){
            if(type->Child_Count>0){auto* child=static_cast<Combat_Type_ABB*>(type->Children[1]);if(!child->Special)type=child;}
            reimpl::original<void(*)(void*,void*,std::uint8_t)>(0x14058a9a0)(entry->Entry,type,!rejected&&!consumed);
        }
        if(rejected){
            if(*preserved==values->First[index])preserved_rejected=true;
            else{Combat_Clear_Flag_ABB(values->First[index]);
                // signature from call site 0x14060a7ca: rcx combatant, edx 1, xmm2 large delay, r9 killer.
                Panel_Call_ABB<void>(values->First[index],0x120/8,std::uint32_t{1},(0x1.bc16d6p+59f),*killer);
                Append_Object_Records_TW(self,Panel_Call_ABB<void*>(values->First[index],0x170/8));
            }
        }else if(!consumed){
retain:
            Combat_Append_ABB(selected,&values->First[index]);
        }
        auto* end=values->Last;auto* destination=values->First+index;
        for(auto* source=destination+1;source!=end;++source){if(source!=destination){Combat_Release_ABB(*destination);*destination=*source;Combat_Addref_ABB(*source);}destination=source;}
        end=values->Last;Combat_Release_ABB(end[-1]);end[-1]=nullptr;--values->Last;
    }
    if(values!=selected)Assign_Reference_Vector_SO(values,selected->First,selected->Last);
    auto* end=selected->Last;auto* begin=selected->First;const auto count=end-begin;
    if(count){for(auto* item=begin;item!=end;++item){Combat_Release_ABB(*item);*item=nullptr;}selected->Last=begin;}
    if(!count && !filter && *preserved){Combat_Append_ABB(values,preserved);Combat_Release_ABB(*killer);*killer=nullptr;return true;}
    if(count && *preserved && preserved_rejected){Combat_Clear_Flag_ABB(*preserved);Panel_Call_ABB<void>(*preserved,0x120/8,std::uint32_t{1},(0x1.bc16d6p+59f),*killer);Append_Object_Records_TW(self,Panel_Call_ABB<void*>(*preserved,0x170/8));}
    Combat_Release_ABB(*killer);*killer=nullptr;return count!=0;
}
REIMPL_REPLACE(0x14060a140, leaf::Select_Combat_Survivors_ABB);
}

#include "game/core/debug.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
namespace {
struct Remap_Faction_ABB {String_ABB Name;std::uint8_t Prefix[0xe8];std::uint8_t Neutral;std::uint8_t Gap[0x26f];String_ABB AI_Name;};
static_assert(offsetof(Remap_Faction_ABB,Neutral)==0x108);static_assert(offsetof(Remap_Faction_ABB,AI_Name)==0x378);
struct Remap_Player_ABB {std::uint8_t Prefix[0x18];void* Reference;std::uint8_t Gap[8];game_stl::WString Name;std::uint8_t Gap2[4];std::int32_t Id;std::uint8_t Gap3[0x18];Remap_Faction_ABB* Faction;std::uint8_t Gap4[0x112];std::uint8_t AI;std::uint8_t Gap5[0x1dd];void* Adjustment;std::uint8_t Gap6[0x38];void* Weapons;std::uint8_t Gap7[0x14];std::int32_t Level;};
static_assert(offsetof(Remap_Player_ABB,Reference)==0x18);static_assert(offsetof(Remap_Player_ABB,Name)==0x28);static_assert(offsetof(Remap_Player_ABB,Id)==0x4c);static_assert(offsetof(Remap_Player_ABB,Faction)==0x68);static_assert(offsetof(Remap_Player_ABB,AI)==0x182);static_assert(offsetof(Remap_Player_ABB,Adjustment)==0x360);static_assert(offsetof(Remap_Player_ABB,Weapons)==0x3a0);static_assert(offsetof(Remap_Player_ABB,Level)==0x3bc);
struct Remap_Players_ABB {game_stl::Vector<Remap_Player_ABB*> Players;Dynamic_Pointers_ABB Raw;std::uint32_t Extra;};
static_assert(offsetof(Remap_Players_ABB,Raw)==0x18);static_assert(offsetof(Remap_Players_ABB,Extra)==0x30);
struct Remap_Type_ABB {std::uint8_t Prefix[0x3b];std::uint8_t Can_Neutral,No_Neutral;std::uint8_t Gap[0xbb];String_ABB Name;};
static_assert(offsetof(Remap_Type_ABB,Can_Neutral)==0x3b);static_assert(offsetof(Remap_Type_ABB,No_Neutral)==0x3c);static_assert(offsetof(Remap_Type_ABB,Name)==0xf8);
struct Remap_Abilities_ABB {std::uint8_t Prefix[8];std::uint8_t Abilities[0x18];};static_assert(offsetof(Remap_Abilities_ABB,Abilities)==8);
struct Remap_Object_ABB {std::uint8_t Prefix[0x50];std::uint32_t Id;std::uint8_t Gap[4];std::int32_t Player;std::uint8_t Gap2[0xa4];Remap_Abilities_ABB* Abilities;std::uint8_t Gap3[0x190];Remap_Type_ABB* Type;std::uint8_t Gap4[0x103];std::uint8_t Flags;};
static_assert(offsetof(Remap_Object_ABB,Id)==0x50);static_assert(offsetof(Remap_Object_ABB,Player)==0x58);static_assert(offsetof(Remap_Object_ABB,Abilities)==0x100);static_assert(offsetof(Remap_Object_ABB,Type)==0x298);static_assert(offsetof(Remap_Object_ABB,Flags)==0x3a3);
struct Remap_World_ABB {std::uint8_t Prefix[0x18];Fleet_List_ABB* Objects;std::uint8_t Gap[0x280];void* Tactical;};
static_assert(offsetof(Remap_World_ABB,Objects)==0x18);static_assert(offsetof(Remap_World_ABB,Tactical)==0x2a0);
struct Remap_Change_ABB {Remap_Object_ABB* Object;std::int32_t Player;std::uint8_t Padding[4];};static_assert(sizeof(Remap_Change_ABB)==16);
Remap_World_ABB* Remap_World_ABB_Get(){return *engine::modes::Manager_Field<Remap_World_ABB*,0x38>();}
std::int32_t Remap_Hardpoints_ABB(void* object){return gameobject::Hardpoint_Count(object);}
void Remap_Destroy_Players_ABB(Remap_Players_ABB& players){
    engine::players::Install_Player_Vector(&players.Raw,0x1408159c8);
    if(players.Raw.Data){if(players.Raw.Capacity&0x80000000U){auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,players.Raw.Data);}else game_stl::Game_Delete(players.Raw.Data,0);players.Raw.Data=nullptr;players.Raw.Capacity&=0x80000000U;players.Raw.Count=0;}
    if(players.Players.First){for(auto* p=players.Players.First;p!=players.Players.Last;++p)if(*p){
        // signature from call site 0x140295ba7/ca5: rcx is the +0x18 reference member; no return read.
        Panel_Call_ABB<void>(&(*p)->Reference,1);
    }game_stl::Free_Storage(&players.Players);}
}
}
namespace leaf {
void Remap_Players_And_Objects_ABB(void* object,void* input,std::uint8_t preserve_relations){
    auto* self=static_cast<Remap_Players_ABB*>(object);
    Remap_Players_ABB defaults;defaults.Players={nullptr,nullptr,nullptr};engine::players::Install_Player_Vector(&defaults.Raw,0x1408159c8);defaults.Raw.Data=nullptr;defaults.Raw.Count=0;defaults.Raw.Capacity=0;defaults.Extra=0;
    {::players::Required_Players_Override selection(nullptr);Create_Default_Players_AAP(&defaults,0);}
    game_stl::Vector<Remap_Faction_ABB*> factions={nullptr,nullptr,nullptr};
    const auto default_count=static_cast<std::int32_t>(defaults.Players.size());if(default_count)Grow_Zero_Qwords_SW(&factions,static_cast<std::uint64_t>(static_cast<std::int64_t>(default_count)));
    for(std::int64_t i=0;i<default_count;++i){
        if(i<defaults.Raw.Count){auto* player=static_cast<Remap_Player_ABB*>(defaults.Raw.Data[i]);const auto id=player->Id;factions.First[id]=player?player->Faction:nullptr;}
        else {
            // Preserve the original absolute-address load at 0x140295070 (not an image address).
            const auto id=*reinterpret_cast<volatile const std::int32_t*>(std::uintptr_t{0x4c});factions.First[id]=nullptr;
        }
    }
    Remap_Players_ABB actual;actual.Players={nullptr,nullptr,nullptr};engine::players::Install_Player_Vector(&actual.Raw,0x1408159c8);actual.Raw.Data=nullptr;actual.Raw.Count=0;actual.Raw.Capacity=0;actual.Extra=0;
    if(input){Copy_Reference_Collections_ST(&actual,input);Reset_Players_And_Colors_AAP(input,0);}else Rebuild_Lobby_Players_UZ(&actual);
    auto allocation_count=static_cast<std::uint64_t>(static_cast<std::int64_t>(Remap_World_ABB_Get()->Objects->Count));
    const auto bytes=allocation_count>UINT64_MAX/16?UINT64_MAX:allocation_count*16;
    auto* changes=reimpl::original<Remap_Change_ABB*(*)(std::uint64_t)>(0x140769c9c)(bytes);
    if(changes)for(std::uint64_t i=0;i<allocation_count;++i){changes[i].Object=nullptr;changes[i].Player=0;}
    std::int32_t change_count=0;Fleet_Dwords_ABB removed;removed.Vtable=nullptr;removed.Data=nullptr;removed.Count=0;removed.Capacity=0x80000000U;
    auto remove=[&](std::uint32_t id){const auto capacity=static_cast<std::int32_t>(removed.Capacity<<1)>>1;if(removed.Count>=capacity)foundation::set_dword_vector_capacity(&removed,capacity+(capacity/10<10?10:capacity/10),0,1);removed.Data[removed.Count++]=id;};
    const auto count=Remap_World_ABB_Get()->Objects->Count;
    for(std::int32_t i=0;i<count;++i){
        auto* target=static_cast<Remap_Object_ABB*>(Cached_List_Element_At_Entry(Remap_World_ABB_Get()->Objects,i));if(!target || (target->Flags&1))continue;
        const auto old_id=target->Player;
        if(old_id<0 || old_id>=static_cast<std::int32_t>(factions.size())){remove(target->Id);continue;}
        auto* faction=factions.First[old_id];if(!faction){remove(target->Id);continue;}
        auto* log_faction=&faction->Name;Remap_Player_ABB* owner=nullptr;
        for(std::int32_t j=0;j<actual.Raw.Count;++j){auto* player=static_cast<Remap_Player_ABB*>(actual.Raw.Data[j]);if(player->Faction==faction){if(player)owner=player;break;}}
        if(!owner && target->Type->Can_Neutral && !target->Type->No_Neutral){
            for(std::int32_t j=0;j<static_cast<std::int32_t>(actual.Players.size());++j){auto* player=actual.Players.First[j];if(player->Faction && player->Faction->Neutral && player){owner=player;log_faction=static_cast<String_ABB*>(First_Element_With_Flag_108((&engine::factions::Primary())));break;}}
        }
        if(!owner){remove(target->Id);Debug_Printf("Obj%d (%s) being removed. There is no player of the required faction (%s) to own this object.\012",target->Id,target->Type->Name.c_str(),faction->Name.c_str());continue;}
        for(std::int32_t j=0;j<Remap_Hardpoints_ABB(target);++j)if(auto* point=Vector_Element_Or_Null(target,j))Set_Hardpoint_Special_Ability_ZM(point,0);
        if(target->Abilities)Detach_Object_Abilities_NM(target->Abilities->Abilities);
        if(old_id==owner->Id)Debug_Printf("Obj%d (%s) is already owned by the correct player (ID: %d Faction: %s Name: %S)\012",target->Id,target->Type->Name.c_str(),old_id,log_faction->c_str(),owner->Name.c_str());
        else{changes[change_count].Object=target;changes[change_count].Player=owner->Id;++change_count;Debug_Printf("Obj%d (%s) remapped from default player ID %d to actual player ID %d (%s)\012",target->Id,target->Type->Name.c_str(),old_id,owner->Id,owner->Faction->Name.c_str());}
    }
    Copy_Reference_Collections_ST(self,&actual);Reset_Players_And_Colors_AAP(&actual,0);
    if(preserve_relations)Update_Player_Relations_SZ(self);else Reset_Player_Relations_SP(self);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(self->Players.size());++i){
        auto* player=self->Players.First[i];if(player->AI){Set_AI_Player_Name_AAB(player,&player->Faction->AI_Name);player=self->Players.First[i];if(player->Adjustment)Change_Player_Adjustment_AAA(player->Adjustment,player->Level);}
        if(!self->Players.First[i]->Weapons){self->Players.First[i]->Weapons=engine::players::credits::Create(self->Players.First[i]->Id);}
    }
    for(std::int32_t i=0;i<removed.Count;++i)Remove_Object_By_Id_AAG(Remap_World_ABB_Get()->Objects,removed.Data[i]);
    for(std::int32_t i=0;i<change_count;++i)Change_Object_Owner_ZH(changes[i].Object,changes[i].Player,&defaults);
    game_stl::Game_Delete(changes,0);
    const auto refreshed_count=Remap_World_ABB_Get()->Objects->Count;
    for(std::int32_t i=0;i<refreshed_count;++i)if(auto* target=Cached_List_Element_At_Entry(Remap_World_ABB_Get()->Objects,i))Forward_Child_Then_Slot(target);
    if(Remap_World_ABB_Get()->Tactical){engine::modes::fog::Release(Remap_World_ABB_Get()->Tactical);Capture_Active_Mode_Object_MM(Remap_World_ABB_Get()->Tactical);}
    Refresh_List_Visibility_VZ(Remap_World_ABB_Get()->Objects);
    const auto ability_count=Remap_World_ABB_Get()->Objects->Count;
    for(std::int32_t i=0;i<ability_count;++i)if(auto* target=static_cast<Remap_Object_ABB*>(Cached_List_Element_At_Entry(Remap_World_ABB_Get()->Objects,i))){if(target->Abilities)Initialize_Special_Abilities_ZM(target->Abilities->Abilities,target,0,1,Remap_World_ABB_Get());for(std::int32_t j=0;j<Remap_Hardpoints_ABB(target);++j)if(auto* point=Vector_Element_Or_Null(target,j))Set_Hardpoint_Special_Ability_ZM(point,1);}
    Create_Player_Space_Weapons_ZV(self);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(self->Players.size());++i)if(auto* player=self->Players.First[i]){Set_Technology_Level_YD(player,1,0,0);Update_Player_Population_QD(player);}
    if(removed.Data){if(removed.Capacity&0x80000000U){auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,removed.Data);}else game_stl::Game_Delete(removed.Data,0);}
    Remap_Destroy_Players_ABB(actual);if(factions.First)game_stl::Free_Storage(&factions);Remap_Destroy_Players_ABB(defaults);
}
REIMPL_REPLACE(0x140294fa0, leaf::Remap_Players_And_Objects_ABB);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include <bit>
#include <cmath>
namespace {
struct Attack_Object_ABB;
struct Attack_Point_Type_ABB {std::uint8_t Prefix[0x48];std::uint32_t Kind;std::uint8_t Gap;std::uint8_t Destructible;};
struct Attack_Point_ABB {std::uint8_t Prefix[0x18];std::int32_t Index;std::uint8_t Gap[4];Attack_Point_Type_ABB* Type;float Health;};
struct Attack_Render_ABB {std::uint8_t Prefix[0x1c4];std::int32_t Model,Instance;std::uint8_t Gap[0x24];void* Queue;};
struct Attack_Type_ABB {std::uint8_t Prefix[0x9e];std::uint8_t Chase;std::uint8_t Gap[5];std::uint8_t Immobile;};
struct Attack_State_ABB {std::uint8_t Prefix[8];Attack_Object_ABB* Target;Attack_Point_ABB* Point;std::int32_t Mode;std::uint8_t Gap[0x6c];void* Aim;std::uint8_t Gap2[0x65];std::uint8_t Flag;std::uint8_t Gap3[0x4a];std::uint8_t Turning;std::uint8_t Gap4[7];Attack_Object_ABB* Previous;};
struct Attack_Object_ABB {void** Vtable;std::uint8_t Prefix[0x50];std::int32_t Player;std::uint8_t Gap[0x1c];float Position[3],Heading[3];std::uint8_t Gap2[0x18];Attack_Render_ABB* Render;std::uint8_t Gap3[0x40];Attack_State_ABB* State;std::uint8_t Gap4[0x1a0];Attack_Type_ABB* Type;std::uint8_t Gap5[0x10];Attack_Object_ABB* Proxy;std::uint8_t Gap6[0x18];Hardpoint_List_ABB* Points;std::uint8_t Gap7[0x5b];std::int8_t Locomotion;std::uint8_t Gap8[0x10];std::int8_t Tilt;std::uint8_t Gap9[3];std::int8_t Has_Proxy;std::uint8_t Gap10[0x57];std::uint8_t Flags,Flags2;std::uint8_t Gap11[5];std::uint8_t Dead;std::uint8_t Gap12[0xc];std::uint8_t Disabled;};
struct Attack_Behavior_ABB {void** Vtable;std::uint8_t Prefix[0x20];Attack_Object_ABB* Owner;};
struct Attack_Mode_ABB {void** Vtable;std::uint8_t Prefix[0x30];void* Selection;};
struct Attack_Order_ABB {std::uint64_t A,B;std::uint32_t C,D,X,Y,Z,Kind;Attack_Object_ABB* Target;Attack_Point_ABB* Point;std::uint64_t E,F;std::uint32_t G,Mask,H,Value,I,J,Flags;};
struct Attack_Queued_ABB {std::uint8_t Prefix[0x18];std::uint8_t Vector[0x30];std::int32_t Kind;};
static_assert(offsetof(Attack_Point_Type_ABB,Kind)==0x48);static_assert(offsetof(Attack_Point_Type_ABB,Destructible)==0x4d);
static_assert(offsetof(Attack_Point_ABB,Index)==0x18);static_assert(offsetof(Attack_Point_ABB,Type)==0x20);static_assert(offsetof(Attack_Point_ABB,Health)==0x28);
static_assert(offsetof(Attack_Render_ABB,Model)==0x1c4);static_assert(offsetof(Attack_Render_ABB,Instance)==0x1c8);static_assert(offsetof(Attack_Render_ABB,Queue)==0x1f0);
static_assert(offsetof(Attack_Type_ABB,Chase)==0x9e);static_assert(offsetof(Attack_Type_ABB,Immobile)==0xa4);
static_assert(offsetof(Attack_State_ABB,Target)==8);static_assert(offsetof(Attack_State_ABB,Point)==0x10);static_assert(offsetof(Attack_State_ABB,Mode)==0x18);static_assert(offsetof(Attack_State_ABB,Aim)==0x88);static_assert(offsetof(Attack_State_ABB,Flag)==0xf5);static_assert(offsetof(Attack_State_ABB,Turning)==0x140);static_assert(offsetof(Attack_State_ABB,Previous)==0x148);
static_assert(offsetof(Attack_Object_ABB,Player)==0x58);static_assert(offsetof(Attack_Object_ABB,Position)==0x78);static_assert(offsetof(Attack_Object_ABB,Heading)==0x84);static_assert(offsetof(Attack_Object_ABB,Render)==0xa8);static_assert(offsetof(Attack_Object_ABB,State)==0xf0);static_assert(offsetof(Attack_Object_ABB,Type)==0x298);static_assert(offsetof(Attack_Object_ABB,Proxy)==0x2b0);static_assert(offsetof(Attack_Object_ABB,Points)==0x2d0);static_assert(offsetof(Attack_Object_ABB,Locomotion)==0x333);static_assert(offsetof(Attack_Object_ABB,Tilt)==0x344);static_assert(offsetof(Attack_Object_ABB,Has_Proxy)==0x348);static_assert(offsetof(Attack_Object_ABB,Flags)==0x3a0);static_assert(offsetof(Attack_Object_ABB,Flags2)==0x3a1);static_assert(offsetof(Attack_Object_ABB,Dead)==0x3a7);static_assert(offsetof(Attack_Object_ABB,Disabled)==0x3b4);
static_assert(offsetof(Attack_Behavior_ABB,Owner)==0x28);static_assert(offsetof(Attack_Mode_ABB,Selection)==0x38);
static_assert(offsetof(Attack_Order_ABB,Kind)==0x24);static_assert(offsetof(Attack_Order_ABB,Target)==0x28);static_assert(offsetof(Attack_Order_ABB,Point)==0x30);static_assert(offsetof(Attack_Order_ABB,Mask)==0x4c);static_assert(offsetof(Attack_Order_ABB,Flags)==0x60);
static_assert(offsetof(Attack_Queued_ABB,Vector)==0x18);static_assert(offsetof(Attack_Queued_ABB,Kind)==0x48);
Attack_Mode_ABB* Attack_Mode_ABB_Get(){return *engine::modes::Manager_Field<Attack_Mode_ABB*,0x38>();}
bool Attack_Stationary_ABB(void* self){
    // signature from call site 0x140633b79/3e52/40ca/424c/4438/4733: rcx only, al read.
    return Panel_Call_ABB<bool>(self,0x108/8);
}
void Attack_Set_State_ABB(void* self,std::uint32_t state){
    // signature from call site 0x140633ca7 and 0x140634346/350/370/4773/47ad: rcx receiver, edx state.
    Panel_Call_ABB<void>(self,0xf8/8,state);
}
void Attack_Stop_ABB(void* self,std::uint8_t reset){
    // signature from call site 0x14063435d/475f/47c9: rcx receiver, dl flag.
    Panel_Call_ABB<void>(self,0xd8/8,reset);
}
void Attack_Assign_ABB(void* self,void* target,void* point,std::uint32_t flag,std::uint8_t stationary){
    // signature from call site 0x140633c2a/3dce/3f75/4055: rcx, rdx target, r8 point, r9 flag, stack byte.
    Panel_Call_ABB<void>(self,0xd0/8,target,point,flag,stationary);
}
void* Attack_Component_ABB(Attack_Object_ABB* self,std::uint32_t id){
    // signature from call site 0x140633cc9/3d3d/42d6/4478/4521/46b5: rcx receiver, edx component id.
    return Panel_Call_ABB<void*>(self,2,id);
}
bool Attack_Valid_ABB(void* self,void* target,void* point){
    // signature from call site 0x140633bf4/3d84: rcx, rdx target, r8 point, al read.
    return Panel_Call_ABB<bool>(self,0x160/8,target,point);
}
bool Attack_Blocked_ABB(void* self,void* target,void* point){
    // signature from call site 0x140633c0b/3da0: rcx, rdx target, r8 point, al read.
    return Panel_Call_ABB<bool>(self,0x168/8,target,point);
}
Attack_Point_ABB* Attack_Point_ABB_Get(void* object,std::int32_t index){return static_cast<Attack_Point_ABB*>(leaf::Vector_Element_Or_Null(object,index));}
bool Attack_Point_Alive_ABB(Attack_Point_ABB* point){return !point->Type || point->Type->Destructible!=1 || !(0.0f>=point->Health);}
void Attack_Set_Points_ABB(Attack_Object_ABB* object,void* target,void* point,bool null_check){for(std::int32_t i=0;i<(object->Points?object->Points->Count:0);++i){auto* item=Attack_Point_ABB_Get(object,i);if(null_check&&!item)continue;if(item->Type->Kind-5U<6)leaf::Set_Target_State_KR(item,target,point);}}
}
namespace leaf {
std::uint32_t Update_Attack_Target_ABB(void* object,void* owner,std::uint32_t frame){
    auto* self=static_cast<Attack_Behavior_ABB*>(object);auto* unit=static_cast<Attack_Object_ABB*>(owner);auto* state=unit->State;
    if(!state)return 0x80650002U;
    namespace trace=engine::application::space_trace;
    const auto decision=[&](const char* reason){
        if(trace::active)
            std::fprintf(stderr,"Fork ion attack: frame=%u actor=%u target=%u reason=%s mode=%d\n",
                frame,trace::Id(owner),trace::Id(state->Target),reason,state->Mode);
    };
    decision("enter");
    if(trace::active && state->Target)
        std::fprintf(stderr,"Fork ion selected point: frame=%u actor=%u target=%u point=%d\n",
            frame,trace::Id(owner),trace::Id(state->Target),state->Point?state->Point->Index:-1);
    Clear_Pending_Record_Entry(self);
    auto* render=unit->Render;if(unit->Proxy && unit->Proxy->Has_Proxy!=-1)render=unit->Proxy->Render;
    if(!Attack_Stationary_ABB(self) && render && render->Queue){
        std::int32_t index=-1;auto* target=static_cast<Attack_Object_ABB*>(Find_Queued_Target_CF(render->Queue,&index,0));
        if(target && reimpl::original<std::uint32_t(*)(void*)>(0x1405680b0)(target)){
            auto* point=index>=0?Attack_Point_ABB_Get(target,index):nullptr;
            if(Attack_Valid_ABB(self,target,point)&&!Attack_Blocked_ABB(self,target,point)){Attack_Assign_ABB(self,target,point,1,1);Attack_Set_Points_ABB(unit,target,point,true);}
        }
    }
    if(!state->Target){
        // signature from call site 0x140633c95: rcx receiver, eax read.
        if(Panel_Call_ABB<std::uint32_t>(self,0xf0/8))Attack_Set_State_ABB(self,0);
        Attack_Component_ABB(unit->Proxy?unit->Proxy:unit,0x12);
        if(unit->Flags2&0x10)return 0x650000;
        float rating=-1.0f;void* point=nullptr;std::uint8_t flag=0;
        void* target=Choose_Order_Target_AAS(self,frame,&point,&flag,&rating);if(!target)return 0x650000;
        if(unit->Proxy && unit->Proxy->Has_Proxy!=-1){auto* group=Attack_Component_ABB(unit->Proxy,0x16);gameobject::Set_Team_Flag_45(group,flag);Group_Set_Target_RP(group,target,point?static_cast<Attack_Point_ABB*>(point)->Index:-1);}
        else Attack_Assign_ABB(self,target,point,flag,0);
    }else{
        auto* target=state->Target;
        const char* stop=nullptr;
        if(target->Dead)stop="dead";
        else if(target->Disabled)stop="disabled";
        else if(target->Flags&0x42)stop="flags";
        else if(leaf::Timeout_Check_Field_2BC_Entry(target)&&!unit->Type->Immobile)stop="timeout";
        else if(!Is_Unit_Ability_Enabled_VU(unit,5,1)){
            const trace::Scoped_Grid_Query sample(frame,owner,state->Target);
            if(Check_Mode_Grid_Points_PC(Attack_Mode_ABB_Get(),unit->Player,state->Target,1))stop="grid";
        }
        if(stop){
            decision(stop);
            Attack_Stop_ABB(self,state->Target==state->Previous);return 0x650000;
        }
        if(!Attack_Stationary_ABB(self)){
            target=state->Target;float range=1e18f;std::int32_t reason=0;
            bool valid=Validate_Attack_Target_WL(self,target,&range,&reason);
            const bool moving=Is_Recently_Moving_Hierarchy_VM(self->Owner);
            const bool hidden=moving&&GameModeClass_Grid_Point_OJ(Attack_Mode_ABB_Get(),target->Player,self->Owner->Position,1);
            if(hidden)valid=false;
            const bool fits=Recovery_Cost_Fits_PB(self,target);
            const bool keep=valid&&(fits||range==1.0f);
            if(engine::simulation::random_observer){
                const auto id=[](const void* p){return *reinterpret_cast<const std::uint32_t*>(static_cast<const char*>(p)+0x50);};
                std::fprintf(stderr,"Fork ion retain: frame=%u actor=%u target=%u moving=%u hidden=%u valid=%u reason=%d fits=%u range=%.9g keep=%u\n",
                    frame,id(unit),id(target),unsigned(moving),unsigned(hidden),unsigned(valid),reason,unsigned(fits),range,unsigned(keep));
            }
            if(!keep){float rating=-1.0f;void* point=nullptr;std::uint8_t flag=0;void* candidate=Choose_Order_Target_AAS(self,frame,&point,&flag,&rating);if(candidate && candidate!=target && (!valid||Prefer_Target_AAG(self,candidate,rating,target,range)))Attack_Assign_ABB(self,candidate,point,0,0);}
        }
        if((!state->Point || (state->Point->Type&&state->Point->Type->Destructible==1&&0.0f>=state->Point->Health)) && render&&render->Queue){
            std::int32_t index=-1;auto* queued_target=static_cast<Attack_Object_ABB*>(Find_Queued_Target_CF(render->Queue,&index,-1));if(!queued_target)queued_target=state->Target;
            auto* point=index!=-1?Attack_Point_ABB_Get(queued_target,index):nullptr;
            if(!point||!Attack_Point_Alive_ABB(point))point=static_cast<Attack_Point_ABB*>(Find_Preferred_Attachment_NE(queued_target,unit));
            if(point){const auto stationary=Attack_Stationary_ABB(self);Attack_Assign_ABB(self,queued_target,point,state->Flag,stationary);Attack_Set_Points_ABB(unit,queued_target,point,false);}
        }
    }
    const bool valid=Attack_Valid_ABB(self,state->Target,state->Point)&&!Attack_Blocked_ABB(self,state->Target,state->Point);
    bool changed=false;
    if(render && state->Target && !(state->Target->Flags&2) && Attack_Stationary_ABB(self) && !valid && render->Queue){
        const auto previous=state->Point?state->Point->Index:-1;std::int32_t index=-1;void* target=Find_Queued_Target_CF(render->Queue,&index,0);
        changed=!target || (target!=state->Target && target!=state->Target->Proxy) || index!=previous;
    }
    std::uint8_t selected=0;if(Attack_Mode_ABB_Get()->Selection)selected=reimpl::original<std::uint8_t(*)(void*,void*)>(0x1404944e0)(Attack_Mode_ABB_Get()->Selection,unit);
    if(changed){
        auto* mode=Attack_Mode_ABB_Get();if(!mode)return 0x650000;
        // signature from call site 0x14063416a: rcx receiver, rax read.
        void* system=Panel_Call_ABB<void*>(mode,0x228/8);if(!system)return 0x650000;
        void* coordinator=Create_Movement_Coordinator_UA(system);if(!coordinator)return 0x650000;
        Remove_Object_From_Coordinators_NM(system,unit);
        // signature from call site 0x1406341a7: rcx receiver, rdx object, r8d zero.
        Panel_Call_ABB<void>(coordinator,3,unit,std::uint32_t{0});
        Attack_Order_ABB order;order.A=0;order.B=0;order.C=0;order.D=0;order.X=0x5d5e0b6b;order.Y=0x5d5e0b6b;order.Z=0x5d5e0b6b;order.Kind=3;
        order.Target=state->Target->Proxy;if(!order.Target||order.Target->Has_Proxy==-1)order.Target=state->Target;order.Point=state->Point;order.E=0;order.F=0;order.G=0;order.Mask=0x3f;order.H=0;order.Value=0x5d5e0b6b;order.I=0;order.J=0;order.Flags=0x1000001;
        Set_Movement_Destination_ZL(coordinator,&order);
    }else if(state->Target && !(state->Target->Flags&2) && !Attack_Stationary_ABB(self) && !selected && render&&render->Queue){
        std::int32_t index=-1;void* target=Find_Queued_Target_CF(render->Queue,&index,-1);void* point=index!=-1?Attack_Point_ABB_Get(target,index):nullptr;
        if(target!=state->Target||point!=state->Point){auto* proxy=unit->Proxy;void* movement=Attack_Component_ABB(proxy&&proxy->Has_Proxy!=-1?proxy:unit,1);if(movement){
            // signature from call site 0x1406342ec: rcx receiver, rdx target, r8 attachment.
            Panel_Call_ABB<void>(movement,0x260/8,state->Target,state->Point);
        }}
    }
    if(valid){
        if(!state->Target)Attack_Set_State_ABB(self,0);
        else{
            if(!state->Aim)Attack_Set_State_ABB(self,4);
            else if(reimpl::original<std::uint8_t(*)(void*,void*)>(0x140631cc0)(state->Aim,state->Target)==1)Attack_Set_State_ABB(self,Set_Aiming_Target_Object_PY(state->Aim,state->Target)?4:3);
            else {decision("aim");Attack_Stop_ABB(self,1);}
            if(state->Target){
                bool moving=GameObjectClass_Has_Active_Orders_OI(unit);float heading[3]={unit->Heading[0],unit->Heading[1],unit->Heading[2]};
                if(moving&&Path_Has_Flag16_TA(unit)){
                    moving=false;auto* queued=static_cast<Attack_Queued_ABB*>(collision::Collision_Last_Ticket(render));
                    if(queued&&queued->Kind==5){float zero[3]={0,0,0},angles[3];auto* result=static_cast<float*>(Direction_To_Euler_BV(angles,zero,Vector52_Last_Tail_Or_Global(queued->Vector)));std::memcpy(heading,result,12);}
                }
                if((*engine::config::Game_Constants_Field<std::uint8_t,0x15d0>()||Attack_Stationary_ABB(self)||!unit->Points||!unit->Points->Count) && unit->Locomotion!=-1 && !moving){
                    void* locomotion=Attack_Component_ABB(unit,1);
                    // signature from call site 0x14063448d: rcx receiver only, al read.
                    if(locomotion&&!Panel_Call_ABB<bool>(locomotion,0x210/8)){
                        float position[3];if(state->Point){float buffer[3];auto* result=static_cast<float*>(Get_Attachment_Position_BU(state->Target,buffer,state->Point->Index));std::memcpy(position,result,12);}else std::memcpy(position,state->Target->Position,12);
                        float direction[3];Direction_To_Euler_BV(direction,unit->Position,position);
                        if(unit->Tilt!=-1)if(void* tilt=Attack_Component_ABB(unit,0x12))direction[2]=direction[2]+Choose_Tilt_Limit_JM(tilt,direction[2]-unit->Heading[2]);
                        float delta[3];Subtract_Euler_Once_CE(heading,delta,direction);
                        const float difference=std::fabs(::Wrap_Degrees_180(delta[2]));
                        if(difference>10.0f){state->Turning=1;const float radians=((3.1415927410125732f*2.0f)/360.0f)*direction[2];const auto exponent=std::bit_cast<std::uint32_t>(radians)&0x7f800000U;
                            float facing[3];facing[1]=exponent>0x1d000000?foundation::Sine(radians):radians;facing[0]=exponent>0x1d000000?foundation::Cosine(radians):1.0f;facing[2]=0;
                            // signature from call site 0x140634623: rcx receiver, rdx Vector3; rule 14, xmm1 is a stored temporary.
                            Panel_Call_ABB<void>(locomotion,0x218/8,facing);
                        }
                    }
                }
            }
        }
    }else{
        bool same_model=false;if(state->Target){auto* target_render=state->Target->Render;auto* unit_render=unit->Proxy?unit->Proxy->Render:unit->Render;same_model=target_render&&unit_render&&unit_render->Model!=-1&&unit_render->Model==target_render->Model&&unit_render->Instance==target_render->Instance;}
        if(gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(static_cast<void*>(unit)))){
            void* movement=Attack_Component_ABB(self->Owner->Proxy,1);
            if(movement){auto* mode=Attack_Mode_ABB_Get();const auto kind=mode?Fleet_Mode_Kind_ABB(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
                // signature from call site 0x1406346e8: rcx receiver, al read.
                if(kind==2||Panel_Call_ABB<bool>(movement,0x230/8))unit=self->Owner->Proxy;
            }
        }
        bool queued=false;if(unit->Render)queued=!unit->Render->Queue||Find_Queued_Target_CF(unit->Render->Queue,nullptr,-1)==state->Target;
        if(!Attack_Stationary_ABB(self)&&!same_model&&!queued){if(!selected){decision("queue");Attack_Stop_ABB(self,state->Target==state->Previous);}}
        else Attack_Set_State_ABB(self,2);
    }
    if(state->Mode==4 && state->Target && state->Target==state->Previous && state->Target->Type->Chase)Attack_Set_State_ABB(self,2);
    return 0x650000;
}
REIMPL_REPLACE(0x140633ae0, leaf::Update_Attack_Target_ABB);
}
