namespace leaf {void Get_Transform_Translation_Entry(void*,float*);}
#include "game/render/galactic_camera.hpp"
#include "game/ui/modal_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_runtime.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/audio/event_controls.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

#define XT_OFFSET(T, F, O) static_assert(offsetof(T, F) == O)
namespace {
std::uint32_t Current_SFX_Time_XT() {
    // IAT 0x1407fd900 is timeGetTime; subtraction is a wrapping DWORD.
    return engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
}
void Tick_Global_SFX_XT(std::uint32_t iterations) {
    if (static_cast<std::int32_t>(iterations) <= 0) return;
    for (std::uint64_t left = iterations; left != 0; --left) {
        const auto time = Current_SFX_Time_XT();
        leaf::Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), time,
                                 *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(), 1);
    }
}
}

namespace leaf {
void Advance_SFX_States_XT(void* self,std::uint32_t time,std::uint32_t frame){
 auto context=audio::Production_SFX_Runtime();audio::Advance_SFX_States(*static_cast<audio::SoundManagerStorage*>(self),time,frame,context);
}
REIMPL_REPLACE(0x1402d7a40,leaf::Advance_SFX_States_XT);
void Update_SFX_Events_XT(void* self,std::uint32_t time,std::uint32_t frame,std::uint32_t iterations){
 auto context=audio::Production_SFX_Runtime();audio::Update_SFX_Events(*static_cast<audio::SoundManagerStorage*>(self),time,frame,iterations,context);
}
REIMPL_REPLACE(0x1402d72c0,leaf::Update_SFX_Events_XT);

std::int32_t Play_Named_SFX_XT(void* self, const void* name, float volume, std::uint8_t force, std::uint32_t iterations) {
    auto* event = Find_Name_Value_Sentinel18_Pointer_Entry(self, name);
    if (!event) {
        Debug_Printf("WARNING: Unable to find SFX event data for event name '%s'\012", static_cast<const game_stl::String*>(name)->c_str());
        return 0;
    }
    const auto result = Start_SFX_Event_XA(self, event, 0, nullptr, nullptr, nullptr, volume, force);
    Tick_Global_SFX_XT(iterations);
    return result;
}
REIMPL_REPLACE(0x1402d5010, leaf::Play_Named_SFX_XT);

std::int32_t Play_SFX_XT(void* self, void* event, float volume, std::uint8_t force, std::uint32_t iterations) {
    if (!event) return 0;
    const auto result = Start_SFX_Event_XA(self, event, 0, nullptr, nullptr, nullptr, volume, force);
    Tick_Global_SFX_XT(iterations);
    return result;
}
REIMPL_REPLACE(0x1402d5290, leaf::Play_SFX_XT);
}

namespace {
// Camera fields read after Update_Transform at 0x1402ccdc1.
struct Tactical_Camera_XT {
    std::uint8_t Pad00[0x18];
    std::uint32_t Position[3];
    std::uint8_t Pad24[0xb0];
    std::uint32_t RotationX;
    std::uint8_t Padd8[0xc];
    std::uint32_t RotationY;
    std::uint8_t Pade8[0xc];
    std::uint32_t RotationZ;
};
XT_OFFSET(Tactical_Camera_XT, Position, 0x18);
XT_OFFSET(Tactical_Camera_XT, RotationX, 0xd4);
XT_OFFSET(Tactical_Camera_XT, RotationY, 0xe4);
XT_OFFSET(Tactical_Camera_XT, RotationZ, 0xf4);
struct Camera_Fallback_XT {
    std::uint8_t Pad00[0xc];
    std::uint32_t Rotation[3];
    void* PositionSource;
};
XT_OFFSET(Camera_Fallback_XT, Rotation, 0xc);
XT_OFFSET(Camera_Fallback_XT, PositionSource, 0x18);
struct Tactical_State_XT {
    std::uint8_t Pad00[0x34a];
    std::uint8_t Restored, Transition;
    std::uint8_t Pad34c[0x30];
    std::uint32_t Mode;
};
XT_OFFSET(Tactical_State_XT, Restored, 0x34a);
XT_OFFSET(Tactical_State_XT, Transition, 0x34b);
XT_OFFSET(Tactical_State_XT, Mode, 0x37c);
}
namespace leaf {
bool Restore_Tactical_Camera_XT(void* self, std::uint8_t environment) {
    auto* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (!mode) return false;
    // signature from call site 0x1402ccdb0: RCX is the mode, RDX still
    // holds this function's environment parameter, full RAX is the camera.
    // Slot 61 (0x1e8); the vtable RAX is scratch, not an argument.
    using Get_Camera = Tactical_Camera_XT*(*)(void*, std::uint8_t);
    auto get_camera = (*static_cast<Get_Camera**>(mode))[61];
    auto* camera = get_camera(mode, environment);
    std::uint32_t rotation[3], position[3];
    if (camera) {
        TacticalCameraControllerClass_Update_Transform_NX(camera);
        std::memcpy(rotation, camera->Position, sizeof(rotation));
        position[0] = camera->RotationX;
        position[1] = camera->RotationY;
        position[2] = camera->RotationZ;
    } else {
        auto* fallback = engine::graphics::Galactic_Camera<Camera_Fallback_XT>();
        if (!fallback) return false;
        std::uint32_t output[4]; // Original rsp+0x40 to +0x50.
        leaf::Get_Transform_Translation_Entry(fallback->PositionSource,reinterpret_cast<float*>(output));
        std::memcpy(position, output, sizeof(position));
        // Reload global after the call, as the original does.
        fallback = engine::graphics::Galactic_Camera<Camera_Fallback_XT>();
        std::memcpy(rotation, fallback->Rotation, sizeof(rotation));
    }
    if (!Start_Camera_Target_Track_PZ(self, mode, position, rotation)) return false;
    *audio::Primary_Sound_Manager_Field<std::uint8_t,0x80>() = 0;
    *audio::Primary_Sound_Manager_Field<std::uint32_t,0x84>() = 5;
    Set_Tactical_Modal_Pause_XL(self, 0);
    auto* state = static_cast<Tactical_State_XT*>(self);
    state->Transition = 1;
    if (environment) Play_Environment_By_Mode_WS(engine::modes::Manager_Field<void,0x0>(), 1);
    if (*engine::ui::Modal_Field<std::uint8_t,0x10>() != 0) {
        const auto time = Current_SFX_Time_XT();
        Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), time,
                             *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(), 1);
        Restore_Audio_Fade_Channel_CU(audio::Primary_Audio_Field<void,0x0>(), 0);
        *engine::ui::Modal_Field<std::uint8_t,0x10>() = 0;
    }
    state->Restored = 1;
    state->Mode = 4;
    return true;
}
REIMPL_REPLACE(0x1402ccd80, leaf::Restore_Tactical_Camera_XT);
}
