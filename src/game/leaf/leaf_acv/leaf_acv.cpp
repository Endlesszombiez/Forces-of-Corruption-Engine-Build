#include "game/io/verbose_log.hpp"
#include "game/saves/slot_layout.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/timing/campaign_clock.hpp"
#include "game/ui/enhancements.hpp"
#include "game/ui/update_notice.hpp"
#include "game/saves/space_visibility.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/saves/owner_animation.hpp"
#include "game/visibility/restore.hpp"
#include "game/players/player_loading.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
#include "game/application/campaign_commands.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/application/development_session.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/saves/path_storage.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_ar/object_list_finalization.hpp"
#include "game/ui/menu_background.hpp"
#include "game/application/demo_timer.hpp"
#include "game/ui/cinematic_input.hpp"
#include "game/ui/menu_state.hpp"
#include "game/video/frame_capture_state.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/diagnostic_overlays.hpp"
#include "game/video/playback.hpp"
#include "game/ui/notifications.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/gameobject/definition_scale.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/storage.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/application/window_lifecycle.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/audio/controls.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/profile/player_profile.hpp"
#include "game/net/packet_handler.hpp"
#include "game/net/packet_sender.hpp"
// Round 141 held callers; descriptive names are used where the original is unknown.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/players/required_players.hpp"
#include "game/players/registry.hpp"
#include "game/ai/player_restore.hpp"
#include "game/lua/script/closure_fixups.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/reference_identity_maps.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "leaf_api_acv.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include <cstddef>
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_acc/leaf_api_acc.hpp"
#include "game/leaf/leaf_acb/leaf_api_acb.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_acp/leaf_api_acp.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/collision/collision_common.hpp"
#include <Windows.h>
#include <cstring>
// The original forwards unwritten stack bytes; CODEX_READY explicitly requires these locals.
#pragma warning(disable: 4700 4701)

namespace {
using String = game_stl::String;
using WString = game_stl::WString;
struct Ref_Interface_ACV { void** Vtable; };
struct Player_Prefix_ACV {
    void** Vtable;
    std::uint8_t Padding08[0x10];
    Ref_Interface_ACV Reference;
};
static_assert(offsetof(Player_Prefix_ACV, Vtable) == 0);
static_assert(offsetof(Player_Prefix_ACV, Reference) == 0x18);
struct Player_List_ACV {
    game_stl::Vector<Player_Prefix_ACV*> Players;
    std::uint8_t Padding18[0x18];
    std::uint32_t Value;
};
static_assert(offsetof(Player_List_ACV, Players) == 0);
static_assert(offsetof(Player_List_ACV, Value) == 0x30);
struct Save_Record_ACV {
    std::int32_t Slot;
    std::uint32_t Padding04;
    WString Title;
    String Basename;
    std::uint8_t Padding48[0x20];
    std::uint32_t Value;
    std::uint32_t Padding6c;
};
static_assert(sizeof(Save_Record_ACV) == 0x70);
static_assert(offsetof(Save_Record_ACV, Slot) == 0);
static_assert(offsetof(Save_Record_ACV, Title) == 8);
static_assert(offsetof(Save_Record_ACV, Basename) == 0x28);
static_assert(offsetof(Save_Record_ACV, Value) == 0x68);
struct Save_Manager_ACV {
    void** Vtable;
    Save_Record_ACV* Records;
    std::int32_t Count;
    std::uint32_t Padding14;
    std::uint8_t AutoSave;
};
static_assert(offsetof(Save_Manager_ACV, Records) == 8);
static_assert(offsetof(Save_Manager_ACV, Count) == 0x10);
static_assert(offsetof(Save_Manager_ACV, AutoSave) == 0x18);
struct Mode_ACV { void** Vtable; std::uint8_t Padding08[0x10]; void* Objects; };
static_assert(offsetof(Mode_ACV, Vtable) == 0);
static_assert(offsetof(Mode_ACV, Objects) == 0x18);
struct Object_Lists_ACV {
    std::uint8_t Padding00[0x478];
    std::int32_t Count478;
    std::uint8_t Padding47c[0x14];
    std::int32_t Count490;
};
static_assert(offsetof(Object_Lists_ACV, Count478) == 0x478);
static_assert(offsetof(Object_Lists_ACV, Count490) == 0x490);
struct Load_Source_ACV {
    std::uint32_t Id;
    std::uint32_t Padding04;
    std::uint32_t Value;
    std::uint8_t Padding0c[0x24];
    String Name;
};
static_assert(offsetof(Load_Source_ACV, Id) == 0);
static_assert(offsetof(Load_Source_ACV, Value) == 8);
static_assert(offsetof(Load_Source_ACV, Name) == 0x30);
struct Battle_Load_ACV {
    std::uint32_t Kind;
    std::uint32_t Padding04;
    void* Object;
    std::uint32_t Value;
    std::uint32_t Padding14;
    String Name;
};
static_assert(offsetof(Battle_Load_ACV, Kind) == 0);
static_assert(offsetof(Battle_Load_ACV, Object) == 8);
static_assert(offsetof(Battle_Load_ACV, Value) == 0x10);
static_assert(offsetof(Battle_Load_ACV, Name) == 0x18);
// RAMFileClass constructor writes through +0x9c (0x140222830).
struct Memory_File_ACV { alignas(8) std::uint8_t Storage[0xa0]; };
static_assert(sizeof(Memory_File_ACV) == 0xa0);
struct Notification_ACV {
    std::uint8_t Padding00[0x18];
    void* Active;
    float X, Y, Width, Height;
    void (*Callback)(void*, float, float);
    void* Context;
};
static_assert(sizeof(Notification_ACV) == 0x40);
static_assert(offsetof(Notification_ACV, Active) == 0x18);
static_assert(offsetof(Notification_ACV, X) == 0x20);
static_assert(offsetof(Notification_ACV, Y) == 0x24);
static_assert(offsetof(Notification_ACV, Width) == 0x28);
static_assert(offsetof(Notification_ACV, Height) == 0x2c);
static_assert(offsetof(Notification_ACV, Callback) == 0x30);
static_assert(offsetof(Notification_ACV, Context) == 0x38);
struct Notifications_ACV {
    std::uint8_t Padding00[0x38];
    Notification_ACV* Records;
    std::int32_t Count;
};
static_assert(offsetof(Notifications_ACV, Records) == 0x38);
static_assert(offsetof(Notifications_ACV, Count) == 0x40);
struct Dialog_Event_ACV { std::uint32_t Kind; std::uint32_t Padding04; String Control; };
static_assert(offsetof(Dialog_Event_ACV, Kind) == 0);
static_assert(offsetof(Dialog_Event_ACV, Control) == 8);

template<class T> T& Global_ACV(std::uintptr_t address) { return *reimpl::at<T>(address); }
void Empty_Wide_ACV(WString& s) { s.Buffer[0] = 0; s.Size = 0; s.Capacity = 7; }
bool Control_Is_ACV(const Dialog_Event_ACV* event, const char* text, std::size_t size) {
    return event->Control.Size == size && std::memcmp(event->Control.c_str(), text, size) == 0;
}
void Make_Text_ACV(String& s, std::uintptr_t text, std::uint64_t size) {
    game_stl::Construct_Empty(&s);
    leaf::Assign_String_TA(&s, (engine::saves::Dialog_Text(text)?engine::saves::Dialog_Text(text):reimpl::at<const char>(text)), size);
}
void Make_Wide_ACV(WString& s, std::uintptr_t text, std::uint64_t size) {
    Empty_Wide_ACV(s);
    leaf::Assign_Wide_Text_TC(&s, (engine::saves::Dialog_Wide_Text(text)?engine::saves::Dialog_Wide_Text(text):reimpl::at<const wchar_t>(text)), size);
}
std::uint32_t Time_ACV() { return engine::timing::Clock_Ticks(); }
void Sleep_ACV(std::uint32_t milliseconds) { (*reimpl::at<void(*)(std::uint32_t)>(reimpl::Import::KERNEL32_Sleep))(milliseconds); }
void Delete_Render_Object_ACV(void* object) {
    // signature from destructor call sites 0x1400c664e, 0x1400c66f4, 0x1400c69ed, 0x1400c6adf, 0x1400c6b4a: RCX, EDX=1.
    auto** table = *static_cast<void***>(object);
    reinterpret_cast<void*(*)(void*, std::uint32_t)>(table[0])(object, 1);
}
void Delete_Menu_Object_ACV() {engine::ui::Release_Menu_Background();}
void Close_Main_Menu_ACV() {
    leaf::Clear_Global_Render_State_RG(0);
    if ((*engine::video::Field<void*,0x140b30690>())) leaf::Stop_Movie_Rendering_RN();
    if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*, std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
    Delete_Menu_Object_ACV();
    *engine::ui::Command_Bar_Field<std::uint8_t,0x2699>() = 1;
    engine::application::Current().Quit = 1;
}
struct Transfer_ACV {
    std::uint8_t Padding00[0x35]; std::uint8_t Has_Map_Name; std::uint8_t Padding36[2]; String Map_Name;
};
static_assert(offsetof(Transfer_ACV, Has_Map_Name) == 0x35);
static_assert(offsetof(Transfer_ACV, Map_Name) == 0x38);
struct Lobby_Player_ACV {
    std::uint8_t Padding00[0x62]; std::uint8_t Remote;
    std::uint8_t Padding63[0x120]; std::uint8_t Ready;
    std::uint8_t Padding184[0x2a4]; Transfer_ACV* Transfer;
};
static_assert(offsetof(Lobby_Player_ACV, Remote) == 0x62);
static_assert(offsetof(Lobby_Player_ACV, Ready) == 0x183);
static_assert(offsetof(Lobby_Player_ACV, Transfer) == 0x428);
// Map/player description: constructor 0x1400cc8d0 writes through +0xe8.
struct Map_Description_ACV {
    std::uint8_t Padding00[0x60]; WString Planet;
    std::uint8_t Padding80[0x24]; std::int32_t Index;
    std::uint8_t Paddinga8[0xc]; std::uint8_t Valid;
    std::uint8_t Paddingb5[0x3b];
};
static_assert(sizeof(Map_Description_ACV) == 0xf0);
static_assert(offsetof(Map_Description_ACV, Planet) == 0x60);
static_assert(offsetof(Map_Description_ACV, Index) == 0xa4);
static_assert(offsetof(Map_Description_ACV, Valid) == 0xb4);
struct Map_Record_ACV {
    std::uint8_t Padding00[0x50]; std::uint64_t Has_Planet;
    std::uint8_t Padding58[8]; WString Planet;
};
static_assert(offsetof(Map_Record_ACV, Has_Planet) == 0x50);
static_assert(offsetof(Map_Record_ACV, Planet) == 0x60);
struct Input_Mode_ACV {
    void** Vtable;
    std::uint8_t Padding08[0x20]; void* Tactical_State;
    std::uint8_t Padding30[8]; void* Player_Entries;
    std::uint8_t Padding40[0x60]; std::uint8_t View_State[8];
};
static_assert(offsetof(Input_Mode_ACV, Vtable) == 0);
static_assert(offsetof(Input_Mode_ACV, Tactical_State) == 0x28);
static_assert(offsetof(Input_Mode_ACV, Player_Entries) == 0x38);
static_assert(offsetof(Input_Mode_ACV, View_State) == 0xa0);
struct Input_Object_ACV {
    void** Vtable;
    std::uint8_t Padding08[0x10]; Ref_Interface_ACV Reference;
    std::uint8_t Padding20[0x38]; std::int32_t Player_Id;
    std::uint8_t Padding5c[0xfc]; void* Weapon_Range;
    std::uint8_t Padding160[0x138]; void* Type;
    std::uint8_t Padding2a0[0xd8]; std::uint8_t Tech_Owner;
};
static_assert(offsetof(Input_Object_ACV, Vtable) == 0);
static_assert(offsetof(Input_Object_ACV, Reference) == 0x18);
static_assert(offsetof(Input_Object_ACV, Player_Id) == 0x58);
static_assert(offsetof(Input_Object_ACV, Weapon_Range) == 0x158);
static_assert(offsetof(Input_Object_ACV, Type) == 0x298);
static_assert(offsetof(Input_Object_ACV, Tech_Owner) == 0x378);
struct Movie_ACV { std::uint8_t Padding00[0xd5]; std::uint8_t Unskippable; };
static_assert(offsetof(Movie_ACV, Unskippable) == 0xd5);
struct Build_Lists_ACV {
    std::uint8_t Padding00[0x10]; void** Buildings; std::int32_t Building_Count;
    std::uint8_t Padding1c[0xc]; void** Units; std::int32_t Unit_Count;
};
static_assert(offsetof(Build_Lists_ACV, Buildings) == 0x10);
static_assert(offsetof(Build_Lists_ACV, Building_Count) == 0x18);
static_assert(offsetof(Build_Lists_ACV, Units) == 0x28);
static_assert(offsetof(Build_Lists_ACV, Unit_Count) == 0x30);
struct Build_Planet_ACV { std::uint8_t Padding00[0xd0]; Build_Lists_ACV* Queues; };
static_assert(offsetof(Build_Planet_ACV, Queues) == 0xd0);
struct Build_Player_ACV { std::uint8_t Padding00[0x3a0]; void* Queues; };
static_assert(offsetof(Build_Player_ACV, Queues) == 0x3a0);
struct Tech_List_ACV { std::uint8_t Padding00[0x30]; std::int32_t Count; };
static_assert(offsetof(Tech_List_ACV, Count) == 0x30);
struct Console_Input_ACV { std::uint8_t Padding00; std::uint8_t Capturing; };
static_assert(offsetof(Console_Input_ACV, Capturing) == 1);
void Button_Sound_ACV() {
    String name; Make_Text_ACV(name, 0x140803158, 0x1e);
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &name, 0.0f, 0, 0);
    game_stl::Tidy(&name);
}
std::int32_t Mode_Kind_ACV(void* object) {
    // signature from call sites: RCX only, EAX read; GameModeClass slot 28.
    // 0x1400643bf, 0x14006443f, 0x140064490, 0x140064742, 0x140064f0b, 0x140064f7c,
    // 0x140064f8d, 0x140065013, 0x140065024, 0x140065035, 0x140065187, 0x140062974, 0x140062b75.
    return reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(object))[28])(object);
}
std::uint8_t Mode_Tactical_ACV(void* object) {
    // signature from call sites: RCX only, AL tested or compared with 1; GameModeClass slot 30.
    // 0x1400644df, 0x14006450c, 0x140064539, 0x140064564, 0x140064591, 0x1400645be,
    // 0x1400645eb, 0x140064620, 0x140064654, 0x14006468b, 0x140064f68, 0x140062dcf.
    return reinterpret_cast<std::uint8_t(*)(void*)>((*static_cast<void***>(object))[30])(object);
}
void* Mode_Camera_ACV(void* object) {
    // signature from call sites: RCX only, RAX pointer; GameModeClass slot 61.
    // 0x140064ea7, 0x140064eda, 0x140064f32, 0x140064fb6, 0x14006298b.
    return reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(object))[61])(object);
}
}

namespace leaf {
std::uint32_t Load_Player_List_ACV(void* self, void* input, std::uint8_t flags) {
    auto* list = static_cast<Player_List_ACV*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint32_t success = 1;
    while (reader->Open_Chunk()) {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 0) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) reader->Read(&list->Value, 4, nullptr);
                reader->Close_Micro_Chunk();
            }
        } else if (id == 1) {
            void* memory = game_stl::Game_New(0x490);
            auto* player = memory ? static_cast<Player_Prefix_ACV*>(Construct_Player_TQ(memory)) : nullptr;
            if (!player || !(engine::players::Load_Player(player, reader, flags) & 0xff)) {
                if (player) {
                    // PlayerClass deleting destructor, slot 0; signature from call site 0x140294ec3: RCX and EDX=1.
                    reinterpret_cast<void*(*)(void*, std::uint32_t)>(player->Vtable[0])(player, 1);
                }
                success = 0;
            } else {
                auto* reference = player ? &player->Reference : nullptr;
                // signature from call sites 0x140294edf/efb/f1e: RCX only; reference interface slots 0/1.
                if (reference) reinterpret_cast<void(*)(void*)>(reference->Vtable[0])(reference);
                Player_Prefix_ACV* value = player;
                if (list->Players.Last == list->Players.End) Insert_Player_Reference_Vector_SO(self, list->Players.Last, &value);
                else {
                    *list->Players.Last = player;
                    if (reference) reinterpret_cast<void(*)(void*)>(reference->Vtable[0])(reference);
                    ++list->Players.Last;
                }
                if (reference) reinterpret_cast<void(*)(void*)>(reference->Vtable[1])(reference);
            }
        } else reader->Cur_Chunk_Id();
        if (!reader->Close_Chunk() || !success) return 0;
    }
    ::players::Rebuild_Index(self);
    return success;
}
REIMPL_REPLACE(0x140294e30, Load_Player_List_ACV);

// Capture the teardown boundary before a menu background can construct
// another player registry. Do not access any object from the old campaign.
static void Observe_Failed_Player_Load(bool retired) {
    if (!engine::development::Background() ||
        engine::development::Environment("EAW_FORK_LOAD_RETRY")!="late_player") return;
    const auto* primary=::players::Primary_Field<::players::Registry>();
    const bool empty=!::players::Primary_Count() && !primary->Indexed.Count() &&
        !primary->Current && !::players::Required_Players();
    const bool cleared=!*engine::modes::Manager_Field<void*,0x38>() &&
        !*engine::modes::Manager_Field<int,0x50>() && *engine::modes::Manager_Field<int,0x1c>()==-1;
    const bool closed=!foundation::load_flag() && !engine::saves::Metadata().AutoSave &&
        !engine::saves::Load_Dialog().Active && !engine::ui::Ingame_Options().Audio_Paused;
    const auto& travel=engine::ai::Galactic_Perception_Shared();
    const auto& closures=engine::lua::Closure_Fixups();
    bool drained=retired && closures.First==closures.Last && !Pending_Lua_Map_Count_WD() &&
        !::story::Get().Count && !travel.Users &&
        travel.Active.First==travel.Active.Last && travel.Inactive.First==travel.Inactive.Last;
    for (const bool alternate:{false,true}) {
        const auto* live=foundation::peek_reference_identity_map(false,alternate);
        const auto& callbacks=foundation::completion_callbacks(alternate);
        drained &= (!live || !live->count) && callbacks.First==callbacks.Last &&
            !foundation::reference_fixup_queue(alternate).ActiveCount &&
            !foundation::reference_notification_queue(alternate).ActiveCount;
    }
    std::fprintf(stderr,"Fork late teardown: sequence=%llu players_empty=%u modes_empty=%u closed=%u drained=%u\n",
        engine::timing::load_sequence,unsigned(empty),unsigned(cleared),unsigned(closed),unsigned(drained));
    std::fflush(stderr);
}
static std::uint32_t Load_Slot_ACV(void* self, std::int32_t slot, const char* forced, const char* base, bool from_dialog) {
    auto* manager = static_cast<Save_Manager_ACV*>(self);
    engine::verbose::Log("load", "begin slot=%d dialog=%d", slot, from_dialog);
    const auto reject=[]() -> std::uint32_t {
        engine::verbose::Log("load", "rejected");
        engine::application::Observe_Fork_Save_Load(0);
        return 0;
    };
    const Save_Record_ACV* record=nullptr;
    std::string path;
    if (forced) {
        path=forced;
    } else {
        if (!base) {
            for (int i=0;i<manager->Count;++i) {
                if (manager->Records[i].Slot==slot) { record=&manager->Records[i]; break; }
            }
            if (!record) return reject();
            // XQ stores the actual basename separately from the historical title.
            base=record->Basename.c_str();
        }
        const auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
        const auto* suffix=*engine::application::Startup_Field<const char*>(&engine::application::Startup().Save_Extension);
        if (!directory || !directory->Size || !*base || !suffix || !*suffix) return reject();
        path.assign(directory->c_str(),directory->Size);
        path+='\\';
        path+=base;
        path+='.';
        path+=suffix;
    }
    if (path.empty()) return reject();
    Debug_Printf("Opening file %s\012",path.c_str());
    RAMFileClass memory(path);
    engine::saves::Slot_Layout layout;
    {
        FileClass file(path);
        if (!file.FileClass::Open(0,false) || !engine::saves::Read_Slot_Snapshot(file,memory,layout)) return reject();
    }
    engine::verbose::Log("load","snapshot validated bytes=%u",memory.Size());
    const bool automatic=record ?
        (record->Title.Size==10 && std::memcmp(record->Title.c_str(),engine::saves::Dialog_Wide_Text(0x140802788),20)==0) :
        layout.Title==engine::saves::Dialog_Wide_Text(0x140802788);
    if (automatic && !layout.Galactic) return reject();
    // Completion may present the last old frame and run owner callbacks.
    // Copy the selection first, then fence even an empty mode stack. A
    // quarantined GPU marker or completion exception must fail before we
    // close the dialog, install the load flag or discard reference fixups.
    engine::ai::Player_Restore restore;
    const auto metadata_version=record ? record->Value : layout.Version;
    engine::graphics::frames::End_Generation("mode_clear");
    if (!engine::graphics::frames::Ready_For_Load()) return reject();
    // A rejected snapshot must leave the live list available for retry or Cancel.
    // Only the manual caller owns this dialog. Keep it closed during actual restore.
    if (from_dialog) {
        if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*, std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
        engine::saves::Close_Load_Dialog();
    }
    ++engine::timing::load_sequence;
    manager->AutoSave=automatic;
    foundation::reset_reference_fixups();
    foundation::set_load_flag(1);
    foundation::selected_save_metadata()=metadata_version;
    if ((*engine::modes::Manager_Field<void*,0x38>())) Clear_Drained_Modes_WP(engine::modes::Manager_Field<void,0x0>());
    reimpl::original<void(*)(void*)>(0x140030f10)(engine::ui::HUD_Field<void,0x0>());
    Shutdown_Script_Globals_ZB(); Reset_Lua_Debugger_RB();
    std::uint32_t success=0;
    {
        ChunkReaderClass reader(&memory);
        engine::saves::Visibility_Load visibility;
        // Save_Game_Metadata_TU stores the simulation stream in field 2.
        // Read from the actual save for named files and numbered slots alike.
        std::uint32_t saved_random = 0;
        bool seen_random = false, valid_random = false;
        bool players_ready=false;
        Create_Default_Players_AAP(::players::Primary_Field<void>(), 0);
        success = 1;
        while (reader.Open_Chunk()) {
            switch (reader.Cur_Chunk_Id()) {
            case 1000:
                while (reader.Open_Micro_Chunk()) {
                    if (reader.Cur_Micro_Chunk_Id() == 2) {
                        valid_random = !seen_random && reader.Cur_Micro_Chunk_Length() == sizeof saved_random
                            && reader.Read(&saved_random, sizeof saved_random, nullptr);
                        seen_random = true;
                    }
                    reader.Close_Micro_Chunk();
                }
                break;
            case 1001:
                Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(), 0, engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
                success &= Load_Mode_Manager_AAU(engine::modes::Manager_Field<void,0x0>(), &reader, 0, 0, 0xffffffff);
                GalacticCameraClass_Reset_NP(engine::graphics::Galactic_Camera());
                break;
            case 1002:
                Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
                // The player loader can discard a partially loaded player.
                // Its registered destinations must never reach fixup dispatch.
                {
                    engine::ai::Player_Restore::Scope capture(restore);
                    players_ready=Load_Player_List_ACV(::players::Primary_Field<void>(), &reader, 0)!=0;
                    if (!players_ready) {
                        engine::verbose::Log("load","player restore failed");
                        success=0;
                    }
                }
                break;
            case 1003: Load_Listener_Maps_TU(statics::Signal_Generator(), &reader); break;
            case 1004: Load_Active_Speech_WW(audio::Speech_Field<void,0x0>(), &reader); break;
            default: reader.Cur_Chunk_Id(); break;
            }
            if (!reader.Close_Chunk()) success=0;
            if (!success) break;
        }
        memory.RAMFileClass::Close();
        bool fixed=false;
        auto fail_restore=[&] {
            manager->AutoSave=0;
            engine::lua::Destroy_Closure_Fixups();
            foundation::reset_reference_fixups();
            foundation::set_load_flag(0);
            if (!fixed && !*engine::modes::Manager_Field<void*,0x38>() &&
                !*engine::modes::Manager_Field<int,0x50>()) {
                // No new mode has claimed the players. Release the partial
                // list under the same ownership records as the failed player.
                if (players_ready) Clear_Drained_Modes_WP(engine::modes::Manager_Field<void,0x0>());
                {
                    engine::ai::Player_Restore::Scope discard(restore);
                    Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
                }
                if (!restore.Drained()) engine::verbose::Log("load","pending AI after rollback");
                ::players::Required_Players()=nullptr;
                Clear_Global_Identity_Map_KI();
                engine::verbose::Log("load","discarded partial players remaining=%d",::players::Primary_Count());
                if (from_dialog) {
                    Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
                    engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
                    // The options dialog left audio paused for the loader.
                    // There is no paused campaign to return to after teardown.
                    if (engine::ui::Ingame_Options().Audio_Paused==1) Resume_Global_Sound_State();
                    Observe_Failed_Player_Load(restore.Drained());
                    Show_Main_Menu_AAY();
                }
            } else {
                Reset_Pause_State_After_Load();
            }
            return reject();
        };
        auto* active=*engine::modes::Manager_Field<Mode_ACV*,0x38>();
        if (!players_ready || !success || !active || !active->Objects) return fail_restore();
        {
            auto* current = *engine::modes::Manager_Field<Mode_ACV*,0x38>();
            engine::saves::Space_Owner_Fixups fixups(success && current && Mode_Kind_ACV(current) == 2);
            engine::verbose::Log("load","reference fixups begin");
            Complete_Reference_Fixups_PH();
            fixed=true;
            engine::verbose::Log("load","reference fixups complete");
        }
        Reset_Mode_Visibility_ABD(engine::modes::Manager_Field<void,0x0>());
        auto* restored=*engine::modes::Manager_Field<Mode_ACV*,0x38>();
        if (!restored || !restored->Objects) return fail_restore();
        Release_Object_List_Elements_AR(restored->Objects);
        bool update = true;
        if (manager->AutoSave) {
            const auto mode_kind = (*engine::modes::Manager_Field<std::int32_t,0x30>());
            const auto alternate = (*engine::modes::Manager_Field<std::uint8_t,0x34>());
            Set_Camera_Control_Mode(engine::camera::Motion_Field<void,0x0>(), mode_kind);
            reimpl::original<void(*)(void*, std::uint8_t)>(0x14044cb50)(engine::ui::Modal_State(), alternate);
            if (alternate && mode_kind != 1) {
                *audio::Primary_Sound_Manager_Field<std::uint8_t,0x80>() = 0;
                *audio::Primary_Sound_Manager_Field<std::uint32_t,0x84>() = 2;
                *engine::ui::Modal_Field<std::uint8_t,0x10>() = 1;
            }
            reimpl::original<void(*)(void*, std::uint8_t)>(0x14044cd50)(engine::ui::Modal_State(), alternate);
            *engine::ui::Modal_Field<std::uint8_t,0x81>() = alternate;
            auto* galaxy=static_cast<Mode_ACV*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
            if (!galaxy || !galaxy->Objects) return fail_restore();
            auto objects = [galaxy] { return galaxy->Objects; };
            Load_Source_ACV* source = nullptr;
            std::uint32_t kind = 0;
            if (static_cast<Object_Lists_ACV*>(objects())->Count478 != 0) {
                source = static_cast<Load_Source_ACV*>(Get_Item_470_If_Count_Positive_Entry(objects())); kind = 2;
            } else if (static_cast<Object_Lists_ACV*>(objects())->Count490 != 0) {
                source = static_cast<Load_Source_ACV*>(Get_Head_If_Count_Entry(objects())); kind = 1;
            }
            if (source) {
                Battle_Load_ACV request;
                game_stl::Construct_Empty(&request.Name);
                request.Kind = kind;
                request.Object = collision::Find_Object_By_Id(objects(), source->Id);
                request.Value = source->Value;
                Assign_String_TA(&request.Name, source->Name.c_str(), source->Name.Size);
                Activate_Battle_Load_Record_ZP(&request);
                update = false; game_stl::Tidy(&request.Name);
            }
        }
        auto* mode = (*engine::modes::Manager_Field<Mode_ACV*,0x38>());
        if (!mode) return fail_restore();
        {
            // signature from call sites 0x1400538a1 / 0x1400538b1: RCX only, GameModeClass slots 84 / 73; ignored returns.
            auto* const loaded_mode = mode;
            const auto restore_kind = update && success ? Mode_Kind_ACV(mode) : -1;
            if (update) {
                // Loading objects can consume random numbers. Resume the saved
                // stream only after fixups, before the first galactic update.
                if (restore_kind == 0 && valid_random) {
                    auto& stream = engine::simulation::Random_State();
                    std::fprintf(stderr, "Fork galactic random restore: previous=%u saved=%u\n", stream, saved_random);
                    stream = saved_random;
                }
                reinterpret_cast<void(*)(void*)>(mode->Vtable[84])(mode);
                mode = (*engine::modes::Manager_Field<Mode_ACV*,0x38>());
            }
            if (!mode) return fail_restore();
            reinterpret_cast<void(*)(void*)>(mode->Vtable[73])(mode);
            // Space setup (including background creation in slot 84) is
            // load-only work. Resume the saved simulation stream after
            // it finishes, before the first normal tactical update.
            if (restore_kind == 2 && mode == loaded_mode &&
                *engine::modes::Manager_Field<Mode_ACV*,0x38>() == loaded_mode) {
                engine::application::space_trace::Observe_Player_Trees(mode,"load_return");
                Rebuild_Space_Visibility_XV(mode);
                if (visibility.Mode==mode && visibility.Snapshot.Present()) {
                    engine::saves::Space_Visibility::View view{};
                    const bool ready=engine::saves::View_Space_Visibility(mode,view);
                    if (ready) engine::application::space_trace::Observe_Thresholds("rebuilt",view);
                    const bool restored=ready && visibility.Snapshot.Restore(view);
                    std::fprintf(stderr,"Fork space visibility: result=%s sources=%zu\n",
                                 restored?"restored":"fallback",view.Sources.size());
                }
                if (valid_random) {
                    auto& stream = engine::simulation::Random_State();
                    std::fprintf(stderr, "Fork space random restore: previous=%u saved=%u\n", stream, saved_random);
                    stream = saved_random;
                }
            }
        }
        foundation::set_load_flag(0);
        Reset_Pause_State_After_Load();
    }
    engine::verbose::Log("load", "result=%u", success);
    engine::application::Observe_Fork_Save_Load(success);
    return success;
}
std::uint32_t Load_Save_Game_ACV(void* self, std::int32_t slot, const char* forced, const char* base) {
    return Load_Slot_ACV(self, slot, forced, base, false);
}
REIMPL_REPLACE(0x140052d10, Load_Save_Game_ACV);

void Load_Quick_Save_ACV(void* self) {
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    Enumerate_Save_Metadata_XQ(self);
    String name;
    auto* result = static_cast<String*>(Construct_Utf8_From_Wide_BV(&name, engine::saves::Dialog_Wide_Text(0x140802750)));
    Load_Save_Game_ACV(self, 0, nullptr, result->c_str());
    game_stl::Tidy(&name); // rule 15: only residual RAX reaches the original epilogue.
}
REIMPL_REPLACE(0x1400562c0, Load_Quick_Save_ACV);
void Load_Auto_Save_ACV(void* self) {
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    Enumerate_Save_Metadata_XQ(self);
    String name;
    auto* result = static_cast<String*>(Construct_Utf8_From_Wide_BV(&name, engine::saves::Dialog_Wide_Text(0x140802788)));
    Load_Save_Game_ACV(self, 0, nullptr, result->c_str());
    game_stl::Tidy(&name); // rule 15.
}
REIMPL_REPLACE(0x140055b60, Load_Auto_Save_ACV);
bool Dispatch_Notification_Click_ACV(void* self, std::int32_t event, const float* point) {
    return engine::ui::Click_Notification(*static_cast<engine::ui::Notification_Owner*>(self),event,point);
}
REIMPL_REPLACE(0x14004a260, Dispatch_Notification_Click_ACV);
std::uint32_t Handle_Left_Button_Down_ACV(void* window, std::uintptr_t, std::uint32_t coordinates) {
    (*reimpl::at<void*(*)(void*)>(reimpl::Import::USER32_SetCapture))(window); // SetCapture import.
    if ((engine::ui::Cinematic_Input_Flag(engine::ui::Modal_State()) & 0xff) ||
        Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(), 2, nullptr)) return 1;
    float point[2] = {static_cast<float>(static_cast<std::int16_t>(coordinates)), static_cast<float>(static_cast<std::int16_t>(coordinates >> 16))};
    float normalized[2];
    reimpl::original<float*(*)(float*, const std::uint32_t*)>(0x14026cb30)(normalized, &coordinates);
    auto handled = static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(), 0, 0, normalized, 0));
    if (Dismiss_Nonchat_Dialog_VZ() || !handled) {
        handled = Dispatch_Notification_Click_ACV(engine::ui::Notifications(engine::ui::Notification_Kind::Status), 0, point);
        if (!handled) {
            point[0] = static_cast<float>(static_cast<std::int16_t>(coordinates)); point[1] = static_cast<float>(static_cast<std::int16_t>(coordinates >> 16));
            handled = Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0, point);
            if (!handled) {
                point[0] = static_cast<float>(static_cast<std::int16_t>(coordinates)); point[1] = static_cast<float>(static_cast<std::int16_t>(coordinates >> 16));
                handled = static_cast<std::uint8_t>(Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(), 0, point, 0, 0));
            }
        }
    }
    return handled;
}
REIMPL_REPLACE(0x140063380, Handle_Left_Button_Down_ACV);

void Load_Selected_Save_ACV() {
    WString text; Empty_Wide_ACV(text);
    String control; Make_Text_ACV(control, 0x1408153e8, 0x12);
    auto index = Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(), engine::saves::Load_Dialog().Dialog, reinterpret_cast<const std::string*>(&control), &text, nullptr, nullptr, nullptr);
    game_stl::Tidy(&control);
    if (index != 0xffffffff) {
        String name;
        reimpl::original<void*(*)(void*, void*, std::int32_t)>(0x140054c60)(&engine::saves::Metadata(), &name, static_cast<std::int32_t>(index));
        if (Load_Slot_ACV(&engine::saves::Metadata(), static_cast<std::int32_t>(index), nullptr, name.c_str(), true) & 0xff) {
            if (engine::ui::Ingame_Options().Audio_Paused == 1) Resume_Global_Sound_State();
            if (Global_ACV<std::uint8_t>(0x140a61eb9)) Restore_Paused_State_QI(0, 0);
            if (engine::ui::Main_Menu_Active()) Clear_Global_Render_State_RG(1);
            if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*, std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
            engine::ui::Release_Menu_Background();
        }
        game_stl::Tidy(&name);
    }
    game_stl::Tidy(&text); // rule 15.
}
REIMPL_REPLACE(0x1400bd960, Load_Selected_Save_ACV);
void Handle_Retry_Dialog_ACV(void* input) {
    auto* event = static_cast<Dialog_Event_ACV*>(input);
    if (!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), Global_ACV<std::int32_t>(0x140a11bc8)) || event->Kind != 1) return;
    const auto length = event->Control.Size;
    if (length == 0x17 && std::memcmp(event->Control.c_str(), "IDC_DIALOG_CLOSE_BUTTON", 0x17) == 0) return;
    if (length == 0x10 && std::memcmp(event->Control.c_str(), "IDC_RETRY_BUTTON", 0x10) == 0) {
        reimpl::original<void(*)()>(0x1400dcc00)(); Load_Auto_Save_ACV(&engine::saves::Metadata()); return;
    }
    if (length != 0xf || std::memcmp(event->Control.c_str(), "IDC_QUIT_BUTTON", 0xf)) return;
    reimpl::original<void(*)()>(0x1400dcc00)();
    WString no, blank, yes, caption;
    Make_Wide_ACV(no, 0x140803080, 0xe); Make_Wide_ACV(blank, 0x1407ff7e8, 0);
    Make_Wide_ACV(yes, 0x1408030a0, 0xf); Make_Wide_ACV(caption, 0x140805ff0, 0xe);
    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x1400dcf50)), &caption, &yes, &blank, &no, nullptr, nullptr, nullptr, nullptr, 0);
    game_stl::Tidy(&caption); game_stl::Tidy(&yes); game_stl::Tidy(&blank); game_stl::Tidy(&no); // rule 15.
}
REIMPL_REPLACE(0x1400dcc40, Handle_Retry_Dialog_ACV);

void Handle_Main_Menu_ACV(void* input) {
    auto* event = static_cast<Dialog_Event_ACV*>(input);
    if (event->Kind == 0) { Close_Main_Menu_ACV(); return; }
    if (event->Kind == 12) {
        if (!engine::ui::Main_Menu_Fade().Primitive) return;
        if ((*engine::modes::Manager_Field<std::uint8_t,0x1e4>()) && *engine::simulation::Synchronizer_Field<std::int32_t,0>() < 4) {
            engine::ui::Main_Menu_Fade().Started_At = Time_ACV() - engine::timing::Clock_Origin(); return;
        }
        const auto elapsed = Time_ACV() - engine::timing::Clock_Origin() - engine::ui::Main_Menu_Fade().Started_At;
        const float fraction = static_cast<float>(static_cast<std::uint64_t>(elapsed)) / 2000.0f;
        if (fraction > 1.0f) {
            if (auto* object = engine::ui::Main_Menu_Fade().Primitive) {
                Remove_From_Six_Render_Lists_CE(engine::ui::Overlay_UI_Scene(), object);
                if ((object = engine::ui::Main_Menu_Fade().Primitive)) Delete_Render_Object_ACV(object);
                engine::ui::Main_Menu_Fade().Primitive = nullptr;
            }
            return;
        }
        float color[4];
        ::Float4_Set(color, 0.0f, 0.0f, 0.0f, 1.0f - (fraction < 1.0f ? fraction : 1.0f));
        auto* object = engine::ui::Main_Menu_Fade().Primitive;
        // signature from call site 0x1400c6690: RCX=render object, RDX=Float4; slot 5.
        reinterpret_cast<void(*)(void*, const float*)>((*static_cast<void***>(object))[5])(object, color);

        return;
    }
    if (event->Kind != 1) return;
    auto control = [&](std::uintptr_t address, std::size_t size) { return Control_Is_ACV(event, reimpl::at<const char>(address), size); };
    if (control(0x140815890, 0x19)) {
        Delete_Menu_Object_ACV(); Clear_Global_Render_State_RG(1); Load_Auto_Save_ACV(&engine::saves::Metadata());
    }
    if (control(0x1408158c8, 0x21)) {
        Clear_Global_Render_State_RG(1); Initialize_Single_Player_Menu_VD(); return;
    }
    if (control(0x140815908, 0x19)) { Clear_Global_Render_State_RG(1); Show_Multiplayer_Dialog_VE(); }
    if (control(0x140815928, 0x16)) { Clear_Global_Render_State_RG(1); Open_Tutorial_Map_Dialog_YB(); }
    if (Control_Is_ACV(event, "IDC_LOAD_GAME_MAIN", 0x12)) {
        Clear_Global_Render_State_RG(1); if (!engine::saves::Load_Dialog().Active) Open_Load_Game_Dialog_YN(1);
    }
    if (control(0x1408158f0, 0x13)) {
        (void)engine::steam::Get_Lobby();
        reimpl::original<void(*)()>(0x140071ed0)();
        String name; Make_Text_ACV(name, 0x1408158f0, 0x13);
        leaf::Take_Value_90_And_Mark_Q(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Main_Menu_Dialog_Id(), &name);
        game_stl::Tidy(&name);
    }
    if (Control_Is_ACV(event, "IDC_MENU_CREDITS", 0x10)) {
        if ((*engine::video::Field<void*,0x140b30690>())) Stop_Movie_Rendering_RN();
        if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*, std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
        Delete_Menu_Object_ACV(); Clear_Global_Render_State_RG(1);
        Play_Movie_WI(engine::video::Receiver(), "Credits", 1, &Show_Main_Menu_AAY, 1, 0);
        return;
    }
    if (Control_Is_ACV(event, "IDC_OPTIONS", 0xb)) {
        Clear_Global_Render_State_RG(1); if (!Global_ACV<std::uint8_t>(0x140a620c8)) Initialize_Options_Dialog_VB();
    }
    if (control(0x140815940, 0x13)) Close_Main_Menu_ACV();
    // rule 15: every path has only residual RAX.
}
REIMPL_REPLACE(0x1400c6590, Handle_Main_Menu_ACV);

void Handle_Connection_Dialog_ACV(void* input) {
    auto* event = static_cast<Dialog_Event_ACV*>(input);
    if (event->Kind == 0) {
        if (Global_ACV<std::int32_t>(0x140a62014) == -1) Reset_Lobby_State_WQ();
        return;
    }
    if (event->Kind == 1) {
        if (Control_Is_ACV(event, reimpl::at<const char>(0x140800258), 0x15)) Reset_Lobby_State_WQ();
        return;
    }
    if (event->Kind != 12) return;
    if (Global_ACV<std::uint32_t>(0x140a62030)) {
        if (Time_ACV() - engine::timing::Clock_Origin() - Global_ACV<std::uint32_t>(0x140a62030) > 3000) Close_Connection_Dialog();
        return;
    }
    if (Global_ACV<std::int32_t>(0x140a62014) != -1 && Time_ACV() - engine::timing::Clock_Origin() - Global_ACV<std::uint32_t>(0x140a62014) > 20000) {
        Global_ACV<std::int32_t>(0x140a62014) = -1;
        String name; Make_Text_ACV(name, 0x140800258, 0x15);
        Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(), Global_ACV<std::int32_t>(0x140a118f8), reinterpret_cast<const std::string*>(&name));
        game_stl::Tidy(&name);
    }
    if (Global_ACV<std::uint8_t>(0x140a62011)) {
        const auto state = Global_ACV<std::uint8_t>(0x140a62012);
        Global_ACV<std::uint8_t>(0x140a62011) = 0;
        // Callee 0x14002d790 ignores incoming RCX; its public declaration has no arguments.
        (void)state; Connect_Player_Web_UW();
    } else Send_Dummy_Connect_Packets_TN();
    const auto expected = Count_Flagged62_And_180(::players::Primary_Field<void>()) - 1;
    bool changed = false;
    if (Global_ACV<std::int32_t>(0x140a62018) < expected) {
        const auto count = Append_Connected_Players_UV();
        changed = count != Global_ACV<std::int32_t>(0x140a62018);
        Global_ACV<std::int32_t>(0x140a62018) = count;
    }
    float progress = static_cast<float>(Global_ACV<std::int32_t>(0x140a62018)) / static_cast<float>(Count_Flagged62_And_180(::players::Primary_Field<void>()) - 1) + 0.7f;
    const float previous = Global_ACV<float>(0x140a62028);
    // COMISS epsilon,delta / JBE: unordered values also enter the changed-progress path.
    const bool progress_changed = !(0.0001f > progress - previous) || !(0.0001f > previous - progress);
    if (progress_changed || !Global_ACV<std::uint32_t>(0x140a6202c)) {
        if (progress_changed) Global_ACV<float>(0x140a62028) = progress;
        Global_ACV<std::uint32_t>(0x140a6202c) = Time_ACV() - engine::timing::Clock_Origin();
    } else {
        auto elapsed = Time_ACV() - Global_ACV<std::uint32_t>(0x140a6202c) - engine::timing::Clock_Origin();
        if (elapsed > 10000) elapsed = 10000;
        progress += (static_cast<float>(static_cast<std::uint64_t>(elapsed)) * 0.05f) / (1000.0f * 10.0f);
    }
    String name; Make_Text_ACV(name, 0x140815a08, 0x14);
    engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(), Global_ACV<std::int32_t>(0x140a118f8), &name, progress);
    game_stl::Tidy(&name);
    if (Global_ACV<std::int32_t>(0x140a62018) != expected) return;
    if (changed) {
        net::Packet_Trace_Flag() = 0;
        auto* player = static_cast<Lobby_Player_ACV*>(Current_Pointer(::players::Primary_Field<void>()));
        if (player) {
            reimpl::original<void(*)(void*, const void*)>(0x140288880)(player, reimpl::at<void>(0x140a11da8));
            player->Ready = 1;
        }
        Broadcast_Map_Download_State_TF(); return;
    }
    if (!Global_ACV<std::uint8_t>(0x140a62013)) {
        if (!(Receive_Pregame_Info_SH() & 0xff)) return;
        net::Network_Pause_Flag() = 1; Sleep_ACV(20);
        Global_ACV<std::uint8_t>(0x140a62013) = static_cast<std::uint8_t>(Start_Map_Transfers_VD());
        net::Network_Pause_Flag() = 0;
        if (Global_ACV<std::uint8_t>(0x140a62013)) return;
    } else {
        net::Network_Pause_Flag() = 1; Sleep_ACV(0);
        bool complete = true;
        auto* list = ::players::Primary_Field<game_stl::Vector<void*>>();
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(list->Last - list->First); ++index) {
            auto* player = static_cast<Lobby_Player_ACV*>(collision::Find_Owner_By_Index(list, index));
            if (player && player->Remote && player->Transfer) {
                auto* transfer = player->Transfer;
                Service_File_Transfer_UE(transfer);
                if (!Is_File_Transfer_Complete(transfer)) complete = false;
                else {
                    if (transfer->Has_Map_Name && &transfer->Map_Name != reimpl::at<String>(0x140a11928)) Assign_String_TA(reimpl::at<void>(0x140a11928), transfer->Map_Name.c_str(), transfer->Map_Name.Size);
                    Destroy_Object_120(transfer, 1); player->Transfer = nullptr;
                }
            }
        }
        net::Network_Pause_Flag() = 0;
        if (!complete) { Update_Transfer_Progress_UY(); return; }
        Global_ACV<std::uint8_t>(0x140a62013) = 0;
    }
    Start_Multiplayer_Game_ACV(); // rule 15.
}
REIMPL_REPLACE(0x1400c9900, Handle_Connection_Dialog_ACV);

void Start_Multiplayer_Game_ACV() {
    if (Global_ACV<std::uint8_t>(0x140a62210)) reimpl::original<void(*)()>(0x1400ee3c0)();
    if (Global_ACV<std::int32_t>(0x140a118fc) == 1 || Global_ACV<std::int32_t>(0x140a118fc) == 4) {
        const bool campaign = Global_ACV<std::int32_t>(0x140a118fc) == 1;
        if (Global_ACV<std::uint8_t>(0x140a62010)) {
            net::Packet_Trace_Flag() = 0;
            Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), Global_ACV<std::int32_t>(0x140a118f8), 1);
            Global_ACV<std::int32_t>(0x140a118f8) = -1; Global_ACV<std::uint8_t>(0x140a62010) = 0;
        }
        reimpl::original<void(*)()>(0x14009da90)();
        const auto selected = Global_ACV<std::int32_t>(campaign ? 0x140a11758 : 0x140a11900);
        engine::simulation::Random_State() = (*engine::modes::Manager_Field<std::uint32_t,0xe0>());
        if (selected != -1) {
            String name;
            reimpl::original<void*(*)(void*, void*, std::int32_t)>(0x140054c60)(&engine::saves::Metadata(), &name, selected);
            if (!(Load_Save_Game_ACV(&engine::saves::Metadata(), -1, nullptr, name.c_str()) & 0xff)) {
                game_stl::Tidy(&name);
                return;
            }
            Fixup_Loaded_Connections_SR();
            if (campaign) Global_ACV<std::int32_t>(0x140a11758) = -1;
            engine::ui::Release_Menu_Background();
            game_stl::Tidy(&name); return;
        }
    }
    WString map; Empty_Wide_ACV(map);
    if (Global_ACV<std::int32_t>(0x140a118fc) == 1) {
        auto& source = (*engine::net::Broadcaster_Field<WString>(0x78));
        Assign_Wide_Text_TC(&map, source.c_str(), source.Size);
        Global_ACV<std::int32_t>(0x140a62024) = Global_ACV<std::int32_t>(0x140a61f30);
    } else if (Global_ACV<std::int32_t>(0x140a118fc) == 4) {
        auto& source = Global_ACV<WString>(0x140a11948);
        Assign_Wide_Text_TC(&map, source.c_str(), source.Size);
    }
    if (Global_ACV<std::uint32_t>(0x140a62024) == 0) {
        Copy_Reference_Collections_ST(reimpl::at<void>(0x140a62040), ::players::Primary_Field<void>());
        game_stl::Vector<String*> choices{};
        const auto count = static_cast<std::int32_t>(Collect_Selected_Objects_UC(engine::resources::Campaigns(), &choices, 1, 1));
        String* choice = *choices.First; // Original dereferences even when count <= 0.
        for (std::int64_t index = 0; index < count; ++index) {
            auto* candidate = choices.First[index];
            String copy, narrowed;
            Copy_String_Construct(&copy, candidate);
            auto* result = static_cast<String*>(Construct_Utf8_From_Wide_BV(&narrowed, map.c_str()));
            const bool equal = copy.Size == result->Size && std::memcmp(copy.c_str(), result->c_str(), copy.Size) == 0;
            game_stl::Tidy(&narrowed); game_stl::Tidy(&copy);
            if (equal) { choice = candidate; break; }
        }
        engine::ui::Release_Menu_Background();
        Initialize_Campaign_ABH(engine::modes::Manager_Field<void,0x0>(), engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name), choice, Global_ACV<std::int32_t>(0x140a118fc), 1, nullptr);
        Refresh_List_Visibility_VZ((*engine::modes::Manager_Field<Mode_ACV*,0x38>())->Objects);
        if (choices.First) game_stl::Free_Storage(&choices);
    } else if (Global_ACV<std::uint32_t>(0x140a62024) - 1 <= 1) {
        Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
        Pop_Active_Mode_WQ(engine::modes::Manager_Field<void,0x0>(), 1);
        Copy_Reference_Collections_ST(reimpl::at<void>(0x140a62040), ::players::Primary_Field<void>());
        Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
        Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
        engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
        (*engine::modes::Manager_Field<std::uint32_t,0x80>()) = 1;
        Shutdown_Script_Globals_ZB(); Reset_Lua_Debugger_RB();
        String narrowed;
        Construct_Utf8_From_Wide_BV(&narrowed, map.c_str());
        auto* record = static_cast<Map_Record_ACV*>(Find_Named_Record_KL(engine::maps::Get(), &narrowed));
        WString planet; Empty_Wide_ACV(planet);
        if (!record) {
            Map_Description_ACV description;
            Construct_Player_Description_LK(&description);
            String owned; Copy_String_Construct(&owned, &narrowed);
            Parse_Map_Header_UX(engine::maps::Get(), &owned, &description);
            if (description.Index != -1 && description.Valid == 1) Assign_Wide_Text_TC(&planet, description.Planet.c_str(), description.Planet.Size);
            Destroy_Text_Record_RH(&description);
        } else if (record->Has_Planet) Assign_Wide_Text_TC(&planet, record->Planet.c_str(), record->Planet.Size);
        String planet_name;
        auto* text = static_cast<String*>(Construct_Utf8_From_Wide_BV(&planet_name, planet.c_str()));
        void* context = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(text));
        game_stl::Tidy(&planet_name);
        if (!context) context = Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(), reimpl::at<const char>(0x140815a30));
        String map_name;
        auto* result = Construct_Utf8_From_Wide_BV(&map_name, map.c_str());
        Move_Assign_String_KX_Entry(reimpl::at<void>(0x140a11908), result); game_stl::Tidy(&map_name);
        auto& selected_map = Global_ACV<String>(0x140a11908);
        auto& transferred_map = Global_ACV<String>(0x140a11928);
        if (transferred_map.Size && !Global_ACV<std::uint8_t>(0x140a62012) && &selected_map != &transferred_map) Assign_String_TA(&selected_map, transferred_map.c_str(), transferred_map.Size);
        Debug_Printf("MPDialogClass::Start_Game - starting map '%s'\012", selected_map.c_str());
        String original_map;
        auto* original = static_cast<String*>(Construct_Utf8_From_Wide_BV(&original_map, map.c_str()));
        Activate_Battle_Load_ZP(Global_ACV<std::uint32_t>(0x140a118fc), Global_ACV<std::int32_t>(0x140a62024), nullptr, 0xffffffff, selected_map.c_str(), reinterpret_cast<std::uint64_t>(context), original->c_str());
        game_stl::Tidy(&original_map);
        Execute_Console_Command_ABS(engine::console::Get(), reimpl::at<const char>(0x140815a70));
        game_stl::Tidy(&planet); game_stl::Tidy(&narrowed);
    }
    game_stl::Tidy(&map); // rule 15.
}
REIMPL_REPLACE(0x1400c7ca0, Start_Multiplayer_Game_ACV);

void Handle_Load_Dialog_ACV(void* input) {
    auto* event = static_cast<Dialog_Event_ACV*>(input);
    void* entries = engine::ui::Primary_GUI_Field<void,0>();
    const bool trace_load=engine::development::Background()&&engine::development::Environment("EAW_FORK_LOAD_GAME")=="1";
    if(trace_load&&(event->Kind==1||event->Kind==10)){std::fprintf(stderr,"Fork load event: kind=%u control=%s active=%u confirmation=%u deferred=%u ready=%u\n",event->Kind,event->Control.c_str(),unsigned(engine::saves::Load_Dialog().Active),unsigned(engine::saves::Load_Dialog().Confirmation),unsigned(engine::ui::Deferred_Dialog().Active),unsigned(engine::ui::Deferred_Dialog_Ready()));std::fflush(stderr);}
    auto close = [] {
        reimpl::original<void(*)()>(0x1400bc230)();
        if (engine::saves::Load_Dialog().From_Menu == 1) Show_Main_Menu_AAY();
        else Show_Game_Options_VF();
    };
    auto selection = [entries] {
        String name; Make_Text_ACV(name, 0x1408153e8, 0x12);
        const auto index = engine::ui::Selected_Named_Listbox_Row_Id(entries, engine::saves::Load_Dialog().Dialog, &name);
        game_stl::Tidy(&name);
        return index;
    };
    auto loading = [trace_load] {
        String sound; Make_Text_ACV(sound, 0x1408054b8, 0x11);
        Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &sound, 0.0f, 0, 0);
        game_stl::Tidy(&sound);
        Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), Time_ACV() - engine::timing::Clock_Origin(), *engine::simulation::Synchronizer_Field<std::uint32_t,0>(), 3);
        String custom; Make_Text_ACV(custom, 0x140815488, 0x14);
        WString fourth, third, second, caption;
        Make_Wide_ACV(fourth, 0x1407ff7e8, 0);
        Make_Wide_ACV(third, 0x1407ff7e8, 0);
        Make_Wide_ACV(second, 0x1407ff7e8, 0);
        Make_Wide_ACV(caption, 0x1408154a0, 0x19);
        Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reinterpret_cast<void*>(reimpl::original<void(*)(std::int32_t)>(0x1400bf820))), &caption, &second, &third, &fourth, nullptr, nullptr, nullptr, &custom, 0);
        game_stl::Tidy(&caption); game_stl::Tidy(&second); game_stl::Tidy(&third); game_stl::Tidy(&fourth);
        engine::saves::Load_Dialog().Confirmation = 1;
        if(trace_load){std::fprintf(stderr,"Fork load popup published: active=%u id=%d\n",unsigned(engine::ui::Deferred_Dialog().Active),engine::ui::Deferred_Dialog().Id);std::fflush(stderr);}
        game_stl::Tidy(&custom);
    };
    if (engine::saves::Load_Dialog().Confirmation && engine::ui::Deferred_Dialog_Ready()) {
        engine::saves::Load_Dialog().Confirmation = 0;
        if (!engine::saves::Load_Dialog().Recordings) Load_Selected_Save_ACV();
        else {
            WString text; Empty_Wide_ACV(text);
            String name; Make_Text_ACV(name, 0x1408153e8, 0x12);
            const auto index = Read_Entry_Wide_Text_BP(entries, engine::saves::Load_Dialog().Dialog, reinterpret_cast<const std::string*>(&name), &text, nullptr, nullptr, nullptr);
            game_stl::Tidy(&name);
            if (index != 0xffffffff) {
                if (engine::saves::Load_Dialog().Active) {
                    Disable_Entry_By_Id_BP(entries, engine::saves::Load_Dialog().Dialog, 1);
                    engine::saves::Load_Dialog().Dialog = -1;
                    engine::saves::Load_Dialog().Active = 0;
                }
                engine::ui::Release_Menu_Background();
                if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*, std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(), 0);
                Load_Recorded_Skirmish_ABC(Global_ACV<String*>(0x140a61f68)[static_cast<std::int32_t>(index)].c_str());
            }
            game_stl::Tidy(&text);
        }
        if (engine::ui::Deferred_Dialog().Active) Cancel_Deferred_Entry_QX();
        // A failed manual attempt can leave this same list on top again.
        // Never route the completion event back into its Begin/Cancel handlers.
        if (!engine::saves::Load_Dialog().Recordings && engine::saves::Load_Dialog().Active) return;
    }
    if (!Back_Entry_Has_Id(entries, engine::saves::Load_Dialog().Dialog)) return;
    if (event->Kind == 0) { close(); return; }
    if (event->Kind == 1) {
        if (Control_Is_ACV(event, "IDC_LOAD_GAME_BUTTON", 0x14)) {
            if(trace_load){std::fprintf(stderr,"Fork load selected row query: result=%d\n",selection());std::fflush(stderr);}
            if (selection() != -1 && !engine::ui::Deferred_Dialog().Active && !engine::saves::Load_Dialog().Confirmation) loading();
        }
        if (Control_Is_ACV(event, engine::saves::Dialog_Text(0x1408154d8), 0x16)) {
            const auto index = selection();
            if (index != -1 && !engine::ui::Deferred_Dialog().Active) {
                engine::saves::Load_Dialog().Selected = index;
                WString no, blank, yes, caption;
                Make_Wide_ACV(no, 0x140803080, 0xe);
                Make_Wide_ACV(blank, 0x1407ff7e8, 0);
                Make_Wide_ACV(yes, 0x1408030a0, 0xf);
                Make_Wide_ACV(caption, 0x1408154f0, 0x13);
                const auto confirm_delete = +[](std::uint32_t button) -> std::uintptr_t {
                    Delete_Recording_Confirmation_ACY(static_cast<std::int32_t>(button));
                    return 0;
                };
                Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(confirm_delete), &caption, &yes, &blank, &no, nullptr, nullptr, nullptr, nullptr, 0);
                game_stl::Tidy(&caption); game_stl::Tidy(&yes); game_stl::Tidy(&blank); game_stl::Tidy(&no);
            }
        }
        if (Control_Is_ACV(event, engine::saves::Dialog_Text(0x1407ffb88), 0x16)) close();
    } else if (event->Kind == 3 && Control_Is_ACV(event, "IDC_CHECK_RECORDINGS", 0x14)) {
        String name; Make_Text_ACV(name, 0x1408153d0, 0x14);
        engine::saves::Load_Dialog().Recordings = engine::ui::Named_Checkbox_State(entries, engine::saves::Load_Dialog().Dialog, &name);
        game_stl::Tidy(&name);
        if (engine::saves::Load_Dialog().Recordings) held::Refresh_Recorded_Game_List_HELD();
        else Refresh_Save_Game_List_YB();
    } else if (event->Kind == 10 && Control_Is_ACV(event, "IDC_SAVE_GAME_LIST", 0x12)) {
        if (selection() != -1 && !engine::ui::Deferred_Dialog().Active && !engine::saves::Load_Dialog().Confirmation) loading();
    }
    // rule 15: only residual call/temporary values reach the return.
}
REIMPL_REPLACE(0x1400bc270, Handle_Load_Dialog_ACV);

bool Handle_Game_Hotkey_ACV(std::int32_t key) {
    if (engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()) == 1 ||
        !(*engine::modes::Manager_Field<void*,0x38>()) || key == 0x1b || (*engine::modes::Manager_Field<std::uint8_t,0x1e4>())) return false;
    const auto action = static_cast<std::uint32_t>(Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings), key));
    auto* mode = (*engine::modes::Manager_Field<Input_Mode_ACV*,0x38>());
    void* selection = engine::ui::HUD_Field<void,0x0>();
    void* interface = engine::ui::Command_Bar_At<void,0x140b27f60>();
    if (action <= 9) { Select_Control_Group_TL(selection, (action + 1) % 10, 0, 0); return true; }
    if (action >= 0x7b && action <= 0x84) { Select_Control_Group_TL(selection, (action - 0x7b + 1) % 10, 1, 0); return true; }
    if (action >= 0x85 && action <= 0x8e) { Select_Control_Group_TL(selection, (action - 0x85 + 1) % 10, 0, 1); return true; }
    if (action >= 0x8f && action <= 0x98) { Select_Control_Group_XJ(selection, (action - 0x8f + 1) % 10); return true; }
    // Decoded image-relative jump table at 0x140065204, including its shared targets.
    std::int32_t component = -1;
    switch (action) {
    case 0xa: Select_All_Command_XN(); return true;
    case 0xb: {
        if (!(*engine::modes::Manager_Field<void*,0x38>()) || Mode_Kind_ACV((*engine::modes::Manager_Field<void*,0x38>())) == 0) return false;
        float point[2];
        reimpl::original<float*(*)(void*, float*)>(0x1400365d0)(selection, point);
        float copy[2] = {point[0], point[1]};
        auto* object = static_cast<Input_Object_ACV*>(Pick_Object_At_Point_SO(selection, copy, nullptr));
        if (object && object->Player_Id == Current_Pointer_Field_4C(::players::Primary_Field<void>()))
            reimpl::original<void(*)(void*, std::uint8_t)>(0x140037450)(object->Type, 1);
        return true;
    }
    case 0xc:
    case 0xd:
        if (Mode_Kind_ACV((*engine::modes::Manager_Field<void*,0x38>())) == 0) {
            const bool owned = reimpl::original<bool(*)(void*)>(0x1403ce910)(interface);
            if (action == 0xc) { if (owned) Select_Next_Owned_Planet_CQ(interface); else Select_Next_Planet_ABM(interface); }
            else { if (owned) Select_Previous_Owned_Planet_CQ(interface); else Select_Previous_Planet_ABM(interface); }
        } else if (action == 0xc) Issue_Selected_Object_Order_TN(interface, 0);
        else Issue_Selected_Order_Prepend_TV(interface);
        return true;
    case 0xe: case 0xf: case 0x11: case 0x12: case 0x17: {
        if (!Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>()))) return false;
        const std::uintptr_t address = action == 0xe ? 0x140b29fc0 : action == 0xf ? 0x140b29fc1 : action == 0x11 ? 0x140b29fc2 : action == 0x12 ? 0x140b29fc4 : 0x140b29fc3;
        (*reinterpret_cast<std::uint8_t*>(static_cast<unsigned char*>(engine::ui::Command_Bar())+(address-0x140b27f60))) = (*reinterpret_cast<std::uint8_t*>(static_cast<unsigned char*>(engine::ui::Command_Bar())+(address-0x140b27f60))) == 0;
        return true;
    }
    case 0x10:
        if (!Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>()))) return false;
        Queue_Selection_Event_29(); return true;
    case 0x13:
        if (Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>()))) { Request_Retreat_YB(interface); Retreat_Clicked_YE(interface); }
        return false;
    case 0x14:
        if (!Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>()))) return false;
        Update_Recruitment_Notification_ABR(interface); return true;
    case 0x15:
        if (!(*engine::modes::Manager_Field<void*,0x38>()) || !Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>()))) return false;
        Toggle_Interface_Timer(interface); return true;
    case 0x16: {
        if (!mode || !Mode_Tactical_ACV(mode)) return false;
        for (std::int32_t index = 0; index < reimpl::original<std::int32_t(*)(void*)>(0x14018ced0)(mode); ++index) {
            const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
            auto* object = reimpl::original<Input_Object_ACV*(*)(void*, std::int32_t, std::int32_t)>(0x14035e4d0)(mode, player, index);
            if (!object) continue;
            // signature from call sites 0x1400646df/0x14006471e: RCX object, EDX behavior id; RAX pointer.
            auto query = reinterpret_cast<void*(*)(void*, std::uint32_t)>(object->Vtable[2]);
            void* behavior = query(object, 0x2f);
            if (behavior) {
                if (object->Weapon_Range && !(Range_Fraction_Of_Global_Clamped(object->Weapon_Range) < 1.0f)) {
                    Toggle_Weapon_Activation_YA(behavior, object); return true;
                }
            } else if (reinterpret_cast<void*(*)(void*, std::uint32_t)>(object->Vtable[2])(object, 0x37)) return false;
        }
        if (Mode_Kind_ACV(mode) == 1) {
            const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if (Entry_Slot_Active_Entry(mode->Player_Entries, player)) {
                Toggle_Shadow_Blob_YB(interface, 0); return true;
            }
        }
        return false;
    }
    case 0x18: component=2; break; case 0x19: component=7; break; case 0x1a: component=0x11; break;
    case 0x1b: component=0x16; break; case 0x1c: component=0x24; break;
    case 0x2b: reimpl::original<void(*)(void*, std::int32_t)>(0x1402dccf0)(interface,0x3c); [[fallthrough]];
    case 0x1d: component=0xb; break;
    case 0x1e: component=0x1b; break; case 0x1f: component=0x1c; break; case 0x20: component=0x1d; break;
    case 0x21: case 0x40: component=0x27; break; case 0x22: component=0x26; break; case 0x23: component=0x2d; break;
    case 0x24: component=0x28; break; case 0x25: case 0x34: component=0xa; break;
    case 0x26: component=0x40; break; case 0x27: component=0x41; break; case 0x28: component=0x2f; break;
    case 0x29: case 0x3f: component=0x38; break; case 0x2a: component=0x44; break;
    case 0x2c: case 0x73: component=0x45; break; case 0x2d: component=0x43; break; case 0x2e: component=1; break;
    case 0x2f: component=0x1e; break; case 0x30: component=3; break; case 0x31: component=5; break;
    case 0x32: component=6; break; case 0x33: component=9; break; case 0x35: component=0x20; break;
    case 0x36: component=0x2b; break; case 0x37: component=0x29; break;
    case 0x38: Open_Component_Dialog_WB(interface); return true;
    case 0x39: case 0x7a: component=0x3f; break;
    case 0x6d: reimpl::original<void(*)(void*, std::int32_t)>(0x1402dccf0)(interface,0x36); [[fallthrough]];
    case 0x3a: component=0x30; break;
    case 0x3b: component=0x3a; break; case 0x3c: component=0x47; break; case 0x3d: component=0x37; break;
    case 0x3e: component=0x3d; break; case 0x41: case 0x79: component=0x3e; break; case 0x42: component=0x4b; break;
    case 0x43:
        if ((*engine::modes::Manager_Field<void*,0x38>())) {
            if (engine::ui::Droid_Log().Active) Close_Summary_Dialog();
            else if (Global_ACV<std::uint8_t>(0x140a61e48)) Close_Data_Chart_Stats_Dialog();
            else if (Global_ACV<std::uint8_t>(0x140a62590)) reimpl::original<void(*)()>(0x140118390)();
            else if (engine::ui::Tech_Tree().Active) End_Tactical_UI_Mode_NA();
            else reimpl::original<void(*)()>(0x14009cec0)();
        }
        return false;
    case 0x44:
        if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && (*engine::modes::Manager_Field<void*,0x38>())) Show_Ingame_Chat_VC();
        return true;
    case 0x49: case 0x4a: case 0x4b: {
        if (!(*engine::modes::Manager_Field<void*,0x38>())) return false;
        if (action == 0x4b && Mode_Kind_ACV((*engine::modes::Manager_Field<void*,0x38>())) == 0) { Find_And_Select_Campaign_Planet_AAY(interface); return true; }
        void* camera = Mode_Camera_ACV((*engine::modes::Manager_Field<void*,0x38>()));
        if (!camera) return false;
        if (action == 0x4a) TacticalCameraControllerClass_Reset_OE(camera);
        else Restore_Camera_State(camera, action == 0x4b);
        return true;
    }
    case 0x4c:
        if ((*engine::modes::Manager_Field<void*,0x38>()) && Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>())) &&
            (Mode_Kind_ACV(mode)==1 || Mode_Kind_ACV(mode)==2) && !tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))
            reimpl::original<void(*)(void*)>(0x1402d07b0)(Mode_Camera_ACV(mode));
        return false;
    case 0x50: engine::video::Frame_Capture().Request=1; return true;
    case 0x51: Quick_Save_ABI(&engine::saves::Metadata()); return true;
    case 0x52: Load_Quick_Save_ACV(&engine::saves::Metadata()); return true;
    case 0x53:
        if (!(*engine::modes::Manager_Field<void*,0x38>())) return false;
        if (Mode_Kind_ACV((*engine::modes::Manager_Field<void*,0x38>()))==1 || Mode_Kind_ACV(mode)==2)
            (*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a078>())=(*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a078>())==0;
        else if (Mode_Kind_ACV(mode)==0) Click_GUI_Item_43_WC();
        return true;
    case 0x54: case 0x55: case 0x56:
        if (Current_Pointer(::players::Primary_Field<void>())) Queue_Uppercase_Name_SZ(Current_Pointer(::players::Primary_Field<void>()), action-0x54);
        return true;
    case 0x57:
        if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            if (*audio::Audio_Constants_Field<void*,0x88>()) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), *audio::Audio_Constants_Field<void*,0x88>(), 0.0f, 0, 0);
            void* storage=game_stl::Game_New(0x48);
            void* command=storage ? reimpl::original<void*(*)(void*)>(0x140498ca0)(storage) : nullptr;
            reimpl::original<void(*)(void*)>(0x14001fa90)(command);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), command);
        }
        return true;
    case 0x58:
        if ((*engine::modes::Manager_Field<void*,0x38>()) && static_cast<std::uint32_t>(Mode_Kind_ACV((*engine::modes::Manager_Field<void*,0x38>())))-1 < 2) {
            const bool increment=(*engine::ui::Command_Bar_At<std::int32_t,0x140b2a600>())<1;
            Change_Mode_Disable_Count_ZR(interface, (*engine::ui::Command_Bar_At<std::int32_t,0x140b2a600>())>0);
            auto& count=*engine::ui::Input_Disable_Count_Field<std::int32_t>();
            count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+(increment ? 1u : 0xffffffffu));
            if (!increment && count<0) count=0;
        }
        return true;
    case 0x59: Execute_Console_Command_ABS(engine::console::Get(), reimpl::at<const char>(0x1407ff9b0)); return false;
    case 0x5a: component=0x22; break; case 0x5b: component=0x2c; break; case 0x5c: component=0xd; break;
    case 0x5d: component=0xe; break; case 0x5e: component=0xf; break; case 0x5f: component=0x19; break;
    case 0x60: component=0x13; break; case 0x61: component=0x12; break; case 0x62: component=0x2e; break;
    case 0x63: component=0x1f; break; case 0x64: component=0x23; break; case 0x65: component=0x2a; break;
    case 0x66: component=0x21; break; case 0x67: component=0x17; break; case 0x68: component=0x14; break;
    case 0x69: component=0x15; break; case 0x6a: component=0x10; break; case 0x6b: component=0x25; break;
    case 0x6c: component=0x35; break; case 0x6e: component=0x39; break; case 0x6f: component=0x34; break;
    case 0x70: component=0x33; break; case 0x71: component=0x32; break; case 0x72: component=0x42; break;
    case 0x74: component=0x49; break; case 0x75: component=0x46; break; case 0x76: component=0x48; break;
    case 0x77: component=0x31; break; case 0x78: component=0x3b; break;
    default: return false;
    }
    reimpl::original<void(*)(void*, std::int32_t)>(0x1402dccf0)(interface,component);
    return true;
}
REIMPL_REPLACE(0x140063f00, Handle_Game_Hotkey_ACV);

bool Handle_Key_Down_ACV(std::int32_t key, std::uint32_t state) {
    if(key==0x1b)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeHandlerEntered);
    auto cancel_preview = [] {
        engine::ui::Splash_Control().Active=0;
        if (engine::ui::Splash_Rectangle()) {
            engine::ui::Release_Splash_Rectangle();
            Play_Environment_By_Mode_WS(engine::modes::Manager_Field<void,0x0>(), 1);
            Set_Audio_Volume_Ramp_BZ(audio::Primary_Audio_Field<void,0x0>(), 1, Global_ACV<float>(0x140a10ca0), 0.0f);
            Set_Audio_Volume_Ramp_BZ(audio::Primary_Audio_Field<void,0x0>(), 2, Global_ACV<float>(0x140a10ca4), 0.0f);
            auto* mode=(*engine::modes::Manager_Field<Input_Mode_ACV*,0x38>());
            if (mode && mode->Tactical_State) End_Deferred_Pairs_YV(mode->Tactical_State, 1);
        }
        engine::ui::Splash_Control().Create_After_Frame=0;
        return true;
    };
    if (engine::ui::Splash_Control().Active) {
        if(key==0x1b)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeEarlySplashBranch);
        return cancel_preview();
    }
    if ((*engine::video::Field<void*,0x140b30690>()) && (*engine::video::Field<std::uint8_t,0x140b3069b>()) && !engine::ui::Main_Menu_Active()) {
        if(key==0x1b)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeEarlyMovieBranch);
        if ((key==0x1b || key==0x20) && !(*engine::video::Field<Movie_ACV*,0x140b306d0>())->Unskippable) {
            Stop_Movie_Rendering_RN();
            if(key==0x1b)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeMovieStopReturned);
        }
        return true;
    }
    if (engine::ui::Profile_Diagnostic_Overlay()->Enabled && Select_Profile_Key_QB(reinterpret_cast<const char*>(engine::ui::Profile_Diagnostic_Overlay()),key,static_cast<std::int32_t>(state))) return true;
    if (Handle_Console_Key_ACC(engine::console::Get(),key,static_cast<std::int32_t>(state))) return true;
    if (Handle_Demo_Key_ACB(engine::application::Demo_Field<void,0x0>(),key)) return true;
    auto* dialog=static_cast<String*>(Get_Last_List_Name_LL(engine::ui::Primary_GUI_Field<void,0>()));
    if (dialog->Size==0x14 && std::memcmp(dialog->c_str(),"IDD_MAIN_MENU_DIALOG",0x14)==0) {
        if(key==0x1b)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeMenuDialogBranch);
        // Compressed switch decoded from 0x140063220 and 0x1400631ec.
        switch (key) {
        case 0xd:
            if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) || !(*engine::modes::Manager_Field<void*,0x38>())) {
                if (engine::ui::Main_Menu_Active() && !*engine::application::Demo_Field<std::uint8_t,0xc>()) {
                    engine::application::Reset_Demo_Timer(engine::application::Demo_Field<void,0x0>());
                    Advance_Demo_Map_AAP(engine::application::Demo_Field<void,0x0>());
                }
            } else Show_Ingame_Chat_VC();
            break;
        case 0x21: case 0x22: case 0x24:
            if (!engine::application::Startup().Debug_Commands_Allowed) break;
            if (key==0x21) engine::gameobject::Definition_Scale()+=0.5f; // .rdata 0x1408007c0.
            else if (key==0x22) {
                const float reduced=engine::gameobject::Definition_Scale()-0.5f;
                engine::gameobject::Definition_Scale()=reduced;
                if (!(reduced>1.0f)) engine::gameobject::Definition_Scale()=1.0f; // unordered clamps too.
            } else engine::gameobject::Definition_Scale()=1.0f;
            Button_Sound_ACV(); break;
        case 0x30:
            if (engine::application::Startup().Debug_Commands_Allowed==1 && reimpl::original<bool(*)()>(0x14020e2d0)()==1) {
                auto* campaign=static_cast<String*>(Lookup_Uppercase_Name_CA(engine::resources::Campaigns(),engine::config::Game_Constants_Field<const std::string,0xfb8>()));
                if (campaign) {
                    engine::ui::Release_Menu_Background(); Clear_Global_Render_State_RG(1);
                    if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*,std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
                    if ((*engine::modes::Manager_Field<void*,0x38>())) Process_Leaving_Players_ABX(0);
                    Debug_Printf("Debug key: Force starting a new campaign '%s'...\010",campaign->c_str());
                    Initialize_Campaign_ABH(engine::modes::Manager_Field<void,0x0>(),engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name),campaign,0,1,nullptr);
                }
            }
            break;
        case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: {
            if (engine::application::Startup().Debug_Commands_Allowed!=1 || reimpl::original<bool(*)()>(0x14020e2d0)()!=1 || reimpl::original<bool(*)()>(0x14020e2b0)()!=1 || key<0x31 || (*engine::config::Game_Constants_Field<std::int32_t,0xf98>())<=key-0x31) break;
            const auto index=key-0x31;
            String map; Copy_String_Construct(&map,&(*engine::config::Game_Constants_Field<String*,0xf90>())[index]);
            if (map.Size) {
                if (*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*,std::uint8_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
                Clear_Global_Render_State_RG(1);
                String faction; game_stl::Construct_Empty(&faction);
                if (index<(*engine::config::Game_Constants_Field<std::int32_t,0xfb0>())) {
                    auto& source=(*engine::config::Game_Constants_Field<String*,0xfa8>())[index];
                    if (&faction!=&source) Assign_String_TA(&faction,source.c_str(),source.Size);
                    if (faction.Capacity<0x10 || faction.Pointer) Assign_String_TA(engine::tutorial::Field<void>(0x1f8),faction.c_str(),std::strlen(faction.c_str()));
                    else { auto& global=*engine::tutorial::Field<String>(0x1f8); global.Size=0; (global.Capacity>=0x10 ? global.Pointer : global.Buffer)[0]=0; }
                }
                Load_Map_Dialog_AAY(map.c_str()); Fade_To_Black_NS(engine::ui::Modal_State());
                game_stl::Tidy(&faction);
            }
            game_stl::Tidy(&map); break;
        }
        case 0x41:
            if (engine::application::Startup().Debug_Commands_Allowed==1) {
                reimpl::original<void(*)()>(0x140067540)();
                if (!reimpl::original<bool(*)()>(0x14020e2b0)()) {
                    if (!reimpl::original<bool(*)()>(0x14020e2d0)()) { if (!Global_ACV<std::uint8_t>(0x140a61a90)) Open_Sound_Audition_YN(); }
                    else if (!Global_ACV<std::uint8_t>(0x140a62198)) Initialize_SFX_Validation_YM();
                } else {
                    if (!reimpl::original<bool(*)()>(0x14020e2d0)()) { if (!Global_ACV<std::uint8_t>(0x140a625f0)) Initialize_Text_Validation_AAB(); }
                    else if (!Global_ACV<std::uint8_t>(0x140a62258)) Initialize_Speech_Validation_YO();
                }
            }
            break;
        case 0x4d:
            if (engine::application::Startup().Debug_Commands_Allowed==1) {
                if (!Global_ACV<std::uint8_t>(0x140a6200c)) Open_Mouse_Preview_WG(); else Close_Mouse_Pointer_Dialog();
            }
            break;
        case 0x53:
            if (engine::application::Startup().Debug_Commands_Allowed) {
                void* sound=Find_Name_Hash_KQ(audio::Primary_Sound_Manager_Field<void,0x0>(),reimpl::at<const char>(0x140803178));
                if (sound) {
                    if (!Global_ACV<std::uint8_t>(0x140a61b28)) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
                    else Remove_Or_Fade_Audio_UC(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f);
                    Global_ACV<std::uint8_t>(0x140a61b28)^=1;
                }
            }
            break;
        case 0x70: case 0x71: case 0x72:
            if (engine::application::Startup().Debug_Commands_Allowed) {
                if (Global_ACV<std::uint8_t>(0x140a61a90)==1) reimpl::original<void(*)()>(0x1400595a0)();
                if (Global_ACV<std::uint8_t>(0x140a625f0)==1) Shutdown_Text_ID_Tracking_WU();
                if (Global_ACV<std::uint8_t>(0x140a62198)==1) Close_Speech_State_WK();
                if (Global_ACV<std::uint8_t>(0x140a62258)==1) Close_Speech_Tool_WN();
                if (key==0x70) Initialize_Text_Validation_AAB();
                else if (key==0x71) Initialize_SFX_Validation_YM();
                else Initialize_Speech_Validation_YO();
            }
            break;
        default: break;
        }
        return true;
    }
    if (Global_ACV<std::uint8_t>(0x140a62320) && Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key)==0x53) { Close_Story_Dialog_WS(); return true; }
    float point[2]={0.0f,0.0f};
    if (static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),0xd,key,point,state))==1) {
        if(key==0x1b)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeGUIConsumed);
        return true;
    }
    if (reimpl::original<bool(*)(void*,std::int32_t)>(0x14044b3a0)(engine::ui::Modal_State(),key)) return true;
    if (Handle_Camera_Key_ZN(engine::camera::Motion_Field<void,0x0>(),key)) return true;
    if (key==0x1b) {
        const auto kind=(*engine::modes::Manager_Field<void*,0x38>()) ? Mode_Kind_ACV((*engine::modes::Manager_Field<void*,0x38>())) : (*engine::modes::Manager_Field<std::int32_t,0x1c>());
        if (static_cast<std::uint32_t>(kind)-1<2) {
            if (void* camera=Mode_Camera_ACV((*engine::modes::Manager_Field<void*,0x38>()))) Set_Transition_State2_UB(camera,0);
        }
    }
    if (Handle_Mode_Key_NL(engine::ui::HUD_Field<void,0x0>(),key)) return true;
    if (Handle_Game_Hotkey_ACV(key)) return true;
    if (key==0xd) {
        if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && (*engine::modes::Manager_Field<void*,0x38>())) Show_Ingame_Chat_VC();
        return false;
    }
    if (key==0x1b) {
        if (engine::ui::Main_Menu_Active()) { engine::application::Current().Quit=1;
            engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeQuitAssigned);
            return false; }
        if (engine::ui::Splash_Control().Active) return cancel_preview();
        if ((*engine::modes::Manager_Field<void*,0x38>()) && tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) && *engine::camera::Motion_Field<std::uint32_t,0x37c>()==4)
            Story_Handle_Esc_ZF((*engine::modes::Manager_Field<Input_Mode_ACV*,0x38>())->View_State);
        if ((*engine::video::Field<void*,0x140b30690>()) && (*engine::video::Field<std::uint8_t,0x140b3069b>()) && !(*engine::video::Field<Movie_ACV*,0x140b306d0>())->Unskippable) { Stop_Movie_Rendering_RN(); return false; }
        if (!(*engine::modes::Manager_Field<void*,0x38>()) || *engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()>0 || tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) return false;
        Show_Game_Options_VF(); return true;
    }
    if (key==0x7a) {
        if (!engine::application::Startup().Debug_Commands_Allowed) return false;
        engine::application::Startup().Debug_Commands_Active=engine::application::Startup().Debug_Commands_Active==0;
        String sound;
        if (engine::application::Startup().Debug_Commands_Active) Make_Text_ACV(sound,0x1408031c0,0x11); else Make_Text_ACV(sound,0x140803158,0x1e);
        Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0); game_stl::Tidy(&sound);
        // 14001fa90 is the folded empty debug notification; it reads neither argument.
        return false;
    }
    if (key!=0x23) return false;
    void* mode=(*engine::modes::Manager_Field<void*,0x38>());
    if (!mode) return false;
    if (static_cast<std::uint8_t>(Byte_30_Of_Ptr_1F0_Or_Zero(mode))) reimpl::original<void(*)(void*)>(0x1403c0f60)(reimpl::original<void*(*)(void*)>(0x14035e4c0)(mode));
    if (!engine::application::Startup().Debug_Commands_Active || leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return false;
    if (Mode_Kind_ACV(mode)==0) {
        WString blank; Make_Wide_ACV(blank,0x1408005e4,1);
        mode=(*engine::modes::Manager_Field<void*,0x38>());
        auto callback=(*static_cast<void***>(mode))[77];
        void* player=Current_Pointer(::players::Primary_Field<void>());
        // signature from call site 0x140062bc9: RCX mode, RDX player, R8 WString; result ignored.
        reinterpret_cast<void(*)(void*,void*,const WString*)>(callback)(mode,player,&blank);
        game_stl::Tidy(&blank);
        if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            auto* planet=(*engine::ui::Command_Bar_At<Build_Planet_ACV*,0x140b2a0b0>());
            if (planet && planet->Queues) {
                auto* queues=planet->Queues;
                if (queues->Building_Count>0) { reimpl::original<void(*)(void*)>(0x140498f30)(*queues->Buildings); Button_Sound_ACV(); }
                if (queues->Unit_Count>0) { reimpl::original<void(*)(void*)>(0x140498f30)(*queues->Units); Button_Sound_ACV(); }
            }
        }
    } else if ((*engine::modes::Manager_Field<void*,0x38>()) && Mode_Tactical_ACV((*engine::modes::Manager_Field<void*,0x38>()))==1) {
        if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            auto* player=static_cast<Build_Player_ACV*>(Current_Pointer(::players::Primary_Field<void>()));
            if (player && player->Queues) { reimpl::original<void(*)(void*)>(0x140497410)(player->Queues); Button_Sound_ACV(); }
        }
        if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            auto* objects=reinterpret_cast<Tech_List_ACV*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Mode_ACV*,0x38>())->Objects),player));
            if (objects) for (std::int32_t index=0;index<objects->Count;++index) {
                void* reference=reimpl::original<void*(*)(void*,std::int32_t)>(0x140067d10)(objects,index);
                if (!reference) continue;
                auto* object=reinterpret_cast<Input_Object_ACV*>(static_cast<std::uint8_t*>(reference)-offsetof(Input_Object_ACV,Reference));
                if (!object || object->Tech_Owner==0xff) continue;
                // signature from call site 0x140062f46: RCX object, EDX=0x46, RAX behavior pointer.
                void* tech=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,0x46);
                if (tech) for (std::int32_t ability=1;ability<0x4d;++ability) {
                    if (!Slot_Value_Nonpositive(tech,ability)) { Set_Ability_Recharge_Countdown_Frames(tech,ability,1); Button_Sound_ACV(); }
                }
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x140061fe0, Handle_Key_Down_ACV);

std::intptr_t Main_Window_Procedure_ACV(void* window, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) {
    if ((message>=WM_KEYFIRST && message<=WM_KEYLAST) || (message>=WM_MOUSEFIRST && message<=WM_MOUSELAST) ||
        message==WM_INPUT || message==WM_ACTIVATE || message==WM_CAPTURECHANGED || message==WM_KILLFOCUS ||
        message==WM_SETFOCUS || message==WM_COMMAND || message==WM_CLOSE)
        ++engine::graphics::frames::input_revision;
    if(message==WM_NULL)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::NullBeforeIME);
    if(message==WM_CLOSE)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::CloseBeforeIME);
    if(message==WM_KEYDOWN&&wparam==VK_ESCAPE)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeBeforeIME);
    if (engine::ime::Process_Shared(window,message,wparam,lparam)) return 1;
    if(message==WM_NULL)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::NullAfterIME);
    if(message==WM_CLOSE)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::CloseAfterIME);
    if(message==WM_KEYDOWN&&wparam==VK_ESCAPE)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeAfterIME);
    auto hwnd=static_cast<HWND>(window);
    LRESULT lifecycle_result=0;
    if(engine::application::Handle_Window_Lifecycle(engine::application::Current(),hwnd,message,wparam,lparam,engine::application::Production_Window_Lifecycle(),lifecycle_result)){
        if(message==WM_CLOSE)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::CloseLifecycleHandled);
        return lifecycle_result;
    }
    if (engine::ui::Handle_Update_Click(hwnd, message, lparam)) return 1;
    if(engine::ui::enhancements::Is_Open() && engine::ui::enhancements::Handle_Input(hwnd,message,wparam,lparam)) return 1;
    const auto packed=static_cast<std::uint32_t>(lparam);
    const auto low=static_cast<std::int16_t>(packed);
    const auto high=static_cast<std::int16_t>(packed>>16);
    auto default_message=[&] { return engine::application::Default_Window_Message(hwnd,message,wparam,lparam); };
    auto key_down=[&] {
        if ((packed & 0x40000000) && !engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())) return std::intptr_t{1};
        if (!engine::application::Current().Input_Enabled) {
            if(wparam==VK_ESCAPE)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::EscapeInputDisabled);
            return std::intptr_t{1};
        }
        Handle_Key_Down_ACV(static_cast<std::int32_t>(wparam),packed);
        return std::intptr_t{1};
    };
    auto cinematic_input=[] { return engine::ui::Cinematic_Input_Flag(engine::ui::Modal_State()); };
    switch (message) {
    case WM_QUERYENDSESSION:
        if (lparam==1) return 1;
        [[fallthrough]];
    case WM_SYSKEYDOWN:
        if (!engine::application::Current().Active) return 0;
        if (reimpl::original<bool(*)()>(0x14020e290)() && (wparam==0x73 || wparam==9)) return 0;
        return key_down();
    case WM_ENDSESSION:
        if (lparam==1) { engine::application::Current().Quit=1; return 0; }
        if (!engine::application::Current().Active) return 0;
        if (reimpl::original<bool(*)()>(0x14020e290)() && (wparam==0x73 || wparam==9)) return 0;
        return key_down();
    case WM_KEYDOWN: return key_down();
    case WM_ACTIVATEAPP:
        if (!wparam && !engine::application::Current().Never_Pause_In_Background) {
            engine::application::Current().Active=0;
            engine::application::Current().Reload_Request_Ticks=0;
            if (!engine::application::Current().Focus_Paused) {
                audio::Pause_For_Focus(audio::Primary_Audio_Field<void,0x0>());
                Increment_Enabled_Counter_RV(audio::Primary_Sound_Manager_Field<void,0x0>());
                reimpl::original<void(*)(void*)>(0x1402d2830)(audio::Music_Field<void,0x0>());
                Increment_Enabled_Counter_RV(audio::Speech_Field<void,0x0>());
                audio::Pause_Conversation(audio::Speech_Conversation_Field<void,0x10>());
                audio::Pause_Conversation(audio::SFX_Conversation_Field<void,0x10>());
                Increment_Enabled_Counter_RV(static_cast<void*>(&audio::Weather_Audio()));
                Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),1);
                engine::application::Current().Focus_Paused=1;
            }
        } else {
            engine::application::Current().Active=1;
            if (engine::application::Current().Focus_Paused==1) {
                audio::Resume_From_Focus(audio::Primary_Audio_Field<void,0x0>());
                Decrement_Count_Clamped(audio::Primary_Sound_Manager_Field<void,0x0>());
                Decrement_Count_Clamped(audio::Music_Field<void,0x0>());
                Decrement_Count_Clamped(audio::Speech_Field<void,0x0>());
                audio::Resume_Conversation(audio::Speech_Conversation_Field<void,0x10>());
                audio::Resume_Conversation(audio::SFX_Conversation_Field<void,0x10>());
                Decrement_Count_Clamped(static_cast<void*>(&audio::Weather_Audio()));
                Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),0);
                engine::application::Current().Focus_Paused=0;
            }
            if (engine::application::Current().Input_Enabled && (!(*engine::modes::Manager_Field<void*,0x38>()) || !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())))
                engine::application::Current().Reload_Request_Ticks=Time_ACV()-engine::timing::Clock_Origin();
        }
        engine::application::Reset_Selection_Activity();
        engine::application::Stamp_Demo_Activity(engine::application::Demo_Field<void,0x0>());
        return 0;
    case WM_KEYUP:
        if (static_cast<Console_Input_ACV*>(engine::console::Get())->Capturing || !engine::application::Current().Input_Enabled || engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())==1) return 1;
        // 0x14044b3f0 ignores EDX/R8, including the integer lparam at 0x14006108a.
        if (!cinematic_input() && !Begin_Or_Cycle_Cinematic_AAZ(engine::camera::Motion_Field<void,0x0>(),static_cast<std::int32_t>(wparam)) && !Clear_UI_Modifier_NM(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(wparam)))
            Handle_Key_Release_SP(engine::ui::HUD_Field<void,0x0>(),static_cast<std::int32_t>(wparam));
        return 0;
    case WM_CHAR: {
        if (!engine::application::Current().Input_Enabled) return 1;
        float point[2]={0.0f,0.0f};
        Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),0xc,static_cast<std::int32_t>(wparam),point,0);
        return 0;
    }
    case WM_COMMAND: return default_message();
    case WM_SYSCOMMAND:
        if (leaf::Code_F100_Or_F170_Enabled_Entry(wparam)) return 1;
        return default_message();
    case WM_SIZING: {
        const auto* rect=reinterpret_cast<const RECT*>(lparam);
        (*reimpl::at<BOOL(WINAPI*)(HWND,HWND,int,int,int,int,UINT)>(reimpl::Import::USER32_SetWindowPos))(hwnd,nullptr,0,0,static_cast<std::int32_t>(static_cast<std::uint32_t>(rect->right)-static_cast<std::uint32_t>(rect->left)),static_cast<std::int32_t>(static_cast<std::uint32_t>(rect->bottom)-static_cast<std::uint32_t>(rect->top)),2);
        Refresh_Tactical_Viewport_ZN(engine::ui::Command_Bar_At<void,0x140b27f60>(),0); return 0;
    }
    case WM_ENTERSIZEMOVE: Enter_Sampling_Counter_SB(); return 0;
    case WM_EXITSIZEMOVE:
        Leave_Render_Counter_Forward_ACP();
        Refresh_Tactical_Viewport_ZN(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
        Refresh_Cursor_PS(engine::input::Get_Cursor_Manager()); return 0;
    case WM_MOUSEMOVE: {
        if (!engine::application::Current().Active) return 0;
        engine::application::Refresh_Demo_Activity(engine::application::Demo_Field<void,0x0>());
        float point[2]={static_cast<float>(low),static_cast<float>(high)};
        if (cinematic_input() || Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),0xb,point)) return 0;
        if (!*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()) {
            float copy[2]={point[0],point[1]}; Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),7,copy);
        } else {
            (*engine::ui::Command_Bar_At<float,0x140b2a08c>())=point[0]; (*engine::ui::Command_Bar_At<float,0x140b2a090>())=point[1];
            if (Global_ACV<std::uint8_t>(0x140a61eb9)) reimpl::original<void(*)(void*)>(0x1402e7430)(engine::ui::Command_Bar_At<void,0x140b27f60>());
        }
        return 0;
    }
    case WM_MOUSEWHEEL: {
        if (!engine::application::Current().Input_Enabled) return 1;
        const auto delta=static_cast<std::int16_t>(wparam>>16);
        const std::int32_t event=delta<0 ? 10 : 9;
        const auto steps=static_cast<std::int16_t>(delta<0 ? -(delta/120) : delta/120);
        float point[2]={static_cast<float>(delta),static_cast<float>(delta)};
        if (engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())==1) {
            float zero[2]={0.0f,0.0f};
            if (static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),event,static_cast<std::int32_t>(wparam),zero,0))==1) return 0;
        }
        if (cinematic_input() || Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),0xc,point)) return 0;
        float copy[2]={point[0],point[1]};
        Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),event,copy,0,static_cast<std::uint32_t>(static_cast<std::int32_t>(steps))); return 0;
    }
    case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_RBUTTONDBLCLK:
    case WM_MBUTTONDOWN: case WM_MBUTTONUP: case WM_MBUTTONDBLCLK: break;
    default: return default_message();
    }
    if (!engine::application::Current().Input_Enabled) return 1;
    std::uint32_t coordinates=packed;
    if (message==WM_LBUTTONDOWN || message==WM_RBUTTONDOWN || message==WM_MBUTTONDOWN)
        (*reimpl::at<HWND(WINAPI*)(HWND)>(reimpl::Import::USER32_SetCapture))(hwnd);
    else if (message==WM_LBUTTONUP || message==WM_RBUTTONUP || message==WM_MBUTTONUP)
        (*reimpl::at<BOOL(WINAPI*)()>(reimpl::Import::USER32_ReleaseCapture))();
    const std::int32_t camera_event=message==WM_LBUTTONDOWN ? 2 : message==WM_LBUTTONDBLCLK ? 4 : message==WM_RBUTTONDOWN ? 5 : message==WM_RBUTTONDBLCLK ? 7 : message==WM_MBUTTONDOWN ? 8 : 10;
    if (message!=WM_LBUTTONUP && message!=WM_RBUTTONUP && message!=WM_MBUTTONUP) {
        if (cinematic_input() || Process_Camera_Input_PU(engine::camera::Motion_Field<void,0x0>(),camera_event,nullptr)) return 0;
    }
    float original_point[2]={static_cast<float>(static_cast<std::int16_t>(coordinates)),static_cast<float>(static_cast<std::int16_t>(coordinates>>16))};
    float normalized[2];
    reimpl::original<float*(*)(float*,const std::uint32_t*)>(0x14026cb30)(normalized,&coordinates);
    const std::uint32_t event=message==WM_LBUTTONDOWN ? 0 : message==WM_LBUTTONUP ? 1 : message==WM_LBUTTONDBLCLK ? 6 : message==WM_RBUTTONDOWN ? 2 : message==WM_RBUTTONUP ? 3 : message==WM_RBUTTONDBLCLK ? 7 : message==WM_MBUTTONDOWN ? 4 : message==WM_MBUTTONUP ? 5 : 8;
    std::uint8_t handled=static_cast<std::uint8_t>(Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(),event,0,normalized,0));
    if(auto* trace=engine::application::barrage_move_trace)trace->gui=handled;
    if (message==WM_LBUTTONDOWN) {
        const bool dismissed=Dismiss_Nonchat_Dialog_VZ();
        if (!dismissed && handled) return 0;
        float point[2]={original_point[0],original_point[1]};
        if (Dispatch_Notification_Click_ACV(engine::ui::Notifications(engine::ui::Notification_Kind::Status),0,point)) return 0;
        point[0]=original_point[0]; point[1]=original_point[1];
        if (Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,point)) return 0;
        point[0]=original_point[0]; point[1]=original_point[1];
        Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),0,point,0,0); return 0;
    }
    if (message==WM_LBUTTONUP) {
        if (!handled) {
            Dismiss_Nonchat_Dialog_VZ();
            if (!*engine::ui::HUD_Field<std::uint8_t,0xfc>() && !*engine::ui::HUD_Field<std::uint8_t,0xef>()) {
                float point[2]={original_point[0],original_point[1]};
                handled=Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),1,point);
            }
            if (!handled) CommandBar_Set_Selection_OT(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0);
        } else if (Global_ACV<std::uint8_t>(0x140a61eb9)) Click_Mouse_Widget_YD(engine::ui::Command_Bar_At<void,0x140b27f60>());
        else if (Global_ACV<std::uint8_t>(0x140a62320)) Click_Selected_Mouse_Widget_YB(engine::ui::Command_Bar_At<void,0x140b27f60>());
        if (!*engine::ui::Modal_Field<std::uint8_t,0x81>()) {
            float point[2]={static_cast<float>(static_cast<std::int16_t>(coordinates)),static_cast<float>(static_cast<std::int16_t>(coordinates>>16))};
            Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),1,point,handled,0);
        }
        return 0;
    }
    if (handled) return 0;
    Dismiss_Nonchat_Dialog_VZ();
    float point[2]={static_cast<float>(static_cast<std::int16_t>(coordinates)),static_cast<float>(static_cast<std::int16_t>(coordinates>>16))};
    if (message==WM_RBUTTONUP) {
        if (!*engine::ui::HUD_Field<std::uint8_t,0xef>() && !*engine::ui::HUD_Field<std::uint8_t,0xfc>() && Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),3,point)) return 0;
        CommandBar_Set_Selection_OT(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0);
    } else if (message!=WM_MBUTTONDOWN && message!=WM_MBUTTONUP) {
        const std::int32_t mouse_event=message==WM_LBUTTONDBLCLK ? 4 : message==WM_RBUTTONDOWN ? 2 : message==WM_RBUTTONDBLCLK ? 5 : 6;
        if (Handle_Mouse_Event_AAA(engine::ui::Command_Bar_At<void,0x140b27f60>(),mouse_event,point)) return 0;
    }
    point[0]=static_cast<float>(static_cast<std::int16_t>(coordinates)); point[1]=static_cast<float>(static_cast<std::int16_t>(coordinates>>16));
    Handle_Mouse_Command_ABC(engine::ui::HUD_Field<void,0x0>(),event,point,0,0);
    return 0;
}
REIMPL_REPLACE(0x140060c60, Main_Window_Procedure_ACV);
}
