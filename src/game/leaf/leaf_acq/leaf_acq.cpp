#include "game/render/frame_handoff.hpp"
#include "game/render/frame_upload.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/postprocess_pending.hpp"
#include "game/application/development_session.hpp"
#include "game/application/demo_timer.hpp"
#include "game/render/shader_packet.hpp"
#include "game/render/frame_metrics.hpp"
#include "game/render/draw_profile.hpp"
#include "game/render/motion_samples.hpp"
#include "game/render/rigid_scene.hpp"
#include "game/ui/enhancements.hpp"
#include "game/leaf/leaf_fg/leaf_api_fg.hpp"
#include "game/video/frame_capture_state.hpp"
#include "game/render/render_features.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
namespace {void Complete_Second_Logo(){(void)leaf::Display_Loading_And_Play_Logo_AAH();}}
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/application/demo_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/storage.hpp"
#include "game/timing/frame_pacing.hpp"
#include "game/timing/presentation_wait.hpp"
#include "game/application/startup_settings.hpp"
#include "game/input/cursor_resources.hpp"
#include "game/render/window_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/application/runtime.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_acq/leaf_api_acq.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/anim/animation_math.hpp"
#include "game/anim/skeleton_orientation.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown except alHModel (RTTI vtable 0x140818d90).
struct Vector3_ACQ { float X, Y, Z; };
struct Matrix_ACQ { float Values[12]; };
static_assert(sizeof(Vector3_ACQ) == 12);
static_assert(offsetof(Vector3_ACQ, X) == 0);
static_assert(offsetof(Vector3_ACQ, Y) == 4);
static_assert(offsetof(Vector3_ACQ, Z) == 8);
static_assert(sizeof(Matrix_ACQ) == 0x30);
static_assert(offsetof(Matrix_ACQ, Values) == 0);
struct Skeleton_Resource_ACQ {
    std::uint8_t Pad00[0x10];
    std::int32_t BillboardCount;
    std::uint8_t Pad14[0x1c];
    std::int16_t* Parent;
    std::uint8_t Pad38[0x10];
    float* BillboardOffset;
};
static_assert(offsetof(Skeleton_Resource_ACQ, BillboardCount) == 0x10);
static_assert(offsetof(Skeleton_Resource_ACQ, Parent) == 0x30);
static_assert(offsetof(Skeleton_Resource_ACQ, BillboardOffset) == 0x48);
struct Skeleton_ACQ {
    Skeleton_Resource_ACQ* Resource;
    std::int32_t Count;
    std::uint8_t Pad0c[4];
    std::uint8_t* Flags;
    std::uint8_t Pad18[0x10];
    Matrix_ACQ* Transforms;
};
static_assert(offsetof(Skeleton_ACQ, Resource) == 0);
static_assert(offsetof(Skeleton_ACQ, Count) == 8);
static_assert(offsetof(Skeleton_ACQ, Flags) == 0x10);
static_assert(offsetof(Skeleton_ACQ, Transforms) == 0x28);
struct View_ACQ {
    Matrix_ACQ Transform;
    std::uint8_t Pad30[0x2d4];
    std::uint8_t DisableBillboards;
};
static_assert(offsetof(View_ACQ, Transform) == 0);
static_assert(offsetof(View_ACQ, DisableBillboards) == 0x304);
struct View_Directions_ACQ {
    std::uint8_t Pad00[0x1ac];
    Vector3_ACQ Direction;
    std::uint8_t Pad1b8[0x20];
    Vector3_ACQ Up;
};
static_assert(offsetof(View_Directions_ACQ, Direction) == 0x1ac);
static_assert(offsetof(View_Directions_ACQ, Up) == 0x1d8);
struct Bone_Binding_ACQ {
    std::int32_t Index;
    std::uint32_t Pad04;
    void* Object;
};
static_assert(sizeof(Bone_Binding_ACQ) == 0x10);
static_assert(offsetof(Bone_Binding_ACQ, Index) == 0);
static_assert(offsetof(Bone_Binding_ACQ, Object) == 8);
struct Modifier_Link_ACQ {
    void* Unknown00;
    Modifier_Link_ACQ* Next;
    void* Unknown10;
    void* Member;
};
static_assert(offsetof(Modifier_Link_ACQ, Next) == 8);
static_assert(offsetof(Modifier_Link_ACQ, Member) == 0x18);
struct Model_Flags_ACQ {
    std::uint8_t Pad00[0x30];
    std::uint8_t Flags;
};
static_assert(offsetof(Model_Flags_ACQ, Flags) == 0x30);
struct Hierarchy_Model_ACQ {
    void** Vtable;
    std::uint8_t Pad08[0x28];
    std::uint8_t Flags;
    std::uint8_t FlagsHigh;
    std::uint8_t Pad32[0x12];
    float PositionX;
    std::uint8_t Pad48[0xc];
    float PositionY;
    std::uint8_t Pad58[0xc];
    float PositionZ;
    std::uint8_t Pad68[0x48];
    Model_Flags_ACQ* Metadata;
    std::uint8_t PadB8[0x30];
    Skeleton_ACQ* Skeleton;
    Bone_Binding_ACQ* BindingsFirst;
    Bone_Binding_ACQ* BindingsLast;
    std::uint8_t Pad100[0x3c];
    float Color[4];
    std::uint8_t Pad14c[4];
    void (*BeforeRender)(void*, void*, std::uintptr_t, std::uintptr_t);
    std::uint8_t Pad158[0x44];
    float ScreenCoverage;
    std::uint8_t Pad1a0[0x18];
    Modifier_Link_ACQ Modifiers;
};
static_assert(offsetof(Hierarchy_Model_ACQ, Vtable) == 0);
static_assert(offsetof(Hierarchy_Model_ACQ, Flags) == 0x30);
static_assert(offsetof(Hierarchy_Model_ACQ, FlagsHigh) == 0x31);
static_assert(offsetof(Hierarchy_Model_ACQ, PositionX) == 0x44);
static_assert(offsetof(Hierarchy_Model_ACQ, PositionY) == 0x54);
static_assert(offsetof(Hierarchy_Model_ACQ, PositionZ) == 0x64);
static_assert(offsetof(Hierarchy_Model_ACQ, Metadata) == 0xb0);
static_assert(offsetof(Hierarchy_Model_ACQ, Skeleton) == 0xe8);
static_assert(offsetof(Hierarchy_Model_ACQ, BindingsFirst) == 0xf0);
static_assert(offsetof(Hierarchy_Model_ACQ, BindingsLast) == 0xf8);
static_assert(offsetof(Hierarchy_Model_ACQ, Color) == 0x13c);
static_assert(offsetof(Hierarchy_Model_ACQ, BeforeRender) == 0x150);
static_assert(offsetof(Hierarchy_Model_ACQ, ScreenCoverage) == 0x19c);
static_assert(offsetof(Hierarchy_Model_ACQ, Modifiers) == 0x1b8);
struct Context_View_ACQ { View_ACQ* View; View_Directions_ACQ* Directions; };
static_assert(offsetof(Context_View_ACQ, View) == 0);
static_assert(offsetof(Context_View_ACQ, Directions) == 8);
struct Bounds_ACQ { Vector3_ACQ Center, Extent; };
static_assert(sizeof(Bounds_ACQ) == 0x18);
static_assert(offsetof(Bounds_ACQ, Center) == 0);
static_assert(offsetof(Bounds_ACQ, Extent) == 12);
struct Splash_Owner_ACQ { std::uint8_t Pad00[0x28]; void* State; };
static_assert(offsetof(Splash_Owner_ACQ, State) == 0x28);

template<class Fn> Fn Virtual_ACQ(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
}

namespace leaf {
bool Device_Is_Ready_ACQ() {
    return D3D_Device_Is_Ready_ME();
}
REIMPL_REPLACE(0x14013ee10, leaf::Device_Is_Ready_ACQ);

std::uint32_t Copy_Indexed_View_Vectors_ACQ(std::int32_t index, void* first, void* second, void* third, std::uint32_t* fourth) {
    // The private recovered target returns the last dword it copied.
    return reimpl::original<std::uint32_t (*)(std::int32_t, void*, void*, void*, std::uint32_t*)>(0x140196890)(index, first, second, third, fourth);
}
REIMPL_REPLACE(0x14013d8c0, leaf::Copy_Indexed_View_Vectors_ACQ);

std::uint32_t Orient_Skeleton_Bone_ACQ(void* self, std::int32_t index, void* context) {return engine::graphics::Orient_Hierarchy_Bone(self,index,context);}


void Update_Model_Billboards_ACQ(void* self, void* context) {engine::graphics::Update_Hierarchy_Billboards(self,context);}

}

namespace leaf {
void Render_Frame_ACQ(std::uint8_t allow_capture) {
    Render_Loop_Frame_ACQ(allow_capture, false);
}

bool Render_Loop_Frame_ACQ(std::uint8_t allow_capture, bool midpoint, engine::timing::Presentation_Wait* wait, bool scheduled, Frame_Dispatch_ACQ dispatch) {
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderEntered);
    // rule 15: every return has only a residual call/temporary rax.
    if (!engine::application::Current().UI_Ready) return false;
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderUIReady);
    const float elapsed = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    void* timing = engine::simulation::Synchronizer_Field<void,0x0>();
    const auto should_draw = [=] { return midpoint || FrameTiming_Should_Update(timing); };
    void* modes = engine::modes::Manager_Field<void,0x0>();
    void* bar = engine::ui::Command_Bar_At<void,0x140b27f60>();
    void* movie = engine::video::Field<void,0x140b306dd>();
    if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>() && Device_Is_Ready_ACQ()) Update_Current_Mode_LY(modes);
    if (dispatch.Repeat) {
        // Update_Current_Mode_LY may invalidate the layer. Cancel before
        // touching the backbuffer. A later change during sky/scene callbacks
        // must still render the whole ordinary frame.
        auto* layer=Tactical_Layer_ACT();
        const auto sync=*engine::simulation::Synchronizer_Field<std::uint32_t,0>();
        unsigned long long serial=0;
        if (!layer || *engine::simulation::Synchronizer_Field<std::uint32_t,0x18>()!=30 ||
            !FrameTiming_Should_Update(engine::simulation::Synchronizer_Field<void,0x0>()) ||
            *engine::video::Field<std::uint8_t,0x140b3069b>() || !Device_Is_Ready_ACQ() ||
            engine::graphics::frames::Repeat_Source_Veto(sync,dispatch.Repeat,&serial) ||
            engine::graphics::frames::Repeat_Layer_Veto(layer,sync,serial)) return false;
    }
    engine::graphics::Set_Frame_Clear_Color(engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Frame_Clear));
    if (dispatch.Galaxy && !Can_Draw_Galaxy_ACT(dispatch.Galaxy,dispatch.Generation))
        dispatch={false,"galactic_change"};
    engine::graphics::frames::Capture recording(dispatch.Record,*engine::simulation::Synchronizer_Field<std::uint32_t,0>());
    if (!leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0)) return false;
    engine::graphics::shader_jobs::Frame shader_frame(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());
    engine::graphics::frame_metrics::Begin(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderFrameBegun);
    // The ordinary owner pump, mode update, GUI clock and BeginScene still
    // happen every time. A further same-tick display may sample the completed
    // UI and sky with its world instead of rerunning extraction callbacks.
    namespace frames=engine::graphics::frames;
    auto* layer=frames::body_frames && frames::capturing && dispatch.Record && !dispatch.Galaxy &&
        scheduled && !midpoint && should_draw() && engine::graphics::rigid::fraction>=0 &&
        !engine::ui::enhancements::Is_Open() && !engine::graphics::Pending_Postprocess_Mode() &&
        !frames::Has_Open_Uploads() ? Tactical_Layer_ACT() : nullptr;
    const bool sampled=layer && !allow_capture && frames::Sample_Tactical_Body(layer);
    if (layer && !sampled && engine::graphics::rigid::fraction<1) {
        frames::Open_Body();
        if (frames::capturing && frames::capturing->body.open) engine::graphics::Reset_Primitive_Buffer_Ranges();
    }
    if (!sampled) {
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) {
            engine::graphics::Draw_Profile profile(*engine::simulation::Synchronizer_Field<std::uint32_t,0>());
            engine::graphics::Draw_Profile::Span active_mode(engine::graphics::Draw_Profile::Mode);
            static const bool probe = engine::development::Background() &&
                engine::development::Environment("EAW_FORK_MOTION_PROBE") == "1";
            if (probe) {
                const auto sync = *engine::simulation::Synchronizer_Field<std::uint32_t,0>();
                const auto age = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin() -
                    *engine::simulation::Synchronizer_Field<std::uint32_t,0x50>();
                engine::graphics::motion::Scene scope(wait != nullptr, sync, age,
                    *engine::simulation::Synchronizer_Field<std::uint32_t,0x18>());
                Render_Active_Mode_LZ(modes, elapsed);
                if (auto* scene = engine::graphics::motion::active)
                    std::fprintf(stderr, "Fork motion sync=%u alpha=%g draws=%u\n", sync, scene->alpha, scene->draws);
            } else {
                engine::graphics::rigid::World world;
                Render_Active_Mode_LZ(modes, elapsed);
            }
        }
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) {
            Forward_Flags_Tail_Entry(0, 1, 0, nullptr, nullptr);
            Update_Planet_Control_Alpha_AAH(bar);
            Reset_Mode_Overlays_ZR(bar);
            Update_Tactical_Panel_Rows_ZZ(bar);
            CommandBarClass_Update_Font_Size_OJ(bar);
            Draw_Target_Marker_SZ(bar);
            Layout_Panel_Components_ZF(bar);
            Refresh_Selection_Components_SV(bar, 0, 0, 0); // rule 9: don't-care forward registers
            Render_Campaign_UI_ABA(bar);
            Render_Queued_Layers_TK(bar, 0, 1);
        }
        if (should_draw()) Update_Interface_Entries_UA(bar, 1);
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) {
            Render_Command_Bar_Scene_LZ(bar);
            Render_Preview_If_Active_QP(bar);
        }
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) Render_Secondary_Scenes_NY();
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) {
            Render_Queued_Layers_TK(bar, 2, 4);
            leaf_fg::Draw_Idle_Group(bar);
            Render_Queued_Layers_TK(bar, 5, 6);
        }
        if (should_draw()) {
            Render_Identity_Object_TZ(bar, 0, 0, 0); // rule 9
            Render_Queued_Layers_TK(bar, 7, 8);
        }
        if (should_draw()) Update_Interface_Entries_UA(bar, 0);
        engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderMovieStageBegin);
        if (!engine::video::Frame_Capture().Continuous) Update_Movie_Frame_YE(movie);
        engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderMovieStageReturned);
        if (should_draw()) Render_Queued_Layers_TK(bar, 9, 10);
        if (should_draw()) Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
        if (should_draw()) Render_Queued_Layers_TK(bar, 11, 12);
        if (!engine::video::Frame_Capture().Continuous) {
            Update_Global_Movie_WE();
            if (!engine::video::Frame_Capture().Continuous && Read_Global_Object_D0_Flag()) Update_Loading_Drawables_NW();
        }
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) Render_Primary_Scenes_NY();
        Update_Text_Draw_XP(engine::console::Get());
        Draw_All_Group_Members_UB(engine::ui::Overlay_UI_Scene<void*>());
        engine::ui::enhancements::Draw();
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) Update_Active_Cursor_QW(engine::input::Get_Cursor_Manager(), elapsed);
        if (should_draw() && !*engine::video::Field<std::uint8_t,0x140b3069b>()) {
            Update_Postprocess_And_Clear_UQ(0.025f); // checked 0.025f
            Draw_Enabled_Render_TY(modes);
        }
        if (auto* tape=frames::capturing; tape && tape->body.open) {
            if (!layer || layer!=Tactical_Layer_ACT() || engine::graphics::Pending_Postprocess_Mode() ||
                engine::ui::enhancements::Is_Open() || frames::Has_Open_Uploads())
                tape->body.veto="body_transition";
            tape->Close_Body();
        }
    }
    End_Scene_Forward_RW();
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderEndSceneReturned);
    if (engine::video::Frame_Capture().Continuous && allow_capture) {
        char filename[0x110]; // rsp+0x50 .. saved xmm6 at rsp+0x160
        Format_Narrow_Unbounded_Flagged_IY(filename, ".\\ScreenShots\\Shot%05d.tga", engine::video::Frame_Capture().Number);
        ++engine::video::Frame_Capture().Number;
        (*reimpl::at<BOOL (WINAPI *)(LPCSTR, LPSECURITY_ATTRIBUTES)>(reimpl::Import::KERNEL32_CreateDirectoryA))(reimpl::at<const char>(0x1408031f8), nullptr);
        Debug_Printf("Writing screen shot file: %s\012", filename);
        game_stl::String name;
        name.Pointer = nullptr;
        name.Size = 0; name.Capacity = 15;
        Assign_String_TA(&name, filename, std::strlen(filename));
        Save_Back_Buffer_SA(&name);
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    }
    if (engine::video::Frame_Capture().Request && allow_capture) {
        Capture_Screenshot_UJ();
        engine::video::Frame_Capture().Request = 0;
    }
    const auto present_id=engine::graphics::frame_metrics::Current_Id();
    const bool handed_off=recording.Publish();
    if (present_id && dispatch.Galaxy)
        std::fprintf(stderr,"Fork galaxy id=%u generation=%llu submitted=%u\n",
            present_id,dispatch.Generation,unsigned(handed_off));
    if (present_id && engine::graphics::frames::Enabled() && *engine::modes::Manager_Field<std::int32_t,0x1c>()==2)
        std::fprintf(stderr,"Fork frame dispatch id=%u scheduled=%u requested=%u submitted=%u reason=%s\n",
            present_id,unsigned(scheduled),unsigned(dispatch.Record),unsigned(handed_off),dispatch.Reason);
    if (!handed_off) Advance_Frame_Time_AAK();
    auto delay = scheduled ? 0u : engine::timing::Frame_Pacing().Next_Delay(engine::application::Startup().FPS_Cap);
    if (wait && delay) {
        const auto requested = delay;
        delay = wait->Split(engine::timing::Clock_Ticks() - engine::timing::Clock_Origin(), delay,
            *engine::simulation::Synchronizer_Field<std::uint32_t,0x50>(),
            *engine::simulation::Synchronizer_Field<std::uint32_t,0x18>());
        if (requested > delay && engine::development::Background()) {
            static const bool trace = engine::development::Environment("EAW_FORK_FRAME_METRICS") == "1";
            if (trace) std::fprintf(stderr, "Fork presentation wait sync=%u deferred=%u\n",
                *engine::simulation::Synchronizer_Field<std::uint32_t,0>(), requested-delay);
        }
    }
    if (delay) engine::timing::Sleep_Frame(delay);
    if (!handed_off) engine::graphics::frame_metrics::Finish();
    engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::RenderPacingReturned);
    if (engine::ui::Splash_Control().Create_After_Frame != 1) return handed_off;
    engine::ui::Splash_Control().Create_After_Frame = 0;
    engine::ui::Create_Splash_Rectangle(Load_Texture_Wrapper_BT(reimpl::at<const char>(0x140803228), 1, 0));
    game_stl::String event;
    event.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    event.Size = 0x15; event.Capacity = 0x1f;
    std::memcpy(event.Pointer, "Splash_E3_Music_", 16);
    std::memcpy(event.Pointer + 16, "Even", 4);
    event.Pointer[20] = *reimpl::at<const char>(0x14080324c);
    event.Pointer[21] = 0;
    void* sound = Find_Name_Value_Sentinel18(audio::Music_Field<void,0x0>(), &event);
    game_stl::Tidy(&event);
    if (sound) {
        Queue_Playback_TX(audio::Music_Field<void,0x0>(), sound, 11, 0, 0);
        *reimpl::at<float>(0x140a10ca0) = Scale_Entry_Or_One_Entry(audio::Primary_Audio_Field<void,0x0>(), 1);
        *reimpl::at<float>(0x140a10ca4) = Scale_Entry_Or_One_Entry(audio::Primary_Audio_Field<void,0x0>(), 2);
        Set_Audio_Volume_Ramp_BZ(audio::Primary_Audio_Field<void,0x0>(), 1, 0.0f, 0.0f);
        Set_Audio_Volume_Ramp_BZ(audio::Primary_Audio_Field<void,0x0>(), 2, 0.0f, 0.0f);
    }
    if (auto* owner = *engine::modes::Manager_Field<Splash_Owner_ACQ*,0x38>()) {
        if (owner->State) reimpl::original<void (*)(void*)>(0x140341fe0)(owner->State);
    }
    return false;
}
REIMPL_REPLACE(0x140060330, leaf::Render_Frame_ACQ);

void Play_Second_Logo_ACQ() {
    // Movie callback, address stored at 0x14005e6f6. rule 15: residual rax.
    Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(), 0);
    float black[4], copy[4];
    alignas(8) std::uint8_t rectangle[0x58]; // frame rsp+0x60 through rsp+0xb8
    engine::graphics::Color_Constructor<float* (*)(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t)>(black, 0, 0, 0, 255);
    auto* color = Copy_Float4(copy, black);
    const float one = (1.0f);
    FillRect_Construct_JK(rectangle, 0.0f, 0.0f, one, one, color);
    try { engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(), rectangle); Render_Frame_ACQ(0); } catch (...) { Destroy_Fill_Rect_QP(rectangle); throw; }
    Destroy_Fill_Rect_QP(rectangle);

    Play_Movie_WI(engine::video::Field<void,0x140b306dd>(), "Logo2", 0, &Complete_Second_Logo, 1, 0);
}
REIMPL_REPLACE(0x140065780, leaf::Play_Second_Logo_ACQ);

void Play_Intro_Or_Demo_ACQ() {
    // Movie callback (xref has no direct callers). rule 15: residual rax.
    Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(), 0);
    float black[4], copy[4];
    alignas(8) std::uint8_t rectangle[0x58];
    engine::graphics::Color_Constructor<float* (*)(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t)>(black, 0, 0, 0, 255);
    auto* color = Copy_Float4(copy, black);
    const float one = (1.0f);
    FillRect_Construct_JK(rectangle, 0.0f, 0.0f, one, one, color);
    try { engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(), rectangle); Render_Frame_ACQ(0); } catch (...) { Destroy_Fill_Rect_QP(rectangle); throw; }
    Destroy_Fill_Rect_QP(rectangle);

    if (*reimpl::at<std::uint8_t>(0x140a61aa9)) {
        engine::application::Reset_Demo_Timer(engine::application::Demo_Field<void,0x0>());
        Advance_Demo_Map_AAP(engine::application::Demo_Field<void,0x0>());
        return;
    }
    Play_Movie_WI(engine::video::Field<void,0x140b306dd>(), reimpl::at<const char>(0x1408034ac), 0, reimpl::original<void (*)()>(0x140065850), 1, 0);
}
REIMPL_REPLACE(0x1400662f0, leaf::Play_Intro_Or_Demo_ACQ);
}


namespace {
// Alternate named views of the render context: the stack base entries overlap
// the preceding stack's counters, as the original's a4/b0 and 248 accesses show.
struct Render_Context_ACQ {
    Context_View_ACQ Cameras;
    std::uint32_t ActiveCount, Flags;
    std::uint8_t Pad18[4];
    std::int32_t Mode;
    std::uint8_t Pad20[0x10];
    Skeleton_ACQ* SkeletonStack[16];
    std::int32_t SkeletonDepth;
    std::uint8_t PadB4[0x114];
    void* ModifierStack[16];
    std::int32_t ModifierCount;
};
static_assert(offsetof(Render_Context_ACQ, Cameras) == 0);
static_assert(offsetof(Render_Context_ACQ, ActiveCount) == 0x10);
static_assert(offsetof(Render_Context_ACQ, Flags) == 0x14);
static_assert(offsetof(Render_Context_ACQ, Mode) == 0x1c);
static_assert(offsetof(Render_Context_ACQ, SkeletonStack) == 0x30);
static_assert(offsetof(Render_Context_ACQ, SkeletonDepth) == 0xb0);
static_assert(offsetof(Render_Context_ACQ, ModifierStack) == 0x1c8);
static_assert(offsetof(Render_Context_ACQ, ModifierCount) == 0x248);
struct Context_Colors_ACQ {
    std::uint8_t Pad00[0xa4];
    float Colors[18][4];
    std::int32_t Depth;
};
static_assert(offsetof(Context_Colors_ACQ, Colors) == 0xa4);
static_assert(offsetof(Context_Colors_ACQ, Depth) == 0x1c4);
struct Context_Lighting_ACQ {
    std::uint8_t Pad00[0x248];
    float* Stack[17];
    std::int32_t Depth;
    float Coefficients[4096][27];
    std::int32_t Count;
    float SpecialBounds[4];
};
static_assert(offsetof(Context_Lighting_ACQ, Stack) == 0x248);
static_assert(offsetof(Context_Lighting_ACQ, Depth) == 0x2d0);
static_assert(offsetof(Context_Lighting_ACQ, Coefficients) == 0x2d4);
static_assert(offsetof(Context_Lighting_ACQ, Count) == 0x6c2d4);
static_assert(offsetof(Context_Lighting_ACQ, SpecialBounds) == 0x6c2d8);
struct Type_Info_ACQ { void* Unknown00; Type_Info_ACQ* Parent; };
static_assert(offsetof(Type_Info_ACQ, Parent) == 8);
}

namespace leaf {
void Render_Hierarchy_Model_ACQ(void* self, void* context, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {engine::graphics::Queue_Hierarchy(self,context,pass_r8,pass_r9);}

}
