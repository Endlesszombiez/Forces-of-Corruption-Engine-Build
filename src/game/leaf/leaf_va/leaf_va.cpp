#include "game/modes/land_search.hpp"
#include "game/application/development_session.hpp"
#include <string>
#include "game/saves/space_schedules.hpp"
#include <cstdio>
#include "game/events/ev_a/invade_event.hpp"
#include "game/net/local_addresses.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/lua/script/movement_status.hpp"
#include "game/modes/space_entry_formations.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/render/game_scene.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_fc/leaf_api_fc.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/players/color_lookup.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/modes/resources.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/ime_locale_indicator.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/ui/control_images.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/ui/custom_image.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/net/nat_utility.hpp"
#include "game/net/primary_network.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include <windows.h>
#include <intrin.h>
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>
#include <cwchar>

namespace {
// Dialog resource token list; 0x1401dcf90 reads this payload at node+0x10.
struct Token_VA {
    Token_VA* Next;
    Token_VA* Previous;
    std::int32_t Kind;
    std::uint32_t Padding;
    game_stl::String Text;
    std::int32_t Number;
    std::uint8_t Flag;
};
static_assert(offsetof(Token_VA, Next) == 0);
static_assert(offsetof(Token_VA, Kind) == 0x10);
static_assert(offsetof(Token_VA, Text) == 0x18);
static_assert(offsetof(Token_VA, Number) == 0x38);
static_assert(offsetof(Token_VA, Flag) == 0x3c);
// Common GUI control prefix, evidenced by assignments in resource parser.
struct Dialog_Control_VA {
    void* Vtable;
    std::int32_t Identifier;
    std::uint32_t Padding;
    game_stl::String Name;
    std::int32_t Type;
    std::int32_t Pixels[4];
    float Normalized[4];
    std::uint32_t Padding54;
    game_stl::WString Caption;
    std::uint8_t Padding78[0x28];
    std::uint8_t Pushlike;
};
static_assert(offsetof(Dialog_Control_VA, Identifier) == 8);
static_assert(offsetof(Dialog_Control_VA, Name) == 0x10);
static_assert(offsetof(Dialog_Control_VA, Type) == 0x30);
static_assert(offsetof(Dialog_Control_VA, Pixels) == 0x34);
static_assert(offsetof(Dialog_Control_VA, Normalized) == 0x44);
static_assert(offsetof(Dialog_Control_VA, Caption) == 0x58);
static_assert(offsetof(Dialog_Control_VA, Pushlike) == 0xa0);
struct Dialog_Owner_VA {
    std::uint8_t Padding[0xc8];
    game_stl::List Controls;
};
static_assert(offsetof(Dialog_Owner_VA, Controls) == 0xc8);
struct Control_Node_VA {
    Control_Node_VA* Next;
    Control_Node_VA* Previous;
    Dialog_Control_VA* Control;
};
static_assert(offsetof(Control_Node_VA, Control) == 0x10);
static_assert(sizeof(Control_Node_VA) == 0x18);
struct UPnP_Device_VA {
    game_stl::WString Name;
    std::uint8_t Padding[0x1b0];
};
static_assert(offsetof(UPnP_Device_VA, Name) == 0);
static_assert(sizeof(UPnP_Device_VA) == 0x1d0);
struct Named_Node_VA {
    std::uint8_t Padding[0x30];
    void* Value;
};
static_assert(offsetof(Named_Node_VA, Value) == 0x30);
struct Named_Owner_VA {
    std::uint8_t Padding[0x48];
    void* Hash_State;
    Named_Node_VA* Sentinel;
};
static_assert(offsetof(Named_Owner_VA, Hash_State) == 0x48);
static_assert(offsetof(Named_Owner_VA, Sentinel) == 0x50);
struct Hash_Result_VA { void* First; Named_Node_VA* Found; };
static_assert(offsetof(Hash_Result_VA, Found) == 8);
static_assert(sizeof(Hash_Result_VA) == 0x10);
// UnitMovementBlockStatus, RTTI at 0x1408bda38/0x1408bdae8.
struct Movement_Status_VA {
    void* Vtable;
    std::uint8_t Padding08[0x20];
    void* User;
    std::uint8_t Listener[0x18];
    void* Unit;
};
static_assert(offsetof(Movement_Status_VA, User) == 0x28);
static_assert(offsetof(Movement_Status_VA, Listener) == 0x30);
static_assert(offsetof(Movement_Status_VA, Unit) == 0x48);
struct Formation_List_VA {
    void* Vtable;
    game_stl::Vector<void*> Formations;
    std::int32_t Mode;
    std::uint32_t Next_Identifier;
};
static_assert(offsetof(Formation_List_VA, Formations) == 8);
static_assert(offsetof(Formation_List_VA, Mode) == 0x20);
static_assert(offsetof(Formation_List_VA, Next_Identifier) == 0x24);
struct Diagnostic_Source_VA { std::uint8_t Padding[0x20]; std::uint8_t Enabled; };
static_assert(offsetof(Diagnostic_Source_VA, Enabled) == 0x20);
struct Diagnostics_Manager_VA {
    std::uint8_t Padding00[0x18];
    std::uint8_t Source_Map[0x10];
    std::uint32_t Line_Count;
    std::uint8_t Padding2c[0x74];
    std::uint8_t Enabled;
};
static_assert(offsetof(Diagnostics_Manager_VA, Source_Map) == 0x18);
static_assert(offsetof(Diagnostics_Manager_VA, Line_Count) == 0x28);
static_assert(offsetof(Diagnostics_Manager_VA, Enabled) == 0xa0);
struct Diagnostic_Link_VA { std::uint32_t Line; std::uint32_t Padding; void* Source; };
static_assert(offsetof(Diagnostic_Link_VA, Line) == 0);
static_assert(offsetof(Diagnostic_Link_VA, Source) == 8);
struct Named_Reference_Status_VA {
    std::uint8_t Padding[0x30];
    std::uint32_t State;
    std::uint32_t Padding34;
    std::uint64_t Reference;
    void* Named_Object;
    std::uint64_t Other_Reference;
    std::uint32_t Value;
};
static_assert(offsetof(Named_Reference_Status_VA, State) == 0x30);
static_assert(offsetof(Named_Reference_Status_VA, Reference) == 0x38);
static_assert(offsetof(Named_Reference_Status_VA, Named_Object) == 0x40);
static_assert(offsetof(Named_Reference_Status_VA, Other_Reference) == 0x48);
static_assert(offsetof(Named_Reference_Status_VA, Value) == 0x50);
struct Battle_Name_VA { std::uint8_t Padding[0x140]; game_stl::WString Name; };
static_assert(offsetof(Battle_Name_VA, Name) == 0x140);
struct Battle_Object_VA { std::uint8_t Padding[0x298]; Battle_Name_VA* Type; };
static_assert(offsetof(Battle_Object_VA, Type) == 0x298);
struct Record12_VA { std::uint32_t Key; std::int32_t State; std::uint32_t Value; };
static_assert(offsetof(Record12_VA, State) == 4);
struct Camera_Holder_VA { std::uint8_t Padding[0x40]; void* Camera; };
static_assert(offsetof(Camera_Holder_VA, Camera) == 0x40);
struct Scene_Controller_VA {
    std::uint8_t Padding00[0x90]; Camera_Holder_VA* Camera_Holder;
    std::uint8_t Padding98[0x108]; void* Global_Pair;
    std::uint8_t Padding1a8[0x178]; void* Destination; void* Source;
};
static_assert(offsetof(Scene_Controller_VA, Camera_Holder) == 0x90);
static_assert(offsetof(Scene_Controller_VA, Global_Pair) == 0x1a0);
static_assert(offsetof(Scene_Controller_VA, Destination) == 0x320);
static_assert(offsetof(Scene_Controller_VA, Source) == 0x328);
struct Scene_Flags_VA {
    std::uint8_t Padding00[0x210]; std::uint16_t Enabled_Pair;
    std::uint8_t Padding212[0x57]; std::uint8_t Active;
};
static_assert(offsetof(Scene_Flags_VA, Enabled_Pair) == 0x210);
static_assert(offsetof(Scene_Flags_VA, Active) == 0x269);
struct Text_Style_VA {
    std::uint8_t Padding[0x20]; void* Source; std::uint32_t Padding28;
    float Color[4]; std::uint8_t Padding3c[0x10]; std::uint8_t Image; std::uint8_t Flag;
};
static_assert(offsetof(Text_Style_VA, Source) == 0x20);
static_assert(offsetof(Text_Style_VA, Color) == 0x2c);
static_assert(offsetof(Text_Style_VA, Image) == 0x4c);
static_assert(offsetof(Text_Style_VA, Flag) == 0x4d);
struct Text_Control_VA {
    std::uint8_t Padding00[0x10]; game_stl::String Name;
    std::uint8_t Padding30[0x50]; std::int32_t* Dialog;
    std::uint8_t Padding88[0x10]; std::uint8_t Parent_Drawable[0x148];
    std::uint8_t Text_Drawable[0xf0]; game_stl::WString Text;
};
static_assert(offsetof(Text_Control_VA, Name) == 0x10);
static_assert(offsetof(Text_Control_VA, Dialog) == 0x80);
static_assert(offsetof(Text_Control_VA, Parent_Drawable) == 0x98);
static_assert(offsetof(Text_Control_VA, Text_Drawable) == 0x1e0);
static_assert(offsetof(Text_Control_VA, Text) == 0x2d0);
struct AI_Faction_VA { std::uint8_t Padding[0x68]; const game_stl::String* Name; };
static_assert(offsetof(AI_Faction_VA, Name) == 0x68);
struct AI_Player_Info_VA {
    std::uint8_t Padding[0x28]; AI_Faction_VA* Faction; const game_stl::String* Type_Name;
};
static_assert(offsetof(AI_Player_Info_VA, Faction) == 0x28);
static_assert(offsetof(AI_Player_Info_VA, Type_Name) == 0x30);
struct AI_Player_VA { std::uint8_t Padding[8]; AI_Player_Info_VA* Info; };
static_assert(offsetof(AI_Player_VA, Info) == 8);
struct Skirmish_Options_VA {
    std::uint32_t Credits;
    std::uint32_t Initial_Tech;
    std::uint32_t Maximum_Tech;
    std::uint32_t Autoresolve;
    std::uint8_t Other[16];
};
static_assert(sizeof(Skirmish_Options_VA) == 0x20);
static_assert(offsetof(Skirmish_Options_VA, Credits) == 0);
static_assert(offsetof(Skirmish_Options_VA, Initial_Tech) == 4);
static_assert(offsetof(Skirmish_Options_VA, Maximum_Tech) == 8);
static_assert(offsetof(Skirmish_Options_VA, Autoresolve) == 0xc);
struct Point52_VA { float Position[3]; std::uint8_t Padding[0x28]; };
static_assert(offsetof(Point52_VA, Position) == 0);
static_assert(sizeof(Point52_VA) == 0x34);
struct Path112_VA { std::uint8_t Padding[0x18]; game_stl::Vector<Point52_VA> Points; std::uint8_t Tail[0x40]; };
static_assert(offsetof(Path112_VA, Points) == 0x18);
static_assert(sizeof(Path112_VA) == 0x70);
struct Movement_Paths_VA {
    std::uint8_t Padding[0x138]; game_stl::Vector<Path112_VA> Paths;
    std::uint8_t Padding150[0xa0]; void* Order_Owner;
};
static_assert(offsetof(Movement_Paths_VA, Paths) == 0x138);
static_assert(offsetof(Movement_Paths_VA, Order_Owner) == 0x1f0);
struct Earthquake_State_VA {
    std::uint8_t Padding[8]; std::uint8_t Ability_Manager[0x28c];
    float Scale; std::uint32_t Padding298; float Radius; float Reciprocal_Radius;
    std::uint8_t Active; std::uint8_t Padding2a5[0x13]; std::int32_t Duration; std::uint32_t Elapsed;
};
static_assert(offsetof(Earthquake_State_VA, Ability_Manager) == 8);
static_assert(offsetof(Earthquake_State_VA, Scale) == 0x294);
static_assert(offsetof(Earthquake_State_VA, Radius) == 0x29c);
static_assert(offsetof(Earthquake_State_VA, Reciprocal_Radius) == 0x2a0);
static_assert(offsetof(Earthquake_State_VA, Active) == 0x2a4);
static_assert(offsetof(Earthquake_State_VA, Duration) == 0x2b8);
static_assert(offsetof(Earthquake_State_VA, Elapsed) == 0x2bc);
struct Earthquake_Object_VA {
    std::uint8_t Padding[0x78]; float Position[3]; std::uint8_t Padding84[0x24]; Movement_Paths_VA* Movement;
    std::uint8_t Paddingb0[0x40]; void* State; std::uint8_t Paddingf8[8]; Earthquake_State_VA* Earthquake;
};
static_assert(offsetof(Earthquake_Object_VA, Position) == 0x78);
static_assert(offsetof(Earthquake_Object_VA, Movement) == 0xa8);
static_assert(offsetof(Earthquake_Object_VA, State) == 0xf0);
static_assert(offsetof(Earthquake_Object_VA, Earthquake) == 0x100);
struct Earthquake_Ability_VA { std::uint8_t Padding[0x188]; float Radius; };
static_assert(offsetof(Earthquake_Ability_VA, Radius) == 0x188);
struct Ability_Record_VA { std::uint8_t Padding[0x28]; float Duration; };
static_assert(offsetof(Ability_Record_VA, Duration) == 0x28);
#pragma pack(push, 4)
struct Unit_Order_VA {
    float Position[3]; std::uint32_t Zero0c; std::uint64_t Zero10;
    std::uint32_t Sentinel18; std::uint32_t Sentinel1c; std::uint32_t Sentinel20; std::uint32_t Kind;
    std::uint64_t Target; std::uint64_t Zero30; std::uint64_t Zero38; std::uint64_t Zero40;
    std::uint32_t Zero48; std::uint64_t Mask; std::uint64_t Sentinel54; std::uint32_t Zero5c; std::uint32_t Flags;
    std::uint32_t Padding64;
};
#pragma pack(pop)
static_assert(sizeof(Unit_Order_VA) == 0x68);
static_assert(offsetof(Unit_Order_VA, Position) == 0);
static_assert(offsetof(Unit_Order_VA, Zero0c) == 0xc);
static_assert(offsetof(Unit_Order_VA, Zero10) == 0x10);
static_assert(offsetof(Unit_Order_VA, Sentinel18) == 0x18);
static_assert(offsetof(Unit_Order_VA, Sentinel1c) == 0x1c);
static_assert(offsetof(Unit_Order_VA, Sentinel20) == 0x20);
static_assert(offsetof(Unit_Order_VA, Kind) == 0x24);
static_assert(offsetof(Unit_Order_VA, Target) == 0x28);
static_assert(offsetof(Unit_Order_VA, Zero30) == 0x30);
static_assert(offsetof(Unit_Order_VA, Zero38) == 0x38);
static_assert(offsetof(Unit_Order_VA, Zero40) == 0x40);
static_assert(offsetof(Unit_Order_VA, Zero48) == 0x48);
static_assert(offsetof(Unit_Order_VA, Mask) == 0x4c);
static_assert(offsetof(Unit_Order_VA, Sentinel54) == 0x54);
static_assert(offsetof(Unit_Order_VA, Zero5c) == 0x5c);
static_assert(offsetof(Unit_Order_VA, Flags) == 0x60);
game_stl::String Make_String_VA(std::uintptr_t va, std::uint64_t length, bool assign) {
    game_stl::String text{};
    game_stl::Construct_Empty(&text);
    if (assign) leaf::Assign_String_TA(&text, reimpl::at<const char>(va), length);
    else {
        text.Capacity = length | 15ULL;
        text.Size = length;
        text.Pointer = static_cast<char*>(game_stl::Game_New(text.Capacity + 1));
        std::memcpy(text.Pointer, reimpl::at<const char>(va), length + 1);
    }
    return text;
}
void Set_Network_Text_VA(std::uintptr_t name_va, std::uint64_t length, void* text, bool assign) {
    auto name = Make_String_VA(name_va, length, assign);
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11b38), reinterpret_cast<const std::string*>(&name), text);
    game_stl::Tidy(&name);
}
void Set_Network_Localized_VA(std::uintptr_t name_va, std::uint64_t length, std::uintptr_t key_va, bool assign) {
    auto name = Make_String_VA(name_va, length, assign);
    void* text = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), reimpl::at<const char>(key_va));
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11b38), reinterpret_cast<const std::string*>(&name), text);
    game_stl::Tidy(&name);
}
void Network_Details_Button_VA(bool enable) {
    auto name = Make_String_VA(0x140816198, 0x17, true);
    if (enable) leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11b38), reinterpret_cast<const std::string*>(&name));
    else leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11b38), reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);
}
void Append_Control_VA(Dialog_Owner_VA* owner, Dialog_Control_VA* control) {
    auto* head = reinterpret_cast<Control_Node_VA*>(owner->Controls.Head);
    if (owner->Controls.Size == 0xaaaaaaaaaaaaaaaULL) {
        reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
    }
    auto* node = static_cast<Control_Node_VA*>(game_stl::Game_New(0x18));
    node->Control = control;
    ++owner->Controls.Size;
    node->Next = head;
    node->Previous = head->Previous;
    head->Previous = node;
    node->Previous->Next = node;
}
}
namespace leaf {
// Original name unknown. Switch destinations decoded from RVA table 0x1401dde00.
void Parse_Dialog_Control_Bounded_VA(void* context, void* owner_pointer, void* iterator_pointer,engine::gui::script::Token_Node* end) {
    auto* saved=*static_cast<engine::gui::script::Token_Node**>(iterator_pointer);
    auto* local=saved;void* output=iterator_pointer;iterator_pointer=&local;
    auto*& native=*static_cast<engine::gui::script::Token_Node**>(iterator_pointer);
    if(native && native->Next && native->Next->Next && native->Next->Next->Next && native->Next->Next->Next->Value.Kind==31) {
        Bind_Custom_Image_Production_Sound();
        engine::ui::Parse_Custom_Image_Control(*static_cast<engine::ui::Dialog*>(owner_pointer),native,end);
        *static_cast<engine::gui::script::Token_Node**>(output)=local;
        return;
    }

    auto* owner = static_cast<Dialog_Owner_VA*>(owner_pointer);
    auto** iterator = static_cast<Token_VA**>(iterator_pointer);
    std::string_view token;
    std::unique_ptr<void,engine::ui::RC_Control_Delete> owned;
    auto read_token = [&](bool advance) {
        if (advance) *iterator = (*iterator)->Next;
        Token_VA* node = *iterator;
        if(!node || reinterpret_cast<void*>(node)==end)throw std::invalid_argument("Truncated CONTROL declaration");
        const std::int32_t kind = node->Kind;
        token=std::string_view(node->Text.c_str(),node->Text.Size);
        return kind;
    };
    read_token(false);
    read_token(true);
    const auto caption=foundation::UTF8_To_Wide(token);
    read_token(true);
    const std::int32_t identifier=(*iterator)->Number;
    const std::string_view name=token;
    std::int32_t kind = read_token(true);
    auto initialize = [&](Dialog_Control_VA* control, std::int32_t type) {
        control->Type = type;
        control->Identifier = identifier;
        Assign_String_TA(&control->Name,name.data(),name.size());
    };
    auto set_caption = [&](Dialog_Control_VA* control) {
        Assign_Wide_Text_TC(&control->Caption,caption.data(),caption.size());
    };
    auto read_rectangle = [&](std::int32_t* pixels,float* normalized) {
        for(unsigned i=0;i<4;++i) {
            auto* node=*iterator;
            if(!node || reinterpret_cast<void*>(node)==end || (node->Kind!=2 && node->Kind!=10 && node->Kind!=24))
                throw std::invalid_argument("Invalid CONTROL rectangle");
            pixels[i]=node->Number;normalized[i]=static_cast<float>(pixels[i])/((i&1)?768.f:1024.f);
            *iterator=node->Next;
        }
    };
    auto rectangle = [&](Dialog_Control_VA* control) {read_rectangle(control->Pixels,control->Normalized);};
    auto allocate = [&](std::uint64_t size, void* (*constructor)(void*)) {
        std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(size),foundation::Deallocate);
        constructor(block.get());owned.reset(block.release());return static_cast<Dialog_Control_VA*>(owned.get());
    };
    switch (kind) {
    case 0x19: {
        kind = read_token(true);
        const bool checkbox = token.size() == 15 && std::memcmp(token.data(), "BS_AUTOCHECKBOX", 15) == 0;
        bool pushlike = false;
        while (kind != 2) {
            kind = read_token(true);
            if (!checkbox && kind == 0x23) {
                if (token.size() == 11 && std::memcmp(token.data(), "BS_PUSHLIKE", 11) == 0) pushlike = true;
            }
        }
        std::int32_t pixels[4];
        float normalized[4]{};
        read_rectangle(pixels,normalized);
        auto* control = checkbox ? allocate(0x218, Construct_Checkbox_QD) : allocate(0x240, Construct_Radio_Button_NB);
        initialize(control, checkbox ? 5 : 4);
        set_caption(control);
        if (!checkbox) control->Pushlike = pushlike;
        std::memcpy(control->Pixels, pixels, sizeof pixels);
        std::memcpy(control->Normalized, normalized, sizeof normalized);
        Append_Control_VA(owner, control);owned.release();
        break;
    }
    case 0x1a: {
        auto* control = allocate(0x508, Construct_Trackbar_Slider_CU);
        initialize(control, 6);
        kind = read_token(true);
        while (static_cast<std::uint32_t>(kind) - 0x21U <= 8 || kind == 7) {
            if (kind == 0x28 && token.size() == 8 && std::memcmp(token.data(), "TBS_VERT", 8) == 0) control->Type = 7;
            kind = read_token(true);
        }
        while (kind != 2) kind = read_token(true);
        rectangle(control);
        Append_Control_VA(owner, control);owned.release();
        break;
    }
    case 0x1b: {
        auto* control = allocate(0x1e8, Construct_Listbox_UA);
        initialize(control, -1);
        while (kind != 2) kind = read_token(true);
        rectangle(control);
        break; // Original intentionally does not append this listbox.
    }
    case 0x1c: {
        auto* control = allocate(0x200, Construct_Progressbar_QD);
        initialize(control, 8);
        while (kind != 2) kind = read_token(true);
        rectangle(control);
        Append_Control_VA(owner, control);owned.release();
        break;
    }
    case 0x1d:
    case 0x1e:
    case 0x1f: {
        const std::int32_t control_kind = kind;
        kind = read_token(true);
        while (kind != 2) kind = read_token(true);
        Dialog_Control_VA* control;
        if (control_kind == 0x1d) control = allocate(0x420, Construct_IME_Editbox_UQ);
        else if (control_kind == 0x1e) control = allocate(0xd8, engine::ui::Construct_IME_Locale_Indicator);
        else control = allocate(0x2f0, Construct_Custom_Image_TZ);
        initialize(control, control_kind == 0x1d ? 10 : control_kind == 0x1e ? 2 : 15);
        set_caption(control);
        rectangle(control);
        Append_Control_VA(owner, control);owned.release();
        break;
    }
    default:
        throw std::invalid_argument("Unsupported CONTROL class");
    }
    *static_cast<engine::gui::script::Token_Node**>(output)=local;
}
void Parse_Dialog_Control_VA(void* context,void* owner,void* iterator) {
    Parse_Dialog_Control_Bounded_VA(context,owner,iterator,nullptr);
}
REIMPL_REPLACE(0x1401dcf90, leaf::Parse_Dialog_Control_VA);

// Original name unknown. Updates the network diagnostics dialog.
void Update_Network_Diagnostics_VA() {
    struct Temporary_Connection {
        bool owned;
        ~Temporary_Connection(){if(owned)Shutdown_Connection_Service_UR();}
    } connection{!net::Primary_Network_Initialized() && Initialize_Network_Packets_US(0, 0)};
    std::uint32_t last_ip = 0;
    const auto addresses_snapshot = net::Local_Address_Snapshot();
    if (addresses_snapshot.empty()) {
        Set_Network_Localized_VA(0x1408161c0, 0x10, 0x1408161b0, false);
    } else {
        game_stl::WString addresses{};
        addresses.Capacity = 7;
        wchar_t buffer[128];
        for (const auto& address : addresses_snapshot) {
            last_ip = address.Host;
            Format_Wide_Counted_IY(buffer, 128, L"%d.%d.%d.%d", last_ip >> 24, (last_ip >> 16) & 255, (last_ip >> 8) & 255, last_ip & 255);
            Append_WString_ST(&addresses, buffer, std::wcslen(buffer));
            Append_WString_ST(&addresses, L"  ", 2);
        }
        game_stl::WString text{};
        text.Capacity = 7;
        Assign_Wide_Text_TC(&text, addresses.c_str(), std::wcslen(addresses.c_str()));
        Set_Network_Text_VA(0x1408161c0, 0x10, &text, false);
        game_stl::Tidy(&text);
        if (addresses.Capacity >= 8) game_stl::Deallocate_Bytes(addresses.Pointer, addresses.Capacity * 2 + 2);
    }
    if (last_ip == 0) Set_Network_Localized_VA(0x1408161f0, 0x14, 0x1408161b0, false);
    else {
        wchar_t buffer[128];
        Format_Wide_Counted_IY(buffer, 128, L"%d.%d.%d.%d", last_ip >> 24, (last_ip >> 16) & 255, (last_ip >> 8) & 255, last_ip & 255);
        game_stl::WString text{};
        text.Capacity = 7;
        Assign_Wide_Text_TC(&text, buffer, std::wcslen(buffer));
        Set_Network_Text_VA(0x1408161f0, 0x14, &text, false);
        if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
    }
    auto nat=net::Primary_Nat_Utility().Snapshot();
    if(net::Primary_Nat_Lease() && !nat.Busy){Ensure_Object_50_And_Test(&net::Primary_Nat_Utility());nat=net::Primary_Nat_Utility().Snapshot();}
    const bool firewall=nat.FirewallAvailable;
    Set_Network_Localized_VA(0x140816218, 0x21, firewall ? 0x140816208 : 0x140816240, false);
    if (nat.Busy) {
        auto* source = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_SEARCHING"));
        game_stl::WString searching{};
        searching.Size = source->Size;
        if (source->Size < 8) {
            std::memcpy(searching.Buffer, source->c_str(), 16);
            searching.Capacity = 7;
        } else {
            searching.Capacity = source->Size | 7ULL;
            if (searching.Capacity > 0x7ffffffffffffffeULL) searching.Capacity = 0x7ffffffffffffffeULL;
            searching.Pointer = static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&searching, searching.Capacity + 1));
            std::memmove(searching.Pointer, source->c_str(), source->Size * 2 + 2);
        }
        // IAT 0x1407fd900 is timeGetTime; no argument registers are consumed.
        auto time_get_time = engine::timing::Clock_Ticks;
        std::uint32_t dots = (time_get_time() - engine::timing::Clock_Origin() - network_profile::Dialog().Start_Tick) / 1000;
        if (dots >= 6) {
            network_profile::Dialog().Start_Tick = time_get_time() - engine::timing::Clock_Origin();
            dots = 1;
        } else ++dots;
        for (std::uint32_t i = 0; i < dots; ++i) Append_WString_ST(&searching, L".", 1);
        Set_Network_Text_VA(0x140816268, 0x1f, &searching, true);
        Set_Network_Text_VA(0x140816288, 0x19, &searching, true);
        Network_Details_Button_VA(false);
        if (searching.Capacity >= 8) game_stl::Deallocate_Bytes(searching.Pointer, searching.Capacity * 2 + 2);
    } else if (!nat.DiscoveryCompleted) {
        Set_Network_Localized_VA(0x140816268, 0x1f, 0x140816240, true);
        Network_Details_Button_VA(false);
        Set_Network_Localized_VA(0x140816288, 0x19, 0x140816240, true);
    } else {
        Set_Network_Localized_VA(0x140816268, 0x1f, 0x140816208, true);
        if (static_cast<std::int32_t>(nat.Devices.size()) != 0) {
            Network_Details_Button_VA(true);
            game_stl::WString devices{};
            devices.Capacity = 7;
            for (std::int32_t i = 0; i < static_cast<std::int32_t>(nat.Devices.size()); ++i) {
                auto* device = &nat.Devices[i];
                Append_WString_ST(&devices, device->Text[0].c_str(), device->Text[0].size());
                if (i != static_cast<std::int32_t>(nat.Devices.size()) - 1) Append_WString_ST(&devices, L", ", 2);
            }
            Set_Network_Text_VA(0x140816288, 0x19, &devices, true);
            if (devices.Capacity >= 8) game_stl::Deallocate_Bytes(devices.Pointer, devices.Capacity * 2 + 2);
        }
    }
}
REIMPL_REPLACE(0x1400d10e0, leaf::Update_Network_Diagnostics_VA);

bool Find_Normalized_Named_Value_VA(void* self, const void* name_pointer, void** output) {
    auto* owner = static_cast<Named_Owner_VA*>(self);
    auto* name = static_cast<const game_stl::String*>(name_pointer);
    void* trimmed = Trim_Text_TLS_UT(name->c_str());
    void* upper = Uppercase_Thread_String_UB(trimmed);
    const auto hash = reimpl::original<std::int64_t (*)(std::uint64_t, const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uintptr_t>(&owner->Hash_State), static_cast<const std::string*>(upper));
    Hash_Result_VA result;
    auto* found = static_cast<Hash_Result_VA*>(Find_String_Hash_Position_KO(&owner->Hash_State, &result, upper, static_cast<std::uint64_t>(hash)))->Found;
    if (!found) found = owner->Sentinel;
    if (found == owner->Sentinel) return false;
    *output = found->Value;
    return true;
}
REIMPL_REPLACE(0x14046e910, leaf::Find_Normalized_Named_Value_VA);

void* Delete_Unit_Movement_Status_VA(void* self, std::uint32_t flags) {
    return engine::lua::Delete_Unit_Movement_Status(self,flags);
}
REIMPL_REPLACE(0x1406ad8a0, leaf::Delete_Unit_Movement_Status_VA);

void Print_AI_Diagnostics_Title_VA() {
    auto title = Make_String_VA(0x140873750, 0x14, false);
    void* manager = engine::ai::Get_Diagnostics_Manager();
    Append_Console_Line_UT(manager, &title);
    if (title.Capacity >= 16) game_stl::Deallocate_Bytes(title.Pointer, title.Capacity + 1);
}
REIMPL_REPLACE(0x1404763a0, leaf::Print_AI_Diagnostics_Title_VA);

void Print_Diagnostic_Object_VA(void* self) {
    void* singleton=engine::ai::Get_Diagnostics_Manager();
    game_stl::String text;
    void* manager = singleton;
    // signature from call site 0x14052501e: rcx receiver, rdx 0x20-byte result, rax result pointer; slot 4.
    using Describe = void* (*)(void*, void*);
    void* result = (*static_cast<Describe**>(self))[4](self, &text);
    Append_Console_Line_UT(manager, result);
    if (text.Capacity >= 16) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
}
REIMPL_REPLACE(0x140524f90, leaf::Print_Diagnostic_Object_VA);

bool Load_Formation_List_VA(void* self, void* input) {
    auto* owner = static_cast<Formation_List_VA*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    engine::saves::Space_Schedules schedules;
    bool eligible = owner->Mode == 2 && owner->Formations.First == owner->Formations.Last;
    bool header = false, read_ok = true;
    while (reader->Open_Chunk()) {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 0 && (owner->Mode == 1 || owner->Mode == 2)) {
            const auto mode = owner->Mode;
            void* block = game_stl::Game_New(0xb8);
            void* formation = nullptr;
            if (block) {
                const auto identifier = owner->Next_Identifier++;
                if (mode == 1) formation = reimpl::original<void* (*)(void*, std::uint32_t)>(0x140438ad0)(block, identifier);
                else formation = reimpl::original<void* (*)(void*, std::uint32_t)>(0x1405cf3b0)(block, identifier);
            }
            if (formation) {
                if (owner->Formations.Last == owner->Formations.End) Insert_Qword_SV(&owner->Formations, owner->Formations.Last, &formation);
                else *owner->Formations.Last++ = formation;
                if (!Load_Formation_US(formation, input)) eligible = false;
            } else eligible = false;
            if (!header || schedules.Present()) eligible = false;
        } else if (id == 1) {
            if (header || schedules.Present()) eligible = false;
            header = true;
            bool mode_read = false, next_read = false;
            while (reader->Open_Micro_Chunk()) {
                const auto micro = reader->Cur_Micro_Chunk_Id();
                if (micro == 2) {
                    if (mode_read || reader->Cur_Micro_Chunk_Length() != 4) eligible = false;
                    mode_read = reader->Read(&owner->Mode, 4, nullptr);
                } else if (micro == 3) {
                    if (next_read || reader->Cur_Micro_Chunk_Length() != 4) eligible = false;
                    next_read = reader->Read(&owner->Next_Identifier, 4, nullptr);
                }
                reader->Close_Micro_Chunk();
            }
            eligible = eligible && mode_read && next_read && owner->Mode == 2;
        } else if (id == engine::saves::Space_Schedules::Tag && owner->Mode == 2) {
            if (!schedules.Read(*reader)) read_ok = false;
        }
        if (!reader->Close_Chunk()) eligible = false;
    }
    if (schedules.Present()) {
        const bool restored = read_ok && eligible && schedules.Restore(
            owner->Formations.First, owner->Formations.size(), owner->Next_Identifier);
        std::fprintf(stderr, "Fork space schedules: result=%s count=%llu next=%u\n",
            restored ? "restored" : "fallback",
            static_cast<unsigned long long>(owner->Formations.size()), owner->Next_Identifier);
    }
    return read_ok;
}
REIMPL_REPLACE(0x140426690, leaf::Load_Formation_List_VA);

void Print_Linked_Diagnostic_VA(void* self, const void* text_pointer, void* source_pointer) {
    auto* manager = static_cast<Diagnostics_Manager_VA*>(self);
    auto* source = static_cast<Diagnostic_Source_VA*>(source_pointer);
    if (!source || !source->Enabled || !manager->Enabled) return;
    const auto line = manager->Line_Count + 1;
    char prefix[32];
    Format_Narrow_Unbounded_Flagged_IY(prefix, "[ %2d ] -- ", line);
    game_stl::String text{};
    game_stl::Construct_Empty(&text);
    Assign_String_TA(&text, prefix, std::strlen(prefix));
    auto* input = static_cast<const game_stl::String*>(text_pointer);
    game_stl::String* appended;
    if (text.Capacity - text.Size < input->Size) appended = static_cast<game_stl::String*>(Grow_String_Append_SW(&text, input->Size, 0, input->c_str(), input->Size));
    else {
        char* end = const_cast<char*>(text.c_str()) + text.Size;
        text.Size += input->Size;
        std::memmove(end, input->c_str(), input->Size);
        end[input->Size] = 0;
        appended = &text;
    }
    game_stl::String moved = *appended;
    game_stl::Construct_Empty(appended);
    Append_Console_Line_UT(manager, &moved);
    game_stl::Tidy(&moved);
    if (text.Capacity >= 16) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
    Diagnostic_Link_VA link;
    link.Line = line;
    link.Source = source;
    Hash_Result_VA position;
    Insert_Dword_Pointer_QJ(manager->Source_Map, &position, &link);
}
REIMPL_REPLACE(0x1404758f0, leaf::Print_Linked_Diagnostic_VA);

std::uint32_t Load_Named_Reference_Status_VA(void* self, void* context, void* input) {
    auto* status = static_cast<Named_Reference_Status_VA*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    game_stl::String name{};
    game_stl::Construct_Empty(&name);
    std::uint8_t success = 1;
    while (reader->Open_Chunk()) {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 0) success &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self, context, input));
        else if (id == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 2: reader->Read(&status->State, 4, nullptr); break;
                case 3:
                    success &= static_cast<std::uint8_t>(reader->Read(&status->Reference, 8, nullptr));
                    if (status->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&status->Reference), status->Reference, 0, 0);
                    break;
                case 4: reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr); break;
                case 5:
                    success &= static_cast<std::uint8_t>(reader->Read(&status->Other_Reference, 8, nullptr));
                    if (status->Other_Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&status->Other_Reference), status->Other_Reference, 0, 0);
                    break;
                case 6: reader->Read(&status->Value, 4, nullptr); break;
                default: success = 0; break;
                }
                reader->Close_Micro_Chunk();
            }
        } else success = 0;
        reader->Close_Chunk();
    }
    status->Named_Object = Find_Uppercase_Name_UU(static_cast<void*>(engine::ai::Goal_Registry_Slot()), &name);
    const std::uint32_t result = status->Named_Object ? success : 0;
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    return result;
}
REIMPL_REPLACE(0x14069a010, leaf::Load_Named_Reference_Status_VA);

void Update_Skirmish_Timer_Value_VA() {
    auto name = Make_String_VA(0x1408171f8, 0x1e, false);
    const float slider = Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name));
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    // Constants checked at 0x140817258 (250) and 0x1408007c0 (0.5).
    const float rounded = slider * 250.0f + 0.5f;
    const auto timer = ((static_cast<std::int32_t>(rounded) + 5) / 10) * 10;
    if (*reimpl::at<std::uint8_t>(0x140a621d1) == 0) *reimpl::at<std::int32_t>(0x140a621f8) = timer;
    wchar_t buffer[128];
    if (timer == 250 || timer == 0) {
        auto* localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_MAX_GAME_TIMER_VALUE"));
        const wchar_t* p = localized->c_str();
        wchar_t* q = buffer;
        do { *q = *p; ++q; } while (*p++);
    } else Format_Wide_Counted_IY(buffer, 128, L"%d", timer);
    game_stl::WString text{};
    text.Capacity = 7;
    Assign_Wide_Text_TC(&text, buffer, std::wcslen(buffer));
    name = Make_String_VA(0x140817238, 0x1d, false);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name), &text);
    game_stl::Tidy(&name);
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
REIMPL_REPLACE(0x1400ecfa0, leaf::Update_Skirmish_Timer_Value_VA);

void Update_Pending_Battle_Text_VA(void*, void* object, std::uint8_t land, std::uint32_t start_time) {
    if (!*engine::ui::Command_Bar_At<void*,0x140b28f48>()) return;
    game_stl::WString text{};
    text.Capacity = 7;
    if (object) {
        auto* type = static_cast<Battle_Object_VA*>(object)->Type;
        Append_WString_ST(&text, type->Name.c_str(), type->Name.Size);
    }
    if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        const char* key = land == 1 ? "TEXT_TACTICAL_LAND_BATTLE_IS_PENDING" : "TEXT_TACTICAL_SPACE_BATTLE_IS_PENDING";
        auto* localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), key));
        Append_WString_ST(&text, localized->c_str(), localized->Size);
    } else {
        Append_WString_ST(&text, L": ", 2);
        const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        auto* record = reimpl::original<Record12_VA* (*)(void*, std::int32_t)>(0x140490780)(engine::modes::Manager_Field<void,0x180>(), player);
        const char* key = record && record->State ? "TEXT_WAITING_FOR_OPPONENT" : land ? "TEXT_MP_TACTICAL_LAND_BATTLE_IS_PENDING" : "TEXT_MP_TACTICAL_SPACE_BATTLE_IS_PENDING";
        auto* localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), key));
        Append_WString_ST(&text, localized->c_str(), localized->Size);
        // IAT 0x1407fd900: timeGetTime, unsigned millisecond wrap is preserved.
        const auto now = engine::timing::Clock_Ticks();
        auto elapsed = (now - engine::timing::Clock_Origin() - start_time) / 1000;
        const auto limit = *engine::config::Game_Constants_Field<std::uint32_t,0x11e28>();
        if (elapsed >= limit) elapsed = limit;
        const auto remaining = limit - elapsed;
        Append_WString_ST(&text, L" ", 1);
        wchar_t buffer[32];
        Format_Wide_Counted_IY(buffer, 32, L"%d", remaining);
        Append_WString_ST(&text, buffer, std::wcslen(buffer));
    }
    Set_Paired_Component_Text_RI(engine::ui::Command_Bar_At<void,0x140b27f60>(), &text);
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
REIMPL_REPLACE(0x140364f30, leaf::Update_Pending_Battle_Text_VA);

void Apply_Scene_Environment_VA(void* self, float) {
    auto* controller = static_cast<Scene_Controller_VA*>(self);
    if (controller->Global_Pair) Refresh_Fog_Global_Pair_Entry(controller->Global_Pair);
    using Get_State = Scene_Flags_VA* (*)(void*);
    // signature from call sites 0x1404d8fcc and 0x1404d90cf: rcx receiver only, pointer result, slot 15.
    auto* source_state = (*static_cast<Get_State**>(controller->Source))[15](controller->Source);
    if (source_state) source_state->Enabled_Pair = 0x101;
    const auto* triple = reinterpret_cast<const std::uint32_t*>(statics::Model_Slot_Field<0x6c>(static_cast<std::uint8_t*>(controller->Source), -1));
    leaf_fc::Store_Environment_Dwords_10_Entry(controller->Destination, triple);
    float intensity = RtsScene_Get_Light_Intensity(controller->Source, 0, -1);
    leaf_fc::Store_Environment_Float_1c_Entry(controller->Destination, 0, intensity);
    const auto* entry = static_cast<const std::uint32_t*>(leaf_fc::Record_Entry_Pointer_Entry(controller->Source, 0, -1));
    leaf_fc::Store_Environment_Dwords_28_Entry(controller->Destination, 0, entry);
    const auto* ambient = reinterpret_cast<const std::uint32_t*>(statics::Model_Slot_Field<0x60>(static_cast<std::uint8_t*>(controller->Source), -1));
    leaf_fc::Store_Environment_Dwords_4c_Entry(controller->Destination, ambient);
    float angle_a, angle_b;
    leaf_fc::Read_Record_Dword_Pair_Entry(controller->Source, 0, reinterpret_cast<std::uint32_t*>(&angle_a), reinterpret_cast<std::uint32_t*>(&angle_b), -1);
    Store_Angle_Pair_Vector_Entry(controller->Destination, 0, angle_a, angle_b);
    leaf_fc::Store_Environment_Float_1c_Entry(controller->Destination, 1, 0.0f);
    leaf_fc::Store_Environment_Float_1c_Entry(controller->Destination, 2, 0.0f);
    auto* destination_state = (*static_cast<Get_State**>(controller->Destination))[15](controller->Destination);
    if (destination_state) destination_state->Active = 0;
    Apply_Camera_Range_TD(controller->Camera_Holder->Camera);
    Draw_Camera_Group_UP(self);
}
REIMPL_REPLACE(0x1404d8fa0, leaf::Apply_Scene_Environment_VA);

void Set_Right_Aligned_Control_Text_VA(void* self, const void* text_pointer) {
    engine::ui::Set_Custom_Image_Caption(self,text_pointer);
}
REIMPL_REPLACE(0x1401eb600, leaf::Set_Right_Aligned_Control_Text_VA);

void Print_AI_Player_Diagnostics_VA(void* self) {
    auto* player = static_cast<AI_Player_VA*>(self);
    game_stl::String title{};
    std::memcpy(title.Buffer, "AI Player", 10);
    title.Size = 9;
    title.Capacity = 15;
    auto manager = [] { return engine::ai::Get_Diagnostics_Manager(); };
    Append_Console_Line_UT(manager(), &title);
    if (title.Capacity >= 16) game_stl::Deallocate_Bytes(title.Pointer, title.Capacity + 1);
    game_stl::String type;
    Copy_String_Construct(&type, player->Info->Type_Name);
    auto prefix = Make_String_VA(0x140876248, 0x12, false);
    game_stl::String joined;
    // 0x140058010 ignores its allocator-tag argument, loaded from an unused home byte by the original.
    Concatenate_Moved_Strings_SV(&joined, 0, &prefix, &type);
    Append_Console_Line_UT(manager(), &joined);
    game_stl::Tidy(&joined);
    if (prefix.Capacity >= 16) game_stl::Deallocate_Bytes(prefix.Pointer, prefix.Capacity + 1);
    if (type.Capacity >= 16) game_stl::Deallocate_Bytes(type.Pointer, type.Capacity + 1);
    game_stl::String faction_prefix{};
    std::memcpy(faction_prefix.Buffer, "  Faction: ", 12);
    faction_prefix.Size = 11;
    faction_prefix.Capacity = 15;
    const auto* faction = player->Info->Faction->Name;
    game_stl::String* appended;
    if (faction->Size > 4) appended = static_cast<game_stl::String*>(Grow_String_Append_SW(&faction_prefix, faction->Size, 0, faction->c_str(), faction->Size));
    else {
        faction_prefix.Size = 11 + faction->Size;
        std::memmove(faction_prefix.Buffer + 11, faction->c_str(), faction->Size);
        faction_prefix.Buffer[11 + faction->Size] = 0;
        appended = &faction_prefix;
    }
    joined = *appended;
    game_stl::Construct_Empty(appended);
    Append_Console_Line_UT(manager(), &joined);
    game_stl::Tidy(&joined);
    if (faction_prefix.Capacity >= 16) game_stl::Deallocate_Bytes(faction_prefix.Pointer, faction_prefix.Capacity + 1);
}
REIMPL_REPLACE(0x1404afbd0, leaf::Print_AI_Player_Diagnostics_VA);

void Reset_Skirmish_Options_VA() {
    const auto selected = *reimpl::at<std::int32_t>(0x140a11d64);
    bool refresh = true;
    auto* options = reimpl::at<Skirmish_Options_VA>(0x140a621e8);
    if (selected == -1) {
        Apply_Global_Option_Overrides_CC(reimpl::at<void>(0x140a622b8), *reimpl::at<std::int32_t>(0x140a621d8), 0);
        *reimpl::at<std::uint32_t>(0x140a62208) = *reimpl::at<std::uint32_t>(0x140a622d8);
        std::memcpy(options, reimpl::at<void>(0x140a622b8), 0x20);
    } else {
        void* faction = (reinterpret_cast<void**>(engine::factions::Primary().Objects.Vector))[selected];
        if (!faction) refresh = false;
        else {
            options->Credits = reimpl::original<std::uint32_t (*)(void*, void*)>(0x1404af380)(*reimpl::at<void*>(0x140a621e0), faction);
            options->Initial_Tech = reimpl::original<std::uint32_t (*)(void*, void*)>(0x1404af410)(*reimpl::at<void*>(0x140a621e0), faction);
            options->Maximum_Tech = reimpl::original<std::uint32_t (*)(void*, void*)>(0x1404af2d0)(*reimpl::at<void*>(0x140a621e0), faction);
        }
    }
    if (refresh) {
        Set_Skirmish_Credits_Slider_CW();
        Update_Tech_Sliders_TY();
    }
    *reimpl::at<std::uint8_t>(0x140a62208) &= 0xef;
    options->Autoresolve = 2;
    auto name = Make_String_VA(0x1408171c0, 0x17, false);
    Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name), 0);
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    auto* localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_ALLOW_AUTORESOLVE_ALWAYS"));
    game_stl::WString text{};
    text.Size = localized->Size;
    if (text.Size < 8) {
        std::memcpy(text.Buffer, localized->c_str(), 16);
        text.Capacity = 7;
    } else {
        text.Capacity = text.Size | 7ULL;
        if (text.Capacity > 0x7ffffffffffffffeULL) text.Capacity = 0x7ffffffffffffffeULL;
        text.Pointer = static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&text, text.Capacity + 1));
        std::memmove(text.Pointer, localized->c_str(), text.Size * 2 + 2);
    }
    if (options->Autoresolve != 0) {
        localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_ALLOW_AUTORESOLVE_ASK"));
        if (&text != localized) Assign_Wide_Text_TC(&text, localized->c_str(), localized->Size);
    }
    name = Make_String_VA(0x140817018, 0x1b, false);
    engine::ui::Select_Named_Combobox_Text(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a11d60), reinterpret_cast<const std::string*>(&name), &text);
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
REIMPL_REPLACE(0x1400eda80, leaf::Reset_Skirmish_Options_VA);

bool Start_Earthquake_Attack_VA(void* self, void* target) {
    auto* object = static_cast<Earthquake_Object_VA*>(target);
    auto* earthquake = object->Earthquake;
    if (!earthquake || (object->State && ::leaf::Ratio_110_At_Most_Limit_Entry(object->State))) return false;
    auto* record = static_cast<Ability_Record_VA*>(Scan_Records_From_Index_Entry(target, 0x36));
    if (!record) return false;
    SpecialAbilityManagerClass_Cancel_Named_OJ(earthquake->Ability_Manager, reimpl::at<const char>(0x1408b59c8), 0);
    earthquake->Duration = static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * record->Duration);
    const float radius = static_cast<Earthquake_Ability_VA*>(self)->Radius;
    earthquake->Active = 1;
    earthquake->Scale = 1.0f;
    earthquake->Elapsed = 0;
    earthquake->Radius = radius;
    earthquake->Reciprocal_Radius = 1.0f / radius;
    // GameObjectClass / IRootClass slot 2 is Get_Interface(int32), so xmm1 is arithmetic scratch here.
    void* interface_pointer = static_cast<IRootClass*>(target)->Get_Interface(9);
    if (interface_pointer) {
        // signature from call site 0x14071497d: rcx interface, dl=1; r8 holds vtable scratch; slot 27.
        using Activate = void (*)(void*, std::uint8_t);
        (*static_cast<Activate**>(interface_pointer))[27](interface_pointer, 1);
    }
    auto* movement = object->Movement;
    if (movement && movement->Order_Owner) {
        void* order_owner = movement->Order_Owner;
        Unit_Order_VA order{};
        order.Sentinel18 = order.Sentinel1c = order.Sentinel20 = 0x5d5e0b6b;
        order.Kind = 1;
        order.Mask = 0x3f;
        order.Sentinel54 = 0x5d5e0b6b;
        order.Flags = 0x1000001;
        auto* path = movement->Paths.First == movement->Paths.Last ? nullptr : movement->Paths.First;
        const std::int32_t count = path ? static_cast<std::int32_t>(path->Points.Last - path->Points.First) : 0;
        if (path && count != 0) {
            auto* point = static_cast<Point52_VA*>(Get_Entry_Clamped(&path->Points, static_cast<std::uint32_t>(count - 1)));
            order_owner = movement->Order_Owner;
            std::memcpy(order.Position, point->Position, 12);
        } else std::memcpy(order.Position, object->Position, 12);
        Set_Unit_Order_UU(order_owner, &order, 0);
    }
    // 0x1403a8280 is a nullable receiver forward; all integer positions are retained.
    using Model_Forward = void (*)(void*, const char*, std::uintptr_t, std::uintptr_t);
    reimpl::original<Model_Forward>(0x1403a8280)(target, engine::graphics::model_names::BaseMesh, 1, 0);
    reimpl::original<Model_Forward>(0x1403a8280)(target, engine::graphics::model_names::Stealth, 0, 0);
    return true;
}
REIMPL_REPLACE(0x140714890, leaf::Start_Earthquake_Attack_VA);
// Text button layout; field offsets and drawable extents come from 0x1401f0270.
namespace {
struct Button_Dialog_VA { std::int32_t Identifier; std::uint8_t Padding04[0xb4]; float X; float Y; };
static_assert(offsetof(Button_Dialog_VA, Identifier) == 0);
static_assert(offsetof(Button_Dialog_VA, X) == 0xb8);
static_assert(offsetof(Button_Dialog_VA, Y) == 0xbc);
struct Text_Button_VA {
    std::uint8_t Padding00[0x10]; game_stl::String Name; std::int32_t Type;
    std::uint8_t Padding34[0x10]; float X; float Y; float Width;
    std::uint8_t Padding50[0x29]; std::uint8_t Enabled; std::uint8_t Padding7a[6]; Button_Dialog_VA* Dialog;
    std::uint8_t Padding88[0x10]; std::int32_t Alignment; std::uint32_t Padding9c;
    std::uint8_t Left[0x90]; std::uint8_t Middle[0x90]; std::uint8_t Right[0x170];
    std::uint8_t Text_Drawable[0xc8]; float Color[4]; float Secondary_Color[4]; float Text_X; float Text_Y;
};
static_assert(offsetof(Text_Button_VA, Name) == 0x10);
static_assert(offsetof(Text_Button_VA, Type) == 0x30);
static_assert(offsetof(Text_Button_VA, X) == 0x44);
static_assert(offsetof(Text_Button_VA, Y) == 0x48);
static_assert(offsetof(Text_Button_VA, Width) == 0x4c);
static_assert(offsetof(Text_Button_VA, Enabled) == 0x79);
static_assert(offsetof(Text_Button_VA, Dialog) == 0x80);
static_assert(offsetof(Text_Button_VA, Alignment) == 0x98);
static_assert(offsetof(Text_Button_VA, Left) == 0xa0);
static_assert(offsetof(Text_Button_VA, Middle) == 0x130);
static_assert(offsetof(Text_Button_VA, Right) == 0x1c0);
static_assert(offsetof(Text_Button_VA, Text_Drawable) == 0x330);
static_assert(offsetof(Text_Button_VA, Color) == 0x3f8);
static_assert(offsetof(Text_Button_VA, Secondary_Color) == 0x408);
static_assert(offsetof(Text_Button_VA, Text_X) == 0x418);
static_assert(offsetof(Text_Button_VA, Text_Y) == 0x41c);
struct Button_Style_VA { std::uint8_t Padding00[0x20]; void* Source; std::uint32_t Padding28; float Color[4]; float Secondary_Color[4]; std::uint8_t Image; std::uint8_t Flag; };
static_assert(offsetof(Button_Style_VA, Source) == 0x20);
static_assert(offsetof(Button_Style_VA, Color) == 0x2c);
static_assert(offsetof(Button_Style_VA, Secondary_Color) == 0x3c);
static_assert(offsetof(Button_Style_VA, Image) == 0x4c);
static_assert(offsetof(Button_Style_VA, Flag) == 0x4d);
}
std::uintptr_t Set_Button_Drawable_Text_VA(void* self, const void* text) {
    engine::ui::Set_Pushbutton_Caption(self,text); return 0;
}
REIMPL_REPLACE(0x1401f0270, leaf::Set_Button_Drawable_Text_VA);
void Update_Load_Game_Title_VA(std::int32_t index) {
    auto name = [] {
        game_stl::String result{};
        std::memcpy(result.Buffer, "IDC_LOAD_GAME", 14);
        result.Size = 13;
        result.Capacity = 15;
        return result;
    };
    auto control = name();
    if (index == -1) {
        void* title = Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_LOAD_GAME_TITLE");
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11750), reinterpret_cast<const std::string*>(&control), title);
        game_stl::Tidy(&control);
    } else {
        game_stl::WString selected;
        // Original bounds local spans rbp-0x19..rbp-9 (16 bytes).
        std::uint8_t bounds[16];
        Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(), &selected, index, bounds);
        game_stl::WString title{};
        title.Capacity = 7;
        Assign_Wide_Text_TC(&title, selected.c_str(), std::wcslen(selected.c_str()));
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11750), reinterpret_cast<const std::string*>(&control), &title);
        game_stl::Tidy(&control);
        if (title.Capacity >= 8) game_stl::Deallocate_Bytes(title.Pointer, title.Capacity * 2 + 2);
        if (selected.Capacity >= 8) game_stl::Deallocate_Bytes(selected.Pointer, selected.Capacity * 2 + 2);
    }
    if (!*reimpl::at<std::uint8_t>(0x140a61f29)) {
        control = name();
        Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11750), reinterpret_cast<const std::string*>(&control));
        game_stl::Tidy(&control);
    }
}
REIMPL_REPLACE(0x1400b9e60, leaf::Update_Load_Game_Title_VA);
void Populate_Local_Text_List_VA() {
    game_stl::Vector<game_stl::WString> lines{};
    game_stl::WString text{};
    text.Capacity = 7;
    auto name = Make_String_VA(0x140816e48, 14, true);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a12238), reinterpret_cast<const std::string*>(&name), false);
    game_stl::Tidy(&name);
    if (*reimpl::at<std::int32_t>(0x140a1223c) < 0 || static_cast<std::int32_t>(localization::Row_Count(*reimpl::at<void*>(0x140a62600))) < *reimpl::at<std::int32_t>(0x140a1223c)) {
        Assign_Wide_Text_TC(&text, L"Nothing Selected", 16);
    } else {
        auto* selected = static_cast<game_stl::WString*>(Get_Record32_SC(*reimpl::at<void*>(0x140a62600), static_cast<std::uint32_t>(*reimpl::at<std::int32_t>(0x140a1223c))));
        if (&text != selected) Assign_Wide_Text_TC(&text, selected->c_str(), selected->Size);
    }
    name = Make_String_VA(0x140816e48, 14, true);
    void* gadget = engine::ui::Borrow_Named_Control(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a12238), reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);
    Clear_And_Wrap_Gadget_Text_US(engine::ui::Primary_GUI_Field<void,0>(), gadget, &text, &lines);
    engine::ui::Reserve_Listbox_If_Kind11(engine::ui::Primary_GUI_Field<void,0>(), gadget, static_cast<std::uint32_t>(lines.Last - lines.First));
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(lines.Last - lines.First); ++i) {
        auto* line = lines.First + i;
        void* second = engine::graphics::Palette_Color(1);
        void* first = engine::graphics::Palette_Color(1);
        Dispatch_Dialog_Nine(engine::ui::Primary_GUI_Field<void,0>(), gadget, line, i, first, second, 0, 0, 0, 0);
    }
    engine::ui::Reset_Listbox_If_Kind11(engine::ui::Primary_GUI_Field<void,0>(), gadget);
    engine::ui::Refresh_Listbox_If_Kind11(engine::ui::Primary_GUI_Field<void,0>(), gadget, 0, 0);
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
    if (lines.First) {
        for (auto* line = lines.First; line != lines.Last; ++line) {
            if (line->Capacity >= 8) game_stl::Deallocate_Bytes(line->Pointer, line->Capacity * 2 + 2);
            line->Size = 0; line->Capacity = 7; line->Buffer[0] = 0;
        }
        game_stl::Deallocate_Bytes(lines.First, static_cast<std::uint64_t>(lines.End - lines.First) * 32);
    }
}
REIMPL_REPLACE(0x1401223b0, leaf::Populate_Local_Text_List_VA);
namespace {
struct Text_Entry_List_VA { std::uint8_t Padding[0xa0]; game_stl::Vector<game_stl::String> Keys; };
static_assert(offsetof(Text_Entry_List_VA, Keys) == 0xa0);
}
void Populate_English_Text_List_VA() {
    game_stl::WString text{};
    text.Capacity = 7;
    auto name = Make_String_VA(0x140816e08, 16, false);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a11c88), reinterpret_cast<const std::string*>(&name), false);
    game_stl::Tidy(&name);
    if (*reimpl::at<std::int32_t>(0x140a11c8c) < 0 || static_cast<std::int32_t>(foundation::Pointer_Vector_50_Size(audio::Primary_Sound_Manager_Field<const std::uint8_t,0x0>())) < *reimpl::at<std::int32_t>(0x140a11c8c)) {
        Assign_Wide_Text_TC(&text, L"Nothing Selected", 16);
    } else {
        auto* entry = static_cast<Text_Entry_List_VA*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(), *reimpl::at<std::int32_t>(0x140a11c8c)));
        if (entry) {
            for (std::int32_t i = 0; i < static_cast<std::int32_t>(entry->Keys.Last - entry->Keys.First); ++i) {
                const char* key = entry->Keys.First[i].c_str();
                if (!key) continue;
                auto* localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(*reimpl::at<void*>(0x140a621a0), key));
                if (&text != localized) Assign_Wide_Text_TC(&text, localized->c_str(), localized->Size);
                name = Make_String_VA(0x140816e08, 16, false);
                void* second = engine::graphics::Palette_Color(1);
                void* first = engine::graphics::Palette_Color(1);
                Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11c88), reinterpret_cast<const std::string*>(&name), &text, static_cast<std::uint32_t>(i), first, second, 0, 0, 0, 0);
                game_stl::Tidy(&name);
            }
        }
    }
    name = Make_String_VA(0x140816e08, 16, false);
    engine::ui::Reset_Named_Listbox_Scroll(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a11c88), reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);
    name = Make_String_VA(0x140816e08, 16, false);
    engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a11c88), reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
REIMPL_REPLACE(0x1400e7720, leaf::Populate_English_Text_List_VA);
namespace {
struct Collision_Type_VA { std::uint8_t Padding[0x169c]; std::int32_t Category; };
static_assert(offsetof(Collision_Type_VA, Category) == 0x169c);
struct Collision_Movement_VA { std::uint8_t Padding[0x28c]; std::uint8_t Enabled; };
static_assert(offsetof(Collision_Movement_VA, Enabled) == 0x28c);
struct Collision_Object_VA {
    std::uint8_t Padding00[0x50]; std::int32_t Identifier; std::uint32_t Padding54; std::int32_t Owner;
    std::uint8_t Padding5c[0x1c]; float Position[3]; float Angle;
    std::uint8_t Padding88[0x20]; Collision_Movement_VA* Movement;
    std::uint8_t Paddingb0[0x1e8]; Collision_Type_VA* Type;
    std::uint8_t Padding2a0[0x114]; std::uint8_t Special;
};
static_assert(offsetof(Collision_Object_VA, Identifier) == 0x50);
static_assert(offsetof(Collision_Object_VA, Owner) == 0x58);
static_assert(offsetof(Collision_Object_VA, Position) == 0x78);
static_assert(offsetof(Collision_Object_VA, Angle) == 0x84);
static_assert(offsetof(Collision_Object_VA, Movement) == 0xa8);
static_assert(offsetof(Collision_Object_VA, Type) == 0x298);
static_assert(offsetof(Collision_Object_VA, Special) == 0x3b4);
}
bool Reject_Collision_Peer_VA(void*, void* candidate, std::uint8_t alternate) {
    auto current = [] { return static_cast<Collision_Object_VA*>(engine::pathfinding::Query().Object); };
    auto* object = static_cast<Collision_Object_VA*>(candidate);
    if (!object || object == current() || reimpl::original<bool (*)(void*, void*)>(0x1405c8900)(current(), object) || !GameObject_Can_Move_OP(object) || !Object_Categories_Compatible_NE(object, current())) return true;
    auto* end = engine::pathfinding::Search().Excluded.Last;
    for (auto* p = engine::pathfinding::Search().Excluded.First; p != end; ++p) if (*p == static_cast<std::uint32_t>(object->Identifier)) return false;
    // signature from call sites 0x14067d620/0x14067d8a0: rcx manager only, pointer rax; slots 70/69.
    using Get_Manager = void* (*)(void*);
    auto manager_slot = [](std::size_t slot) {
        void* receiver = *engine::modes::Manager_Field<void*,0x38>();
        return (*static_cast<Get_Manager**>(receiver))[slot](receiver);
    };
    void* manager = manager_slot(70);
    if (!manager) return true;
    game_stl::Vector<void*> peers{};
    Collect_Collision_Peers_UU(manager, current(), &peers);
    bool result = [&] {
        for (auto* p = peers.First; p != peers.Last; ++p) if (*p == object) return false;
        const auto category = object->Type->Category;
        if (engine::pathfinding::Query().Enabled && category < current()->Type->Category) return true;
        const auto mask = alternate ? engine::pathfinding::Query().Mask : engine::pathfinding::Query().AlternateMask;
        if ((mask & 1) && category == 5 && !object->Special) return true;
        const auto movement = Classify_Movement_Collision_PU(object, nullptr);
        if (movement) {
            if ((movement & mask) != movement) return false;
            if (!(movement & 0x3c) || !object->Movement || !object->Movement->Enabled) return true;
            const float origin_y = current()->Position[1];
            const float origin_x = current()->Position[0];
            float direction[2];
            auto* pair = Degrees_To_Cos_Sin_LB_Entry(&current()->Angle, direction);
            float x = pair[0], y = pair[1];
            const float length = foundation::Square_Root(x * x + y * y);
            if (static_cast<double>(length) > 0.0) { const float inverse = 1.0f / length; x *= inverse; y *= inverse; }
            const float dot = x * (object->Position[0] - origin_x) + y * (object->Position[1] - origin_y);
            // Original compares the promoted float against double -0.001 at RIP 0x140869970.
            if (static_cast<double>(dot) < -0.001) return true;
        } else {
            if (GameObject_Can_Move_OT(object) || GameObjectClass_Is_Locomotor_State24_OI(object)) return false;
            const auto flags = engine::pathfinding::Query().Mode;
            if ((flags & 4) && static_cast<std::uint32_t>(category) - 2U < 3) return true;
            if (!(flags & 2)) {
                if (!(flags & 1)) return false;
                void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->Owner);
                if (!owner) return false;
                void* other = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), current()->Owner);
                if (!other || collision::Owners_Related(owner, other)) return false;
            }
        }
        if (!manager_slot(69)) return false;
        void* reference = Find_Referenced_List_Member_KS(manager, object, current());
        if (!reference) return true;
        // signature from call site 0x14067d8cc: rcx reference only, al predicate; slot 11.
        using Predicate = bool (*)(void*);
        return !(*static_cast<Predicate**>(reference))[11](reference);
    }();
    if (peers.First) game_stl::Deallocate_Bytes(peers.First, static_cast<std::uint64_t>(peers.End - peers.First) * 8);
    return result;
}
REIMPL_REPLACE(0x14067d580, leaf::Reject_Collision_Peer_VA);
namespace {
struct Countdown_Type_VA {
    std::uint8_t Padding00[0xc7]; std::uint8_t Announce;
    std::uint8_t Paddingc8[0x30]; game_stl::String Name;
    std::uint8_t Padding118[0x14b0]; game_stl::String Cue_Prefix;
};
static_assert(offsetof(Countdown_Type_VA, Announce) == 0xc7);
static_assert(offsetof(Countdown_Type_VA, Name) == 0xf8);
static_assert(offsetof(Countdown_Type_VA, Cue_Prefix) == 0x15c8);
struct Countdown_VA {
    std::uint8_t Padding00[8]; Countdown_Type_VA* Type; std::uint32_t Padding10;
    std::uint32_t Pair[2]; float Previous;
};
static_assert(offsetof(Countdown_VA, Type) == 8);
static_assert(offsetof(Countdown_VA, Pair) == 0x14);
static_assert(offsetof(Countdown_VA, Previous) == 0x1c);
}
bool Announce_Countdown_VA(void*, void* timer) {
    auto* countdown = static_cast<Countdown_VA*>(timer);
    const float previous = countdown->Previous;
    const float remaining = Pair_Span_Over_Global_Divisor(countdown->Pair);
    if (previous == remaining || countdown->Type->Announce != 1 || !countdown->Type->Cue_Prefix.Size) return false;
    const auto old_integer = _mm_cvttss_si32(_mm_set_ss(previous));
    const auto integer = _mm_cvttss_si32(_mm_set_ss(remaining));
    std::int32_t announced;
    bool minutes = false;
    // jbe after comiss includes unordered, so NaN follows the minutes arm.
    if (10.0f > remaining) {
        if (old_integer == integer) return false;
        announced = static_cast<std::int32_t>(static_cast<std::uint32_t>(integer) + 1U);
    } else if (60.0f > remaining) {
        if (old_integer / 10 == integer / 10) return false;
        announced = static_cast<std::int32_t>(static_cast<std::uint32_t>(integer) + 1U);
    } else {
        announced = integer / 60 + 1;
        if (old_integer / 60 + 1 == announced) return false;
        minutes = true;
    }
    Debug_Printf_RZ(minutes ? "%s: %d minutes (%.2f seconds) remaining\n" : "%s: %d (%.2f) seconds remaining\n",
                    countdown->Type->Name.c_str(), announced, static_cast<double>(remaining));
    // Build the speech key from the live prefix without a fixed-size concatenation buffer.
    const auto cue = std::string(countdown->Type->Cue_Prefix.c_str()) + std::to_string(announced)
                   + (minutes ? "_Minutes" : "_Seconds");
    game_stl::String name{};
    game_stl::Construct_Empty(&name);
    Assign_String_TA(&name, cue.c_str(), cue.size());
    auto& speech = audio::Speech_Database();
    auto* event = audio::Find_Speech_Event(speech, name);
    game_stl::Tidy(&name);
    const bool queued = audio::Queue_Speech(speech, event);
    static const bool diagnostic = engine::development::Background() &&
        engine::development::Environment("EAW_FORK_DEFEND_UPGRADE") == "1";
    if (diagnostic) {
        std::fprintf(stderr, "Fork countdown: type=%s remaining=%.6f cue=%s found=%u queued=%u\n",
                     countdown->Type->Name.c_str(), remaining, cue.c_str(), unsigned(event != nullptr), unsigned(queued));
    }
    if (!queued) return false;
    if (!event || !*engine::simulation::Auto_Resolve_Field<void*,0x10>() || static_cast<std::int32_t>(event->Text.Last - event->Text.First) <= 0) return false;
    const char* key = event->Text.First->c_str();
    if (!key) return false;
    void* localized = Find_Localized_Text_UP(localization::Master_As<void>(), key);
    game_stl::WString message;
    Copy_Construct_WString(&message, localized);
    if (message.Size) {
        float color[4];
        engine::graphics::Color_Constructor<float* (*)(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t)>(color, 255, 255, 255, 255);
        Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(), &message, color, 1, nullptr);

    }
    if (message.Capacity >= 8) game_stl::Deallocate_Bytes(message.Pointer, message.Capacity * 2 + 2);
    return false;
}
REIMPL_REPLACE(0x140401e50, leaf::Announce_Countdown_VA);
namespace {
struct Speed_Type_VA { std::uint8_t Padding00[0x35]; std::uint8_t Preserve_Speed; std::uint8_t Padding36[0x2382]; float Special_Maximum; };
static_assert(offsetof(Speed_Type_VA, Preserve_Speed) == 0x35);
static_assert(offsetof(Speed_Type_VA, Special_Maximum) == 0x23b8);
struct Speed_Movement_VA {
    std::uint8_t Padding00[0x48]; std::uint32_t Mode;
    std::uint8_t Padding4c[0xa0]; float Speed;
    std::uint8_t Paddingf0[0x68]; float Requested;
    std::uint8_t Padding15c[0x157]; std::uint8_t Special;
};
static_assert(offsetof(Speed_Movement_VA, Mode) == 0x48);
static_assert(offsetof(Speed_Movement_VA, Speed) == 0xec);
static_assert(offsetof(Speed_Movement_VA, Requested) == 0x158);
static_assert(offsetof(Speed_Movement_VA, Special) == 0x2b3);
struct Speed_Object_VA {
    std::uint8_t Padding00[0x78]; float Position[3]; float Angles[3];
    std::uint8_t Padding90[0x18]; Speed_Movement_VA* Movement;
    std::uint8_t Paddingb0[0x1e8]; Speed_Type_VA* Type;
};
static_assert(offsetof(Speed_Object_VA, Position) == 0x78);
static_assert(offsetof(Speed_Object_VA, Angles) == 0x84);
static_assert(offsetof(Speed_Object_VA, Movement) == 0xa8);
static_assert(offsetof(Speed_Object_VA, Type) == 0x298);
struct Speed_Controller_VA { void* Vtable; std::uint8_t Padding08[0x20]; Speed_Object_VA* Object; };
static_assert(offsetof(Speed_Controller_VA, Object) == 0x28);
struct Speed_Path_VA { std::uint8_t Padding00[0x60]; std::uint32_t Index; std::uint8_t Padding64[8]; std::uint8_t Turning; std::uint8_t Enabled; };
static_assert(offsetof(Speed_Path_VA, Index) == 0x60);
static_assert(offsetof(Speed_Path_VA, Turning) == 0x6c);
static_assert(offsetof(Speed_Path_VA, Enabled) == 0x6d);
struct Speed_Factor_VA { std::uint32_t Unknown; float Factor; };
static_assert(offsetof(Speed_Factor_VA, Factor) == 4);
float Minimum_SSE_VA(float first, float second) { return first < second ? first : second; }
}
bool Update_Path_Speed_VA(void* self) {
    auto* controller = static_cast<Speed_Controller_VA*>(self);
    auto* movement = controller->Object->Movement;
    auto* type = controller->Object->Type;
    auto* path = static_cast<Speed_Path_VA*>(collision::Collision_Last_Ticket(movement));
    float maximum = collision::Collision_Type_Speed(type, controller->Object);
    const float heading_limit = Scaled_Field_38C_By_Mode(type);
    // signature from call sites 0x14061cd4d/0x14061d187: rcx controller only, xmm0 float; slots 92/91.
    using Get_Float = float (*)(void*);
    const float deceleration = (*static_cast<Get_Float**>(self))[92](self);
    float desired = maximum;
    if (movement->Special) desired = maximum = type->Special_Maximum;
    // signature from call site 0x14061cd77: rcx controller only, al predicate; slot 57.
    using Predicate = bool (*)(void*);
    auto stop_if_zero = [&] {
        if (desired == 0.0f) tiny::Set_Dword_Field<0x48>(movement, 0x14);
    };
    if ((*static_cast<Predicate**>(self))[57](self)) { desired = movement->Requested; stop_if_zero(); }
    if (!path || !path->Enabled) desired = deceleration;
    std::uint8_t immediate = 0;
    const float speed = movement->Speed;
    if (path) {
        float angles[3];
        std::memcpy(angles, controller->Object->Angles, 12);
        float heading[4];
        Compute_Current_Path_Heading_UR(self, heading, 0);
        const bool aligned = reimpl::original<bool (*)(void*, void*, float)>(0x14020afe0)(angles, heading, heading_limit);
        if (!path->Turning && !aligned && movement->Mode != 0x12) {
            auto* factor = static_cast<Speed_Factor_VA*>(Gated_Vector_Element_JN(path, path->Index));
            const float limited = factor->Factor * maximum;
            if (desired > limited) { if (!(limited > desired)) desired = factor->Factor * maximum; stop_if_zero(); }
        }
        auto* next = static_cast<Speed_Factor_VA*>(Gated_Pointer_Element_QF(path, path->Index + 1U));
        const float next_speed = next->Factor * maximum;
        if (speed > next_speed && movement->Mode != 0x12) {
            const double stopping_distance = static_cast<double>(speed * speed - next_speed * next_speed) / (static_cast<double>(deceleration) * 2.0);
            float bisector[4];
            behaviors::Locomotor_Path_Bisector(path, bisector, controller->Object);
            float delta[3]{};
            if (Get_Path_Segment_Delta(path, path->Index, delta)) {
                delta[2] = 0.0f;
                Normalize_Vector3_Fast_BP(delta);
                float pair[2];
                auto* direction = Degrees_To_Cos_Sin_LB_Entry(controller->Object->Angles, pair);
                float unused_direction[3]{direction[0], direction[1], 0.0f};
                Normalize_Vector3_Fast_BP(unused_direction);
                float x = delta[0], y = delta[1];
                const float origin_y = controller->Object->Position[1], origin_x = controller->Object->Position[0];
                const float length = foundation::Square_Root(y * y + x * x);
                if (static_cast<double>(length) > 0.0) { const float inverse = 1.0f / length; x *= inverse; y *= inverse; }
                const float perpendicular_x = -bisector[3], perpendicular_y = bisector[2];
                const float absolute_dot = static_cast<float>(foundation::Absolute(static_cast<double>(perpendicular_y * y + x * perpendicular_x)));
                const float cross = x * perpendicular_y - y * perpendicular_x;
                if (absolute_dot != 1.0f && cross != 0.0f) {
                    const float t = ((bisector[0] - origin_x) * y - (bisector[1] - origin_y) * x) / cross;
                    const float dx = origin_x - (bisector[0] + t * perpendicular_x);
                    const float dy = origin_y - (bisector[1] + t * perpendicular_y);
                    const float distance = foundation::Square_Root(dy * dy + dx * dx);
                    if (stopping_distance >= static_cast<double>(distance)) {
                        if (!(next_speed > desired)) desired = next_speed;
                        stop_if_zero();
                    }
                }
            }
        }
        // signature from call site 0x14061d109: rcx global manager only, pointer rax; slot 70.
        using Get_Manager = void* (*)(void*);
        void* receiver = *engine::modes::Manager_Field<void*,0x38>();
        void* manager = (*static_cast<Get_Manager**>(receiver))[70](receiver);
        if (manager && movement->Mode != 0x12) desired = Minimum_SSE_VA(Minimum_Collision_Speed_OK(manager, desired, controller->Object, &immediate), desired);
        if (movement->Mode == 0x14) {
            const auto kind = ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(controller->Object));
            desired = (((static_cast<std::uint32_t>(kind) - 2U) & 0xffffffbeU) == 0 && kind != 3 && type->Preserve_Speed) ? speed : deceleration;
        }
    }
    float updated = speed;
    if (desired > speed) {
        const float acceleration = (*static_cast<Get_Float**>(self))[91](self);
        updated += Minimum_SSE_VA(acceleration, desired - speed);
    } else if (speed > desired) {
        updated = immediate ? desired : speed - Minimum_SSE_VA(deceleration, speed - desired);
    }
    movement->Speed = 0.0f > updated ? 0.0f : Minimum_SSE_VA(maximum, updated);
    return false;
}
REIMPL_REPLACE(0x14061ccd0, leaf::Update_Path_Speed_VA);
namespace {
struct Ready_Player_VA { std::uint8_t Padding00[0x28]; game_stl::WString Name; std::uint32_t Padding48; std::int32_t Identifier; std::uint8_t Padding50[0x12]; std::uint8_t Active; };
static_assert(offsetof(Ready_Player_VA, Name) == 0x28);
static_assert(offsetof(Ready_Player_VA, Identifier) == 0x4c);
static_assert(offsetof(Ready_Player_VA, Active) == 0x62);
}
void Update_Player_Ready_Dialog_VA() {
    auto count = [] { return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>() - *::players::Primary_Field<std::intptr_t>()) >> 3); };
    std::int32_t row = 0;
    auto set_text = [](const char* key, void* text) {
        game_stl::String name{};
        game_stl::Construct_Empty(&name);
        Assign_String_TA(&name, key, std::strlen(key));
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Auto_Resolve_Vote().Dialog, reinterpret_cast<const std::string*>(&name), text);
        game_stl::Tidy(&name);
    };
    for (std::int32_t index = 0; index < count(); ++index) {
        auto* player = static_cast<Ready_Player_VA*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
        if (!player || !player->Active) continue;
        auto* displayed = &player->Name;
        const char* control = reimpl::at<const char*>(0x140a11040)[row];
        // signature from call site 0x1400870b0: rcx WString only, pointer rax; rdx is callback scratch.
        using Name_Callback = game_stl::WString* (*)(game_stl::WString*);
        auto callback = *engine::simulation::Auto_Resolve_Field<Name_Callback,0x8>();
        if (callback) displayed = callback(displayed);
        game_stl::WString name{};
        name.Size = displayed->Size;
        if (name.Size < 8) { std::memcpy(name.Buffer, displayed->c_str(), 16); name.Capacity = 7; }
        else {
            name.Capacity = name.Size | 7ULL;
            if (name.Capacity > 0x7ffffffffffffffeULL) name.Capacity = 0x7ffffffffffffffeULL;
            name.Pointer = static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&name, name.Capacity + 1));
            std::memmove(name.Pointer, displayed->c_str(), name.Size * 2 + 2);
        }
        set_text(control, &name);
        auto* record = reimpl::original<Record12_VA* (*)(void*, std::int32_t)>(0x140490780)(engine::modes::Global_Dialog_Votes(), player->Identifier);
        control = reimpl::at<const char*>(0x140a11080)[row];
        std::uintptr_t key = 0;
        if (record->State == 0) key = 0x140804c38;
        else if (record->State == 1) key = 0x140804c58;
        else if (record->State == 2) key = 0x140804c48;
        if (key) {
            // The name is constructed before localization, as in all three original arms.
            game_stl::String result_name{};
            game_stl::Construct_Empty(&result_name);
            Assign_String_TA(&result_name, control, std::strlen(control));
            void* localized = Find_Localized_Text_UP(localization::Master_As<void>(), reimpl::at<const char>(key));
            Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Auto_Resolve_Vote().Dialog, reinterpret_cast<const std::string*>(&result_name), localized);
            game_stl::Tidy(&result_name);
        }
        ++row;
        if (name.Capacity >= 8) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity * 2 + 2);
    }
    for (; row < 9; ++row) {
        for (const auto table : {0x140a11040ULL, 0x140a11080ULL}) {
            const char* key = reimpl::at<const char*>(table)[row];
            game_stl::String name{};
            game_stl::Construct_Empty(&name);
            Assign_String_TA(&name, key, std::strlen(key));
            Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Auto_Resolve_Vote().Dialog, reinterpret_cast<const std::string*>(&name), 0);
            game_stl::Tidy(&name);
        }
    }
    const auto now = engine::timing::Clock_Ticks();
    const auto elapsed = now - engine::timing::Clock_Origin();
    const auto start = engine::ui::Auto_Resolve_Vote().Started;
    const auto duration = *engine::config::Game_Constants_Field<std::uint32_t,0x2f4>() * 1000U;
    const auto remaining = elapsed - start < duration ? duration - elapsed + start : 0U;
    auto* buffer = reimpl::at<wchar_t>(0x140a61c40);
    Format_Wide_Counted_IY(buffer, 32, L"%2d", static_cast<std::int32_t>(remaining) / 1000);
    game_stl::WString timer{};
    timer.Capacity = 7;
    Assign_Wide_Text_TC(&timer, buffer, std::wcslen(buffer));
    auto name = Make_String_VA(0x140804c70, 19, false);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Auto_Resolve_Vote().Dialog, reinterpret_cast<const std::string*>(&name), &timer);
    game_stl::Tidy(&name);
    if (timer.Capacity >= 8) game_stl::Deallocate_Bytes(timer.Pointer, timer.Capacity * 2 + 2);
}
REIMPL_REPLACE(0x140087020, leaf::Update_Player_Ready_Dialog_VA);
namespace {
struct Preview_Owner_VA { std::uint8_t Padding[0x2b60]; void* Target; void* Depth; };
static_assert(offsetof(Preview_Owner_VA, Target) == 0x2b60);
static_assert(offsetof(Preview_Owner_VA, Depth) == 0x2b68);
struct Preview_Object_VA { std::uint8_t Padding[0x2a0]; void* Model; };
static_assert(offsetof(Preview_Object_VA, Model) == 0x2a0);
struct Preview_Hierarchy_VA { std::uint8_t Padding[0xc4]; std::uint32_t Enabled; };
static_assert(offsetof(Preview_Hierarchy_VA, Enabled) == 0xc4);
}
void* Render_Object_Preview_VA(void* self, void* object, const float* rgb, float intensity) {
    // signature from call sites 0x1403d1bc1/0x1403d1beb/0x1403d1c4d: rcx only, unused return; slot 0 AddRef.
    using Ref = void (*)(void*);
    auto reference = [](void* value, std::size_t slot) { (*static_cast<Ref**>(value))[slot](value); };
    void* storage = game_stl::Game_New(0x140);
    void* scene = storage ? Construct_Rts_Scene_US(storage) : nullptr;
    if (scene) reference(scene, 0);
    void* model = static_cast<Preview_Object_VA*>(object)->Model;
    // signature from call site 0x1403d1bda: rcx model, edx zero, pointer rax; slot 4.
    using Clone = void* (*)(void*, std::uint32_t);
    void* clone = (*static_cast<Clone**>(model))[4](model, 0);
    if (clone) reference(clone, 0);
    Set_Model_Animation_State_RO(clone, 0, 0, 1, 0.0f, 0.0f, 0.0f, 0);
    static_cast<Preview_Hierarchy_VA*>(game::Get_Hierarchy_Model(clone))->Enabled = 1;
    storage = game_stl::Game_New(0x48);
    void* camera = storage ? Construct_Camera_BT(storage) : nullptr;
    if (camera) reference(camera, 0);
    // signature from call site 0x1403d1c5a: rcx clone only, matrix pointer rax; slot 7.
    using Get_Matrix = const float* (*)(void*);
    const float* source = (*static_cast<Get_Matrix**>(clone))[7](clone);
    float matrix[12];
    std::memcpy(matrix, source, 48);
    // RIP constants 0x1408007dc/pi, 0x1408007d4/2, 0x1408007f4/360 verified.
    const float unit = (3.1415927410125732f * 2.0f) / 360.0f;
    Rotate_Matrix_Z_BP(matrix, unit * 150.0f);
    float target[3]{matrix[3], matrix[7], matrix[11]};
    // signature from call site 0x1403d1d3e: rcx clone, rdx matrix; slot 5.
    using Set_Pointer = void (*)(void*, const void*);
    (*static_cast<Set_Pointer**>(clone))[5](clone, matrix);
    float position[3]{target[0] + 0.0f, target[1] + 35.5f, target[2] + 15.0f};
    Translate_Camera_Local_BT(camera, position);
    // Original matrix local spans rbp-0x50 through saved xmm10 at rbp+0x10 (0x60 bytes).
    float look_at[24];
    Look_At_Matrix_CH(look_at, position, target, 0.0f);
    Copy_Block48_LS_Entry(camera, reinterpret_cast<const std::uint32_t*>(look_at));
    Set_Sub_Floats_LS_Entry(camera, unit * 45.0f, 1.0f);
    using Set_Light = void (*)(void*, std::int32_t, float, std::int32_t);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene, 0, 0.5f, -1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene, 1, intensity, -1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene, 2, intensity, -1);
    const float ambient[3]{0.05f, 0.05f, 0.07f};
    engine::graphics::Set_Game_Scene_Ambient(scene, reinterpret_cast<const std::uint32_t*>(ambient), -1);
    Set_Light_Direction_Angles_BW(scene, 0, unit * -30.0f, unit * 45.0f, -1);
    // signature from call sites 0x1403d1e85/0x1403d1e91: rcx scene, rdx object; slots 8/5.
    (*static_cast<Set_Pointer**>(scene))[8](scene, camera);
    (*static_cast<Set_Pointer**>(scene))[5](scene, clone);
    float background[3]{};
    if (rgb) { background[0] = rgb[0] / 255.0f; background[1] = rgb[1] / 255.0f; background[2] = rgb[2] / 255.0f; }
    Store_Packed_Rgb_Color_Components(background);
    auto* owner = static_cast<Preview_Owner_VA*>(self);
    using Begin = std::uint64_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uint8_t);
    void* texture = nullptr;
    if (static_cast<std::uint8_t>(reimpl::original<Begin>(0x14013ce10)(reinterpret_cast<std::uintptr_t>(owner->Target), reinterpret_cast<std::uintptr_t>(owner->Depth), 1, 1, 1))) {
        // signature from call site 0x1403d1f11: rcx scene, edx zero; slot 10.
        using Draw = void (*)(void*, std::uint32_t);
        (*static_cast<Draw**>(scene))[10](scene, 0);
        End_Scene_RW();
        void* resource = reimpl::original<void* (*)(void*)>(0x14013d250)(owner->Target);
        resource = Copy_Texture_For_Format_PS(resource, 0);
        storage = game_stl::Game_New(0x20);
        if (storage) texture = TextureClass_Construct_OZ(storage, resource);
    }
    // signature from call sites 0x1403d1f56..0x1403d1f81: rcx only, unused return; slot 1 Release.
    reference(scene, 1);
    if (camera) reference(camera, 1);
    reference(clone, 1);
    return texture;
}
REIMPL_REPLACE(0x1403d1b50, leaf::Render_Object_Preview_VA);
namespace {
// The original local DynamicVectorClass<int> starts empty with its heap bit clear;
// all reachable growth uses operator new[] and copies the old capacity, including unused cells.
struct Formation_Counts_VA {
    std::int32_t* Data = nullptr;
    std::int32_t Count = 0;
    std::int32_t Capacity = 0;
    void Append(std::int32_t value) {
        if (Count >= Capacity) {
            const auto growth = Capacity / 10 < 10 ? 10 : Capacity / 10;
            const auto capacity = Capacity + growth;
            auto* replacement = static_cast<std::int32_t*>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(capacity) * 4));
            if (Data) {
                for (std::int32_t i = 0; i < Capacity; ++i) replacement[i] = Data[i];
                game_stl::Game_Delete(Data, 0);
            }
            Data = replacement;
            Capacity = capacity;
        }
        Data[Count++] = value;
    }
};
struct Formation_Movement_VA { std::uint8_t Padding00[8]; float Position[3]; std::uint8_t Padding14[0x24]; float Angles[3]; std::uint8_t Padding44[0x188]; std::int32_t Grid_X; std::int32_t Grid_Y; };
static_assert(offsetof(Formation_Movement_VA, Position) == 8);
static_assert(offsetof(Formation_Movement_VA, Angles) == 0x38);
static_assert(offsetof(Formation_Movement_VA, Grid_X) == 0x1cc);
static_assert(offsetof(Formation_Movement_VA, Grid_Y) == 0x1d0);
struct Formation_Members_VA { std::uint8_t Padding00[0x10]; void** Members; std::int32_t Count; std::uint8_t Padding1c[0x88]; float Position[3]; float Target[3]; };
static_assert(offsetof(Formation_Members_VA, Members) == 0x10);
static_assert(offsetof(Formation_Members_VA, Count) == 0x18);
static_assert(offsetof(Formation_Members_VA, Position) == 0xa4);
static_assert(offsetof(Formation_Members_VA, Target) == 0xb0);
struct Formation_Object_VA { std::uint8_t Padding00[0x50]; std::uint32_t Identifier; std::uint8_t Padding54[0x24]; float Position[3]; float Angles[3]; std::uint8_t Padding90[0x18]; Formation_Movement_VA* Movement; std::uint8_t Paddingb0[0x60]; Formation_Members_VA* Members; std::uint8_t Padding118[0x230]; std::uint8_t Formation; };
static_assert(offsetof(Formation_Object_VA, Identifier) == 0x50);
static_assert(offsetof(Formation_Object_VA, Position) == 0x78);
static_assert(offsetof(Formation_Object_VA, Angles) == 0x84);
static_assert(offsetof(Formation_Object_VA, Movement) == 0xa8);
static_assert(offsetof(Formation_Object_VA, Members) == 0x110);
static_assert(offsetof(Formation_Object_VA, Formation) == 0x348);
using Formation_Owner_VA=engine::modes::Space_Entry_Formation_State;
void Formation_Sin_Cos_VA(float radians, float& cosine, float& sine) {
    std::uint32_t bits;
    std::memcpy(&bits, &radians, 4);
    cosine = (bits & 0x7f800000U) <= 0x1d000000U ? 1.0f : foundation::Cosine(radians);
    sine = (bits & 0x7f800000U) <= 0x1d000000U ? radians : foundation::Sine(radians);
}
void Set_Formation_Object_VA(Formation_Object_VA* object, const float* position, const float* angles, void* manager) {
    Set_Object_Position_Pair(object, angles);
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object), position, 1);
    std::memcpy(object->Movement->Position, position, 12);
    std::memcpy(object->Movement->Angles, object->Angles, 12);
    if (manager) Remove_Object_From_Coordinators_NM(manager, object);
    Ensure_Movement_Coordinator_UQ(object);
}
}
bool Set_Transport_Ship_Formation_VA(void* self, std::int32_t index, std::int32_t count, const float* bounds, void* anchor_pointer) {
    if (!count) return false;
    float size[3];
    Squad_Bounds_Size_OW(self, index, size);
    auto columns = _mm_cvttss_si32(_mm_set_ss(foundation::Square_Root(static_cast<float>(count)) + 0.99f));
    if (columns <= 1) columns = 2;
    Formation_Counts_VA rows;
    do {
        const auto row = columns <= count ? columns : count;
        count -= row;
        rows.Append(row);
    } while (count > 0);
    auto* anchor = static_cast<Formation_Object_VA*>(anchor_pointer);
    const float origin_x = anchor->Position[0], origin_y = anchor->Position[1], heading = anchor->Angles[2];
    float y = -bounds[1] - 200.0f;
    // signature from call site 0x1404fecc2: rcx global manager only, pointer rax; slot 69.
    using Get_Manager = void* (*)(void*);
    void* receiver = *engine::modes::Manager_Field<void*,0x38>();
    void* manager = (*static_cast<Get_Manager**>(receiver))[69](receiver);
    std::int64_t object_index = 0;
    auto* owner = static_cast<Formation_Owner_VA*>(self);
    const float row_spacing = size[1] + 20.0f;
    const float half_width = size[0] * 0.5f;
    for (std::int32_t row = 0; row < rows.Count; ++row) {
        const auto row_count = rows.Data[row];
        const float start = half_width - (static_cast<float>(row_count) * size[0] + static_cast<float>(row_count - 1) * 20.0f) / 2.0f;
        for (std::int32_t column = 0; column < row_count; ++column) {
            auto* object = static_cast<Formation_Object_VA*>(owner->Categories[index].Vector[object_index]);
            float position[3]{static_cast<float>(column) * (size[0] + 20.0f) + start, y, object->Position[2]};
            float degrees = heading + 270.0f;
            if (degrees > 360.0f) degrees -= 360.0f;
            float cosine, sine;
            Formation_Sin_Cos_VA(degrees * ((3.1415927410125732f * 2.0f) / 360.0f), cosine, sine);
            const float x = position[0], old_y = position[1];
            position[0] = (cosine * x - sine * old_y) + origin_x;
            position[1] = (sine * x + cosine * old_y) + origin_y;
            reimpl::original<void (*)(std::uint32_t, const char*, ...)>(0x14027d370)(0x10, "Set_Transport_Ship_Formation -- Ship %d - %.2f, %.2f\n", object->Identifier, static_cast<double>(position[0]), static_cast<double>(position[1]));
            Set_Formation_Object_VA(object, position, anchor->Angles, manager);
            ++object_index;
        }
        y -= row_spacing;
    }
    if (rows.Data) game_stl::Game_Delete(rows.Data, 0);
    return true;
}
REIMPL_REPLACE(0x1404fea10, leaf::Set_Transport_Ship_Formation_VA);
namespace {
void* Formation_Grid_VA() {return engine::modes::fighter_cells::Get();}
}
float Set_Screen_Formation_VA(void* self, std::int32_t index, std::int32_t count, float radius, void* anchor_pointer) {
    if (!count) return radius;
    float size[3];
    Squad_Bounds_Size_OW(self, index, size);
    const float diameter = foundation::Square_Root((size[1] * size[1] + size[0] * size[0]) + size[2] * size[2]);
    const float half = diameter * 0.5f;
    radius = half + radius;
    const float initial_radius = radius;
    const float arc = 3.1415927410125732f * 1.25f;
    Formation_Counts_VA rings;
    do {
        const float minimum = diameter * 3.0f;
        const float circumference = arc * radius;
        const float length = minimum > circumference ? minimum : circumference;
        const auto capacity = _mm_cvttss_si32(_mm_set_ss(length / half));
        const auto ring_count = capacity <= count ? capacity : count;
        rings.Append(ring_count);
        radius += half;
        count -= ring_count;
    } while (count > 0);
    auto* anchor = static_cast<Formation_Object_VA*>(anchor_pointer);
    const float origin_x = anchor->Position[0], origin_y = anchor->Position[1], heading = anchor->Angles[2];
    float ring_radius = initial_radius;
    std::int64_t object_index = 0;
    auto* owner = static_cast<Formation_Owner_VA*>(self);
    for (std::int32_t ring = 0; ring < rings.Count; ++ring) {
        const auto ring_count = rings.Data[ring];
        float angle = ring_count == 1 ? 90.0f : 337.5f;
        const float step = ring_count == 1 ? 90.0f : 225.0f / static_cast<float>(ring_count - 1);
        // signature from call site 0x1404fe390: rcx global manager only, pointer rax; slot 69.
        using Get_Manager = void* (*)(void*);
        void* receiver = *engine::modes::Manager_Field<void*,0x38>();
        void* manager = (*static_cast<Get_Manager**>(receiver))[69](receiver);
        const float zero = ring_radius * 0.0f;
        for (std::int32_t i = 0; i < ring_count; ++i) {
            auto* object = static_cast<Formation_Object_VA*>(owner->Categories[index].Vector[object_index++]);
            float degrees = (heading + angle) + 270.0f;
            while (degrees > 360.0f) degrees -= 360.0f;
            while (degrees < 0.0f) degrees += 360.0f;
            float cosine, sine;
            Formation_Sin_Cos_VA(degrees * ((3.1415927410125732f * 2.0f) / 360.0f), cosine, sine);
            float position[3]{origin_x + (cosine * ring_radius - sine * zero), origin_y + (sine * ring_radius + cosine * zero), object->Position[2]};
            reimpl::original<void (*)(std::uint32_t, const char*, ...)>(0x14027d370)(0x10, "Set_Screen_Formation -- Ship %d - %.2f, %.2f\n", object->Identifier, static_cast<double>(position[0]), static_cast<double>(position[1]));
            Set_Formation_Object_VA(object, position, anchor->Angles, manager);
            if (object->Formation != 0xff) {
                auto* members = object->Members;
                // GameObjectClass / IRootClass slot 2, Get_Interface(0x16), at 0x1404fe5bc.
                void* interface_pointer = reinterpret_cast<IRootClass*>(object)->Get_Interface(0x16);
                void* type = Owner_Ext110_Ptr_50_Or_Null(interface_pointer);
                Select_Grid_Position_TY(Formation_Grid_VA(), object);
                const auto x = object->Movement->Grid_X, y = object->Movement->Grid_Y;
                Add_Object_To_Member_Grid_RZ(Formation_Grid_VA(), object, x, y);
                std::memcpy(members->Position, position, 12);
                std::memcpy(members->Target, position, 12);
                gameobject::Set_Team_Destination(interface_pointer, position);
                Update_Formation_Local_Positions_NX(interface_pointer);
                const auto member_count = members->Count;
                for (std::int32_t member_index = 0; member_index < member_count; ++member_index) {
                    Int_Triple_Table_Get(type, size, member_index);
                    float member_heading = heading;
                    if (heading > 360.0f) member_heading -= 360.0f;
                    Formation_Sin_Cos_VA(member_heading * ((3.1415927410125732f * 2.0f) / 360.0f), cosine, sine);
                    const float x_local = size[0] * cosine - sine * size[1];
                    const float y_local = size[1] * cosine + sine * size[0];
                    auto* member = member_index < members->Count ? static_cast<Formation_Object_VA*>(members->Members[member_index]) : nullptr;
                    size[0] = x_local + position[0]; size[1] = y_local + position[1]; size[2] = member->Position[2];
                    Set_Object_Position_Pair(member, anchor->Angles);
                    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(member), size, 1);
                    std::memcpy(member->Movement->Position, position, 12);
                    std::memcpy(member->Movement->Angles, object->Angles, 12);
                }
            }
            angle += step;
        }
        ring_radius += diameter;
    }
    if (rings.Data) game_stl::Game_Delete(rings.Data, 0);
    return radius;
}
REIMPL_REPLACE(0x1404fdfb0, leaf::Set_Screen_Formation_VA);
namespace {
struct Drag_Flag_VA { std::uint8_t Padding[0x30]; std::uint8_t Changed; };
static_assert(offsetof(Drag_Flag_VA, Changed) == 0x30);
struct Drag_Object_VA {
    std::uint8_t Padding00[0x50]; std::uint32_t Identifier; std::uint8_t Padding54[0x15c]; Drag_Flag_VA* Flag;
    std::uint8_t Padding1b8[0xe0]; void* Type; std::uint8_t Padding2a0[0x10]; Drag_Object_VA* Parent;
    std::uint8_t Padding2b8[0x7e]; std::uint8_t Parent_Index; std::uint8_t Drag_Index;
};
static_assert(offsetof(Drag_Object_VA, Identifier) == 0x50);
static_assert(offsetof(Drag_Object_VA, Flag) == 0x1b0);
static_assert(offsetof(Drag_Object_VA, Type) == 0x298);
static_assert(offsetof(Drag_Object_VA, Parent) == 0x2b0);
static_assert(offsetof(Drag_Object_VA, Parent_Index) == 0x336);
static_assert(offsetof(Drag_Object_VA, Drag_Index) == 0x337);
struct Drag_Owner_VA {
    std::uint8_t Padding00[0xdfc]; std::int32_t Count;
    std::uint8_t Paddinge00[0x1350]; Drag_Object_VA* Object;
    std::uint8_t Padding2158[0x51]; std::uint8_t Multiple;
};
static_assert(offsetof(Drag_Owner_VA, Count) == 0xdfc);
static_assert(offsetof(Drag_Owner_VA, Object) == 0x2150);
static_assert(offsetof(Drag_Owner_VA, Multiple) == 0x21a9);
struct Drag_Event_VA { std::uint8_t Padding[0xa8]; std::int32_t Index; };
static_assert(offsetof(Drag_Event_VA, Index) == 0xa8);
struct Drag_Vector_VA {
    void* Vtable;
    Drag_Object_VA** Data;
    std::int32_t Count;
    std::uint32_t Capacity;
    void Append(Drag_Object_VA* object) {
        const auto capacity = static_cast<std::int32_t>(Capacity & 0x7fffffffU);
        if (Count >= capacity) {
            const auto grown = capacity + (capacity / 10 < 10 ? 10 : capacity / 10);
            auto* replacement = static_cast<Drag_Object_VA**>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(grown) * 8));
            if (Data) {
                for (std::int32_t i = 0; i < capacity; ++i) replacement[i] = Data[i];
                game_stl::Game_Delete(Data, 0);
            }
            Data = replacement; Capacity = static_cast<std::uint32_t>(grown);
        }
        Data[Count++] = object;
    }
    void Free() {
        if (!Data) return;
        if (Capacity & 0x80000000U) HeapFree(GetProcessHeap(), 0, Data);
        else game_stl::Game_Delete(Data, 0);
    }
};
static_assert(offsetof(Drag_Vector_VA, Vtable) == 0);
static_assert(offsetof(Drag_Vector_VA, Data) == 8);
static_assert(offsetof(Drag_Vector_VA, Count) == 0x10);
static_assert(offsetof(Drag_Vector_VA, Capacity) == 0x14);
static_assert(sizeof(Drag_Vector_VA) == 0x18);
}
void Drag_Unit_Callback_VA(void* self, void* event, void* control) {
    auto* owner = static_cast<Drag_Owner_VA*>(self);
    auto* selected = reinterpret_cast<Drag_Object_VA*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control), 0));
    auto* target = owner->Object;
    if (!static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(target->Type, target)) || selected->Drag_Index == 0xff) return;
    void* type = GameObject_Get_Effective_Type_OV(selected);
    if (Flags_Mask_Test_Or_Call_810(owner->Object->Type, type)) return;
    const auto index = static_cast<Drag_Event_VA*>(event)->Index;
    void* player = Current_Pointer(::players::Primary_Field<void>());
    if (!Child_Id_Lookup_Then_Flag_Clear(target, player, 1)) {
        if (!Value_Not_In_List(engine::tutorial::Field<void>(0x0), reinterpret_cast<std::uint64_t>(target))) return;
        // GameObjectClass / IRootClass slot 2 Get_Interface(0x13), 0x1403d7279.
        void* interface_pointer = reinterpret_cast<IRootClass*>(selected)->Get_Interface(0x13);
        using Ref = void (*)(void*);
        auto ref = [](void* object, std::size_t slot) { (*static_cast<Ref**>(object))[slot](object); };
        bool create = true;
        if (interface_pointer) {
            // signature from call sites 0x1403d728a/0x1403d7292: rcx interface only, slot 0 ref / slot 39 al predicate.
            ref(interface_pointer, 0);
            using Predicate = std::uint8_t (*)(void*);
            create = (*static_cast<Predicate**>(interface_pointer))[39](interface_pointer) == 1;
        }
        if (create) {
            auto* outgoing = events::Create_Single_Invasion(
                reinterpret_cast<GameObjectClass*>(selected), reinterpret_cast<GameObjectClass*>(target));
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), outgoing);
        }
        // signature from call site 0x1403d736b: rcx interface only, unused return; slot 1 release.
        if (interface_pointer) ref(interface_pointer, 1);
        return;
    }
    const auto maximum = Owned_Named_Category_Count(0x60);
    if (owner->Count >= maximum) return;
    auto* parent = selected->Parent;
    if (!parent || parent->Parent_Index == 0xff) {
        if (parent == owner->Object) {
            reimpl::original<void (*)(void*, void*, std::int32_t)>(0x1403df5a0)(self, selected, -1);
            Reorder_Gui_Indices_SN(self, index - 0x60, maximum, selected);
            if (selected->Flag) selected->Flag->Changed = 1;
        }
    } else {
        Reorder_Gui_Indices_SN(self, index - 0x60, maximum, selected);
        Drag_Vector_VA objects{};
        // signature from call site 0x1403d6d83: rcx control only, eax count; slot 60.
        using Get_Count = std::int32_t (*)(void*);
        if (!owner->Multiple || (*static_cast<Get_Count**>(control))[60](control) == 0) objects.Append(selected);
        else {
            const auto available = *engine::config::Game_Constants_Field<std::int32_t,0x10c8>() - owner->Count;
            if (available > 0) {
                Drag_Vector_VA contained{};
                engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
                Append_Contained_Objects_CF(selected->Parent, &contained, 1);
                auto* common_parent = selected->Parent;
                void* selected_type = Tail_To_1403973b0_If_Nonnull(self, selected);
                for (std::int32_t i = 0; i < contained.Count; ++i) {
                    auto* candidate = contained.Data[i];
                    if (candidate->Parent == common_parent && Tail_To_1403973b0_If_Nonnull(self, candidate) == selected_type) {
                        objects.Append(candidate);
                        if (objects.Count == available) break;
                    }
                }
                contained.Free();
            }
        }
        auto send = [&](Drag_Object_VA* object, std::uint32_t target_id, std::int32_t kind) {
            void* storage = game_stl::Game_New(0x68);
            void* outgoing = storage ? Construct_FleetManagementEvent_Entry(storage) : nullptr;
            Set_Object_Reference_Ids(outgoing, owner->Object->Identifier, target_id, object->Identifier, kind, 0, 0x3fffff, 0x3fffff);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), outgoing);
        };
        for (std::int32_t i = 0; i < objects.Count; ++i) send(objects.Data[i], parent->Identifier, 2);
        for (std::int32_t i = 0; i < objects.Count; ++i) {
            auto* object = objects.Data[i];
            if (object->Flag) object->Flag->Changed = 1;
            send(object, 0x3fffff, 5);
        }
        owner->Count += objects.Count;
        objects.Free();
    }
    struct Story_Manager_VA { std::uint8_t Padding[0xa0]; std::uint8_t Trigger; };
    static_assert(offsetof(Story_Manager_VA, Trigger) == 0xa0);
    auto* manager = *engine::modes::Manager_Field<Story_Manager_VA*,0x38>();
    Post_Generic_Story_Trigger_UR(&manager->Trigger, "drag_unit");
}
REIMPL_REPLACE(0x1403d6c50, leaf::Drag_Unit_Callback_VA);

namespace {
// Player setup faction/style records, fields read by 0x1400fa1c0.
struct Setup_Faction_VA {
    std::uint8_t Padding00[0x88]; game_stl::WString Name;
    std::uint8_t Paddinga8[0x2000]; std::uint8_t Enabled;
};
static_assert(offsetof(Setup_Faction_VA, Name) == 0x88);
static_assert(offsetof(Setup_Faction_VA, Enabled) == 0x20a8);
struct Setup_Style_VA {
    game_stl::WString Text; void* Font; std::uint32_t Size;
    float Primary[4]; float Secondary[4]; std::uint8_t Flag4c, Flag4d;
    std::uint8_t Padding4e[2]; float Scale; std::uint32_t Flags;
};
static_assert(offsetof(Setup_Style_VA, Text) == 0);
static_assert(offsetof(Setup_Style_VA, Font) == 0x20);
static_assert(offsetof(Setup_Style_VA, Size) == 0x28);
static_assert(offsetof(Setup_Style_VA, Primary) == 0x2c);
static_assert(offsetof(Setup_Style_VA, Secondary) == 0x3c);
static_assert(offsetof(Setup_Style_VA, Flag4c) == 0x4c);
static_assert(offsetof(Setup_Style_VA, Flag4d) == 0x4d);
static_assert(offsetof(Setup_Style_VA, Scale) == 0x50);
static_assert(offsetof(Setup_Style_VA, Flags) == 0x54);
static_assert(sizeof(Setup_Style_VA) == 0x58);
}
void Initialize_Player_Setup_Dialog_VA(std::int32_t dialog, std::uint8_t flag, std::int32_t mode) {
    engine::ui::Current_UI_Dialog() = dialog;
    *reimpl::at<std::int32_t>(0x140a11f8c) = mode;
    *reimpl::at<std::int32_t>(0x140a62284) = reimpl::original<std::int32_t (*)(std::int32_t)>(0x14028ab20)(mode);
    if (*reimpl::at<std::int32_t>(0x140a11f8c) == 1) *player_profile::Field<std::uint32_t>(&PlayerProfileClass::Team) = flag == 0;
    *reimpl::at<std::uint8_t>(0x140a62280) = flag;
    Clear_Connections_QD(net::Primary_Connections());
    auto key = [](std::uintptr_t table, std::int32_t row) {
        const char* name = reimpl::at<const char*>(table)[row];
        game_stl::String text{}; game_stl::Construct_Empty(&text);
        Assign_String_TA(&text, name, std::strlen(name)); return text;
    };
    auto add = [](game_stl::String* name, void* text, std::int32_t index, void* primary, void* secondary) {
        engine::ui::Add_Named_Combobox_Item(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Current_UI_Dialog(), reinterpret_cast<const std::string*>(name), text, index, primary, secondary, 0, 0);
    };

    for (std::int32_t row = 0; row < 9; ++row) {
        auto name = key(0x140a11f90, row);
        auto* source = static_cast<Setup_Style_VA*>(Find_Override_Record_KW(engine::ui::Primary_GUI_Field<void,0>(), static_cast<std::uint32_t>(engine::ui::Current_UI_Dialog()), &name, 0xc));
        Setup_Style_VA style;
        Copy_Construct_WString(&style.Text, &source->Text);
        style.Font = source->Font; style.Size = source->Size;
        Copy_Float4(style.Primary, source->Primary); Copy_Float4(style.Secondary, source->Secondary);
        style.Flag4c = source->Flag4c; style.Flag4d = source->Flag4d; style.Scale = source->Scale; style.Flags = source->Flags;
        game_stl::Tidy(&name);
        std::int32_t visible = 0;
        for (std::int32_t i = 0; i < engine::factions::Primary().Objects.ActiveCount; ++i) {
            auto* faction = (reinterpret_cast<Setup_Faction_VA**>(engine::factions::Primary().Objects.Vector))[i];
            if (faction && faction->Enabled) {
                name = key(0x140a11f90, row);
                add(&name, &faction->Name, visible++, style.Primary, style.Secondary);
                game_stl::Tidy(&name);
            }
        }
          game_stl::Tidy(&style.Text);
    }
    for (std::int32_t row = 0; row < 9; ++row) {
        for (std::int32_t index = 0; index < 9; ++index) {
            float color[4]; Copy_Float4(color, static_cast<const float*>(players::Lookup_Color(index)));
            auto label = Make_String_VA(0x140817cdc, 1, true); // Original label is byte FE, not a space.
            game_stl::WString text; Convert_Ansi_Wide_UC(&text, &label); game_stl::Tidy(&label);
            auto name = key(0x140a11fe0, row); add(&name, &text, index, color, color);
            game_stl::Tidy(&name); game_stl::Tidy(&text);
        }
        float green[4]; engine::graphics::Color_Constructor<float* (*)(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t)>(green, 0, 255, 0, 255);
        auto image = Make_String_VA(0x140816ac8, 15, true);
        auto name = key(0x140a120d0, row);
        Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(), dialog, reinterpret_cast<const std::string*>(&name), reinterpret_cast<const std::string*>(&image), green, 2, 0);
        game_stl::Tidy(&name); game_stl::Tidy(&image);
        name = key(0x140a120d0, row);
        Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(), dialog, reinterpret_cast<const std::string*>(&name), 0);
        game_stl::Tidy(&name);
    }
    for (std::int32_t row = 0; row < 9; ++row) {
        for (std::int32_t team = 0; team < *engine::config::Game_Constants_Field<std::int32_t,0x11e68>(); ++team) {
            auto* localized = static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_MP_TEAM_NUMBER"));
            wchar_t buffer[64]; Format_Wide_Counted_IY(buffer, 64, L"%ls %d", localized->c_str(), team + 1);
            float color[4]; Copy_Float4(color, static_cast<const float*>(engine::graphics::Palette_Color(1)));
            game_stl::WString text{}; text.Capacity = 7; Assign_Wide_Text_TC(&text, buffer, std::wcslen(buffer));
            auto name = key(0x140a12030, row); add(&name, &text, team, color, color);
            game_stl::Tidy(&name); game_stl::Tidy(&text);
        }
    }
    if (*reimpl::at<std::int32_t>(0x140a11f8c) == 1) {
        for (std::int32_t i = 0; i < 2; ++i) {
            auto name = key(0x140a12030, i);
            engine::ui::Select_Named_Combobox_Item(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), engine::ui::Current_UI_Dialog(), reinterpret_cast<const std::string*>(&name), i);
            game_stl::Tidy(&name);
        }
        for (std::int32_t i = 0; i < *engine::config::Game_Constants_Field<std::int32_t,0x11e68>(); ++i) {
            auto name = key(0x140a12030, i);
            Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Current_UI_Dialog(), reinterpret_cast<const std::string*>(&name));
            game_stl::Tidy(&name);
        }
    }
    Apply_Global_Option_Overrides_CC(reimpl::at<void>(0x140a622b8), mode, 0);
    if (*player_profile::Field<std::int32_t>(&PlayerProfileClass::LastInternetCredits) != -1) {
        auto value = *engine::config::Game_Constants_Field<std::int32_t,0x1172c>();
        const auto configured = *player_profile::Field<std::int32_t>(&PlayerProfileClass::LastInternetCredits);
        if (configured >= value) { value = configured; if (*engine::config::Game_Constants_Field<std::int32_t,0x11730>() < value) value = *engine::config::Game_Constants_Field<std::int32_t,0x11730>(); }
        *reimpl::at<std::int32_t>(0x140a622b8) = value;
    }
    *reimpl::at<std::uint32_t>(0x140a622c8) = *player_profile::Field<std::uint32_t>(&PlayerProfileClass::LastInternetGameTimer);
    reimpl::original<void (*)(void*, std::int32_t)>(0x1404ad000)(reimpl::at<void>(0x140a622b8), mode);
    *reimpl::at<std::uint8_t>(0x140a62281) = 0;
}
REIMPL_REPLACE(0x1400fa1c0, leaf::Initialize_Player_Setup_Dialog_VA);

} // namespace leaf
