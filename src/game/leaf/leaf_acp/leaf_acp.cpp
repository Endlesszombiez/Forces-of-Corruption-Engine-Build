#include "game/application/background_window.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/leaf/leaf_fb/leaf_api_fb.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/video_options.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/window_state.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/scene_frame.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/scene_render_settings.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/multisample_quality.hpp"
// Closure group ACP. Original method names are unknown where descriptive names are used.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_acp/leaf_api_acp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define ACP_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct Vec3_ACP { float X, Y, Z; };
ACP_FIELD(Vec3_ACP, X, 0); ACP_FIELD(Vec3_ACP, Y, 4); ACP_FIELD(Vec3_ACP, Z, 8);
struct Box_ACP { Vec3_ACP Center, Extent; };
ACP_FIELD(Box_ACP, Center, 0); ACP_FIELD(Box_ACP, Extent, 0xc);
static_assert(sizeof(Box_ACP) == 0x18);
// alCamera: 140140100 writes through +304; 140140780 also uses both frusta.
// Each original stack camera has 0x310 bytes available.
struct Camera_ACP {
    float Matrix[3][4];
    float Near, Far;
    std::uint8_t Rest[0x4c];
    float Inverse[12]; float Projection[16];
    std::uint8_t Frustum[0x108];
    std::uint8_t Tail[0x114];
};
ACP_FIELD(Camera_ACP, Matrix, 0); ACP_FIELD(Camera_ACP, Near, 0x30);
ACP_FIELD(Camera_ACP, Far, 0x34); ACP_FIELD(Camera_ACP, Inverse, 0x84);
ACP_FIELD(Camera_ACP, Projection, 0xb4); ACP_FIELD(Camera_ACP, Frustum, 0xf4);
static_assert(sizeof(Camera_ACP) == 0x310);
struct Light_Context_ACP {
    std::uint8_t Pad00[0x70]; Vec3_ACP Direction;
    std::uint8_t Pad7c[0x18]; float Irradiance[27];
};
ACP_FIELD(Light_Context_ACP, Direction, 0x70); ACP_FIELD(Light_Context_ACP, Irradiance, 0x94);
// RTTI alScene / alSimpleScene (14081bbf0 / 14081dd10), fields used by
// 140199b80 and 1401b2ae0. Color and depth-range settings precede terrain.
struct Scene_ACP {
    void** Vtable; std::uint8_t Pad08[0x198]; Camera_ACP* Camera;
    float Uniform; std::uint8_t Pad1ac[0x38]; float Scene_Color[3];
    float Range_First, Range_Second; float Render_Color[3]; std::uint8_t Enabled;
    std::uint8_t Pad205[3]; void* Terrain; std::uint32_t Defaults[4];
    std::uint8_t Pad220[0x48]; std::uint8_t Debug_Camera, Fit_Camera, Submit;
    std::uint8_t Pad26b[5]; void* Partition; std::uint8_t Pad278[8]; Light_Context_ACP* Light;
};
ACP_FIELD(Scene_ACP, Vtable, 0); ACP_FIELD(Scene_ACP, Camera, 0x1a0);
ACP_FIELD(Scene_ACP, Uniform, 0x1a8); ACP_FIELD(Scene_ACP, Scene_Color, 0x1e4);
ACP_FIELD(Scene_ACP, Range_First, 0x1f0); ACP_FIELD(Scene_ACP, Range_Second, 0x1f4);
ACP_FIELD(Scene_ACP, Render_Color, 0x1f8); ACP_FIELD(Scene_ACP, Enabled, 0x204);
ACP_FIELD(Scene_ACP, Terrain, 0x208); ACP_FIELD(Scene_ACP, Defaults, 0x210);
ACP_FIELD(Scene_ACP, Debug_Camera, 0x268); ACP_FIELD(Scene_ACP, Fit_Camera, 0x269);
ACP_FIELD(Scene_ACP, Submit, 0x26a); ACP_FIELD(Scene_ACP, Partition, 0x270); ACP_FIELD(Scene_ACP, Light, 0x280);
// alRenderTaskState, constructed by 140148db0. Keep all storage written by
// that constructor, including its twelve 0x48-byte lists at +6c2e8.
struct Render_Defaults_ACP { std::uint16_t Flags, Unwritten; std::uint32_t Values[3]; };
ACP_FIELD(Render_Defaults_ACP, Flags, 0); ACP_FIELD(Render_Defaults_ACP, Unwritten, 2);
ACP_FIELD(Render_Defaults_ACP, Values, 4); static_assert(sizeof(Render_Defaults_ACP) == 16);
struct Render_Context_ACP {
    Camera_ACP* Camera; void* Target; std::uint8_t Pad10[0xc]; std::uint32_t Flags;
    std::uint32_t Defaults[4]; void* Tasks[16]; std::int32_t Task_Count;
    std::uint8_t PadB4[0x250 - 0xb4];
    // Irradiance stack; Render_Hierarchy_Model_ACQ and Construct_Mesh_Render_Task_MC
    // read entry [Depth] at +248 (entry 0 overlaps the +248 counter and 4 unwritten bytes).
    const float* Irradiance[16]; std::int32_t Irradiance_Depth;
    std::uint8_t Remaining[0x6c648 - 0x2d4];
};
ACP_FIELD(Render_Context_ACP, Camera, 0); ACP_FIELD(Render_Context_ACP, Flags, 0x1c);
ACP_FIELD(Render_Context_ACP, Defaults, 0x20); ACP_FIELD(Render_Context_ACP, Tasks, 0x30);
ACP_FIELD(Render_Context_ACP, Task_Count, 0xb0);
ACP_FIELD(Render_Context_ACP, Irradiance, 0x250); ACP_FIELD(Render_Context_ACP, Irradiance_Depth, 0x2d0);
static_assert(sizeof(Render_Context_ACP) == 0x6c648);
struct Cursor_ACP { std::uint8_t Pad[0x10a8]; std::int32_t Index; };
ACP_FIELD(Cursor_ACP, Index, 0x10a8);
using Resolution_ACP=engine::ui::Video_Resolution;
ACP_FIELD(Resolution_ACP, Width, 0); ACP_FIELD(Resolution_ACP, Height, 4); ACP_FIELD(Resolution_ACP, Refresh, 8);
static_assert(sizeof(Resolution_ACP) == 12);
struct Video_Event_ACP { std::uint32_t Kind, Padding; game_stl::String Name; };
ACP_FIELD(Video_Event_ACP, Kind, 0); ACP_FIELD(Video_Event_ACP, Name, 8);
// MovingVsMovingCollisionDiagnosticsNodeClass: state record at +8.
struct Collision_State_ACP {
    std::uint8_t Pad00[0x78]; std::int32_t State, Master, Slave; float Master_Speed, Slave_Speed;
    std::uint8_t Pad8c[0x28]; std::uint32_t Retry_Frame, Failures;
};
ACP_FIELD(Collision_State_ACP, State, 0x78); ACP_FIELD(Collision_State_ACP, Master, 0x7c);
ACP_FIELD(Collision_State_ACP, Slave, 0x80); ACP_FIELD(Collision_State_ACP, Master_Speed, 0x84);
ACP_FIELD(Collision_State_ACP, Slave_Speed, 0x88); ACP_FIELD(Collision_State_ACP, Retry_Frame, 0xb4);
ACP_FIELD(Collision_State_ACP, Failures, 0xb8);
struct Collision_Diagnostics_ACP { void* Vtable; Collision_State_ACP* Data; };
ACP_FIELD(Collision_Diagnostics_ACP, Data, 8);
#undef ACP_FIELD

void* Cursor_Manager_ACP() { return engine::input::Get_Cursor_Manager(); }
void Save_Profile_ACP() { (&player_profile::Global())->PlayerProfileClass::Save(); }
void Set_Dialog_Enabled_ACP(std::uint8_t enabled) {
    engine::ui::Set_Dialog_Enabled(
        engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Video_Options().Id, enabled);
}
void Close_Video_Dialog_ACP() { engine::ui::Close_Video_Options(); }
void Set_Screen_Size_ACP(std::int32_t width, std::int32_t height) {
    leaf::Set_Display_Dimensions_AR(engine::ui::Command_Bar_At<void,0x140b27f60>(), width, height);
}
// Inlined constant string construction, preserving the original heap capacity
// (31); source bytes and lengths were checked at the original RIP targets.
void Constant_String_ACP(game_stl::String& text, std::uintptr_t source, std::uint64_t length, bool heap) {
    text.Size = length; text.Capacity = heap ? 31 : 15;
    char* data = text.Buffer;
    if (heap) { text.Pointer = static_cast<char*>(game_stl::Game_New(32)); data = text.Pointer; }
    std::memcpy(data, (engine::ui::Video_Options_Text(source)?engine::ui::Video_Options_Text(source):reimpl::at<const char>(source)), static_cast<std::size_t>(length));
    data[length] = 0;
}
std::uint8_t Checked_Control_ACP(std::uintptr_t source, std::uint64_t length, bool heap = true) {
    game_stl::String key; Constant_String_ACP(key, source, length, heap);
    const auto result = engine::ui::Named_Checkbox_State(
        engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Video_Options().Id, reinterpret_cast<const std::string*>(&key));
    game_stl::Tidy(&key); return result;
}
float Slider_Control_ACP(std::uintptr_t source, std::uint64_t length) {
    game_stl::String key; Constant_String_ACP(key, source, length, true);
    const float result = leaf::Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),
        engine::ui::Video_Options().Id, reinterpret_cast<const std::string*>(&key));
    game_stl::Tidy(&key); return result;
}
std::int32_t Truncate_ACP(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
const Resolution_ACP* Selected_Resolution_ACP() {
    const auto& options = engine::ui::Video_Options();
    const std::string name(engine::ui::Video_Options_Text(0x140818bf0));
    const auto* list = engine::ui::Borrow_Named_Control_As<engine::ui::Listbox>(
        engine::ui::Primary_GUI_Field<void,0>(), options.Id, &name);
    // A list rebuild can clear selection. Validate the row before reading
    // its ID, then validate that ID against the independent display modes.
    if (!list || !list->Flagc8 || !list->SelectedEnabled || list->Selected < 0 ||
        list->Selected >= list->Count || !list->Rows.First ||
        static_cast<std::uint64_t>(list->Selected) >= list->Rows.size()) return nullptr;
    const auto* row = list->Rows.First[list->Selected];
    if (!row || !options.Resolutions || row->Id < 0 || row->Id >= options.Resolution_Count) return nullptr;
    return &options.Resolutions[row->Id];
}
void Refresh_Video_Controls_ACP() {
    leaf::Refresh_Dialog_Localization_WI(engine::ui::Primary_GUI_Field<void,0>());
    leaf::Update_Video_Option_Controls_TF();
}
void Print_Diagnostic_ACP(const game_stl::String& line) {
    leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(), &line);
}
}

namespace leaf {
// Pure tail forwards: signatures checked against 196a70, 196b20 and 1774b0.
std::uintptr_t Set_Render_Color_Forward_ACP(const float* color) {
 return engine::graphics::Set_Scene_Fog_Color(color);
}
std::int32_t Set_Render_Range_Forward_ACP(float first, float second) {
 return engine::graphics::Set_Scene_Fog_Range(first,second);
}
std::uint32_t Leave_Render_Counter_Forward_ACP() { return engine::graphics::Leave_Display_Timer_And_Resize(); }
REIMPL_REPLACE(0x14013ef60, leaf::Leave_Render_Counter_Forward_ACP);

void alScene_Apply_Render_Settings_ACP(void* self) {
 engine::graphics::Apply_Scene_Render_Settings(self);
}
}

namespace leaf {
// UI portion of original 14012a8fb..14012ab39;device transition stays in Apply.
void Open_Video_Confirmation_ACP() {
    Set_Dialog_Enabled_ACP(0);
    engine::ui::Video_Options().Confirm_Start = *engine::simulation::Synchronizer_Field<float,0xb09c>();
    engine::ui::Video_Options().Confirm_Pending = 1;
    game_stl::WString no, empty, yes, message;
    auto construct = [](game_stl::WString& text, std::uintptr_t address, std::uint64_t length) {
        text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
        Assign_Wide_Text_TC(&text, engine::ui::Video_Confirmation_Text(address), length);
    };
    construct(no, 0x140803080, 14); construct(empty, 0x1407ff7e8, 0);
    construct(yes, 0x1408030a0, 15); construct(message, 0x140818cd0, 36);
    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(&leaf::Set_Dialog_Mode_Flags_LK),
        &message, &yes, &empty, &no, nullptr, nullptr, nullptr, nullptr, 0);
    game_stl::Tidy(&message); game_stl::Tidy(&yes); game_stl::Tidy(&empty); game_stl::Tidy(&no);
    Set_Revert_Countdown_WG(20.0f); // 1408007e8
}

void Apply_Video_Options_ACP() {
    const auto previous_cursor = static_cast<Cursor_ACP*>(Cursor_Manager_ACP())->Index;
    Select_Cursor_PO(Cursor_Manager_ACP(), 1, 1);
    game_stl::String widescreen; Constant_String_ACP(widescreen, 0x140818b98, 14, false);
    const auto wide = engine::ui::Named_Checkbox_State(
        engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Video_Options().Id, reinterpret_cast<const std::string*>(&widescreen));
    Set_Widescreen_Aspect_SX(wide, 0.0f); game_stl::Tidy(&widescreen);
    const auto hardware = Checked_Control_ACP(0x140818b80, 18);
    leaf::Update_Cursor_Visibility_FB(Cursor_Manager_ACP(), hardware);
    *player_profile::Field<std::uint8_t>(&PlayerProfileClass::HardwareCursor) = hardware;
    const auto windowed = Checked_Control_ACP(0x140818b50, 17);
    *player_profile::Field<std::uint8_t>(&PlayerProfileClass::Windowed) = windowed;
    if (windowed != engine::ui::Video_Options().Initial_Windowed) {
        engine::ui::Video_Options().Initial_Windowed = windowed;
        engine::application::Current().Windowed = windowed;
        // Original facade compares Toggle_Display_Mode_ZP()==0;this caller discards the bool.
        (void)leaf::Toggle_Display_Mode_ZP();
        Refresh_Cursor_PS(Cursor_Manager_ACP());
        Refresh_Video_Controls_ACP();
    }
    const auto old_width = *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth);
    const auto old_height = *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight);
    const auto old_mode = *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenRefresh);
    if (engine::ui::Video_Options().Detail_Dirty) {
        const auto detail = Truncate_ACP(Slider_Control_ACP(0x140818bc0, 23) * 3.0f + 0.5f); // 1408007d8/c0
        Reset_Index_Block_1ac(static_cast<void*>(&player_profile::Global()));
        *player_profile::Field<std::int32_t>(&PlayerProfileClass::GraphicsDetail) = detail;
        Save_Profile_ACP();
        Apply_Graphics_Detail_WB(); // 25d8e0 ignores ecx = 0.
        ::tiny::Set_Dword_Field<0x1f0>(engine::modes::Manager_Field<void,0x0>(), 2);
    }
    const float antialias = Slider_Control_ACP(0x140818ba8, 21);
    const auto levels = static_cast<std::int32_t>(static_cast<std::uint32_t>(engine::graphics::Multisample_Quality_Levels()) - 1u);
    const auto selected = Truncate_ACP(static_cast<float>(levels) * antialias + 0.5f);
    bool reset = selected != *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenAA);
    if (reset) {
        engine::graphics::Set_Multisample_Quality(selected);
        *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenAA) = selected;
        Save_Profile_ACP();
    }
    const auto vsync = Checked_Control_ACP(0x140818b68, 17);
    if (vsync != *player_profile::Field<std::uint8_t>(&PlayerProfileClass::VsyncEnabled)) {
        engine::graphics::Set_Vsync_Enabled(vsync);
        *player_profile::Field<std::uint8_t>(&PlayerProfileClass::VsyncEnabled) = vsync;
        Save_Profile_ACP(); reset = true;
    }
    const auto* resolution = Selected_Resolution_ACP();
    bool changed = false;
    if (engine::ui::Video_Options().Initial_Windowed && resolution) {
        RECT requested{0, 0, resolution->Width, resolution->Height}; RECT current;
        (*reimpl::at<BOOL (WINAPI *)(HWND, LPRECT)>(reimpl::Import::USER32_GetWindowRect))(engine::application::Current().Window, &current);
        (*reimpl::at<BOOL (WINAPI *)(LPRECT, DWORD, BOOL)>(reimpl::Import::USER32_AdjustWindowRect))(&requested, 0xcf0000, FALSE);
        const LONG width = requested.right - requested.left, height = requested.bottom - requested.top;
        if (reset || width != current.right - current.left || height != current.bottom - current.top) {
            (*reimpl::at<BOOL (WINAPI *)(HWND, int, int, int, int, BOOL)>(reimpl::Import::USER32_MoveWindow))(
                engine::application::Current().Window, 0, 0, width, height, TRUE);
            (*reimpl::at<BOOL (WINAPI *)(HWND, int)>(reimpl::Import::USER32_ShowWindow))(engine::application::Current().Window, engine::application::Background_Show_Window_Command(5));
            *player_profile::Field<std::int32_t>(&PlayerProfileClass::WindowWidth) = resolution->Width;
            *player_profile::Field<std::int32_t>(&PlayerProfileClass::WindowHeight) = resolution->Height;
            *player_profile::Field<std::uint8_t>(&PlayerProfileClass::Maximized) = 0;
            Save_Profile_ACP(); Set_Screen_Size_ACP(resolution->Width, resolution->Height);
            Leave_Render_Counter_Forward_ACP(); Refresh_Video_Controls_ACP();
        }
    } else if (!engine::ui::Video_Options().Initial_Windowed) {
        if (reset || (resolution && (old_width != resolution->Width || old_height != resolution->Height || old_mode != resolution->Refresh))) {
            if (resolution) {
                engine::ui::Video_Options().Previous_Width = old_width;
                engine::ui::Video_Options().Previous_Height = old_height;
                engine::ui::Video_Options().Previous_Refresh = old_mode;
                Set_Display_Mode_Forward_ZS(resolution->Width, resolution->Height, resolution->Refresh);
                *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth) = resolution->Width;
                *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight) = resolution->Height;
                *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenRefresh) = resolution->Refresh;
                Save_Profile_ACP(); Set_Screen_Size_ACP(resolution->Width, resolution->Height);
                changed = true;
            } else Set_Display_Mode_Forward_ZS(old_width, old_height, old_mode);
            Refresh_Video_Controls_ACP();
        }
    }
    Refresh_Cursor_PS(Cursor_Manager_ACP());
    if (changed) Open_Video_Confirmation_ACP();
    Set_Advanced_Options_Dirty_CW(0);
    Select_Cursor_PO(Cursor_Manager_ACP(), previous_cursor, 1);
    // rule 15: all return paths leave only residual rax.
}
REIMPL_REPLACE(0x14012a150, leaf::Apply_Video_Options_ACP);

void Handle_Video_Options_Event_ACP(void* event) {
    auto* input = static_cast<Video_Event_ACP*>(event);
    auto active = [] { return Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Video_Options().Id); };
    if (active()) Set_Dialog_Enabled_ACP(1);
    bool revert = false;
    if (engine::ui::Video_Options().Confirm_Pending) {
        Set_Revert_Countdown_WG(20.0f - (*engine::simulation::Synchronizer_Field<float,0xb09c>() - engine::ui::Video_Options().Confirm_Start));
        if (engine::ui::Video_Options().Confirm_Pending &&
            *engine::simulation::Synchronizer_Field<float,0xb09c>() - engine::ui::Video_Options().Confirm_Start > 20.0f) {
            Cancel_Deferred_Entry_QX(); revert = true;
        }
    }
    if (revert || engine::ui::Video_Options().Revert_Requested) {
        engine::ui::Video_Options().Revert_Requested = 0;
        Set_Display_Mode_Forward_ZS(engine::ui::Video_Options().Previous_Width, engine::ui::Video_Options().Previous_Height, engine::ui::Video_Options().Previous_Refresh);
        Refresh_Video_Controls_ACP(); Refresh_Cursor_PS(Cursor_Manager_ACP());
        *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth) = engine::ui::Video_Options().Previous_Width;
        *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight) = engine::ui::Video_Options().Previous_Height;
        *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenRefresh) = engine::ui::Video_Options().Previous_Refresh;
        engine::ui::Video_Options().Confirm_Pending = 0;
        Save_Profile_ACP(); Set_Screen_Size_ACP(engine::ui::Video_Options().Previous_Width, engine::ui::Video_Options().Previous_Height);
        const auto index = Closest_Int_Triple_LH(engine::ui::Video_Options().Previous_Width,
            engine::ui::Video_Options().Previous_Height, engine::ui::Video_Options().Previous_Refresh);
        game_stl::String key; Constant_String_ACP(key, 0x140818bf0, 19, true);
        engine::ui::Select_Named_Listbox_Id(
            engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Video_Options().Id, reinterpret_cast<const std::string*>(&key), static_cast<std::int32_t>(index));
        game_stl::Tidy(&key);
    }
    if (engine::ui::Video_Options().Close_After_Confirm && active()) {
        Close_Video_Dialog_ACP(); Initialize_Options_Dialog_VB(); engine::ui::Video_Options().Close_After_Confirm = 0;
    }
    if (!active()) return;
    auto matches = [&](const char* text, std::size_t length) {
        return input->Name.Size == length && std::memcmp(input->Name.c_str(), text, length) == 0;
    };
    auto dirty = [] { Set_Advanced_Options_Dirty_CW(1); };
    // Table at 140127b10: 0 -> close; 1 -> buttons; 3 -> checks;
    // 4/5 -> sliders; 11 -> list; all other entries return.
    switch (input->Kind) {
    case 0: Close_Video_Dialog_ACP(); Initialize_Options_Dialog_VB(); return;
    case 1:
        if (matches("IDC_ADVANCED", 12)) {
            Close_Video_Dialog_ACP(); Open_Advanced_Video_Dialog_VY(); return;
        }
        if (matches(engine::ui::Video_Options_Text(0x140804568), 15)) {
            std::uint32_t detail; std::uint8_t settings[0x30];
            Detect_Graphics_Settings_YL(&detail, settings);
            Populate_Video_Options_TM(static_cast<std::int32_t>(detail), settings, 1);
            engine::ui::Video_Options().Detail_Dirty = 1; dirty(); return;
        }
        if (matches("IDC_CANCEL", 10)) {
            Set_Gamma_And_Save_Profile(engine::ui::Video_Options().Saved_Gamma);
            Close_Video_Dialog_ACP(); Initialize_Options_Dialog_VB(); return;
        }
        if (matches("IDC_OK", 6)) {
            Apply_Video_Options_ACP();
            if (engine::ui::Video_Options().Confirm_Pending) engine::ui::Video_Options().Close_After_Confirm = 1;
            else { Close_Video_Dialog_ACP(); Initialize_Options_Dialog_VB(); }
            return;
        }
        if (matches("IDC_APPLY", 9)) {
            engine::ui::Video_Options().Saved_Gamma = player_profile::Gamma();
            Apply_Video_Options_ACP();
        }
        return;
    case 3:
        if (matches("IDC_VSYNC_ENABLED", 17) || matches("IDC_WINDOWED_MODE", 17) ||
            matches("IDC_HARDWARE_MOUSE", 18) || matches("IDC_WIDESCREEN", 14)) dirty();
        return;
    case 4:
        if (matches("IDC_GAMMA_SLIDER", 16)) { Apply_Gamma_Slider_CW(); return; }
        if (matches(engine::ui::Video_Options_Text(0x140818bc0), 23)) {
            engine::ui::Video_Options().Detail_Dirty = 1; dirty();
        } else if (matches(engine::ui::Video_Options_Text(0x140818ba8), 21)) dirty();
        return;
    case 5:
        if (matches(engine::ui::Video_Options_Text(0x140818bc0), 23)) {
            engine::ui::Video_Options().Detail_Dirty = 1; dirty();
        }
        return;
    case 11:
        if (matches(engine::ui::Video_Options_Text(0x140818bf0), 19)) dirty();
        return;
    default: return;
    }
    // rule 15: callback (registered by 140126fd0) returns only residual rax.
}
REIMPL_REPLACE(0x140127530, leaf::Handle_Video_Options_Event_ACP);

void MovingVsMovingCollisionDiagnosticsNodeClass_Print_ACP(void* self) {
    auto* node = static_cast<Collision_Diagnostics_ACP*>(self);
    Print_Collision_Diagnostics_VV(self);
    std::uintptr_t address = 0; std::uint64_t length = 0; bool heap = false, assign = false;
    // Jump table 14067e9cc has case 7 and the out-of-range path at 14067e80e.
    switch (node->Data->State) {
    case 0: address = 0x1408b5170; length = 11; break;
    case 1: address = 0x1408b5180; length = 18; heap = true; break;
    case 2: address = 0x1408b5198; length = 23; heap = true; break;
    case 3: address = 0x1408b51b0; length = 14; break;
    case 4: address = 0x1408b51c0; length = 11; break;
    case 5: address = 0x1408b51d0; length = 20; heap = true; break;
    case 6: address = 0x1408b51e8; length = 29; heap = true; break;
    case 8: address = 0x1408b5208; length = 15; break;
    case 9: address = 0x1408b5218; length = 19; assign = true; break;
    case 10: address = 0x1408b5230; length = 22; assign = true; break;
    default: break;
    }
    if (address) {
        game_stl::String state;
        if (assign) {
            state.Pointer = nullptr; state.Size = 0; state.Capacity = 15;
            Assign_String_TA(&state, reimpl::at<const char>(address), length);
        } else Constant_String_ACP(state, address, length, heap);
        Print_Diagnostic_ACP(state); game_stl::Tidy(&state);
    }
    game_stl::String line; line.Pointer = nullptr; line.Size = 0; line.Capacity = 15;
    Format_String_UA(&line, "Master: %d", node->Data->Master); Print_Diagnostic_ACP(line);
    Format_String_UA(&line, "Master speed: %.2f", static_cast<double>(node->Data->Master_Speed)); Print_Diagnostic_ACP(line);
    Format_String_UA(&line, "Slave: %d", node->Data->Slave); Print_Diagnostic_ACP(line);
    Format_String_UA(&line, "Slave speed: %.2f", static_cast<double>(node->Data->Slave_Speed)); Print_Diagnostic_ACP(line);
    if (node->Data->State == 10) {
        Format_String_UA(&line, "Try again in: %d", node->Data->Retry_Frame - *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()); Print_Diagnostic_ACP(line);
        Format_String_UA(&line, "Failures: %d", node->Data->Failures); Print_Diagnostic_ACP(line);
    }
    game_stl::Tidy(&line); // rule 15: no deliberate return value.
}
REIMPL_REPLACE(0x14067e260, leaf::MovingVsMovingCollisionDiagnosticsNodeClass_Print_ACP);
}

namespace leaf {
void alSimpleScene_Render_ACP(void* self,std::uint32_t flags){
 engine::graphics::Scene_Frame_Services services{
  [](){return engine::graphics::Shader_Quality();},
  alTerrain_Submit_Render_LV,engine::graphics::Scene_Debug_Camera_Height()};
 engine::graphics::Render_Simple_Scene_With_Services(self,flags,services);
}
REIMPL_REPLACE(0x1401b2ae0,leaf::alSimpleScene_Render_ACP);
}
