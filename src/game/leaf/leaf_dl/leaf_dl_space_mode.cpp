#include "game/ui/command_bar_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/terrain_rendering.hpp"
// SpaceModeClass virtual methods (original names unknown except the class).
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_dl/leaf_dl.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"

namespace leaf_dl {

namespace {

// Vtable slots 86 and 87 of SpaceModeClass: (this), no result used.
using Slot86Fn = void (*)(void* self);
using Slot87Fn = void (*)(void* self);

// Global object at 0x140b27f60 and sound settings object at 0x140a7d0a0.
constexpr std::uintptr_t kGlobalObject = 0x140b27f60;

}  // namespace

// Slot 5. Clears the byte at 0x140b30391, runs the setup routines on the
// global object, clears the byte 0x140a62649, calls the method on this, sets
// the sound float at 0x140a7d0a0 to 1.0 through 0x14021d090, and finally
// tail-jumps to the rolloff store (1.0 again).
void SpaceModeClass_Reset_Sound_State(SpaceModeClass* self) {
    *engine::tutorial::Field<std::uint8_t>(0x41) = 0;
    leaf::Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar(), std::uint32_t{0});
    engine::graphics::Set_Terrain_Baked_Mode(0);
    leaf::Start_Mode_And_Refund_AAJ(self);
    constexpr float kOne = 1.0f;  // .rdata constant 0x1407ffaf8
    leaf::Set_Enabled_Value_RW(audio::Primary_Audio_Field<void>(), kOne);
    leaf::Set_Sound3D_Rolloff_Store(audio::Primary_Audio_Field<void>(), kOne);
}
REIMPL_REPLACE(0x1404d7540, leaf_dl::SpaceModeClass_Reset_Sound_State);

// Slot 84. Runs two setup calls on the global object, calls slot 86 on this,
// then forwards the dword at +0x8 with the constant 2 to 0x140358b00 for a
// second global object, calls slot 87 on this, and tail-jumps to 0x14035d540
// with this.
void SpaceModeClass_Refresh_Subsystems(SpaceModeClass* self) {
    leaf::Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar(), std::uint32_t{2});
    leaf::Reset_Tactical_Panel_AAC(engine::ui::Command_Bar());
    Virtual_Slot<Slot86Fn>(self, 86)(self);
    leaf::Configure_Radar_Map_WJ(engine::graphics::Radar_Field<void,0x0>(), std::uint32_t{2}, self->Dword_08,
                       static_cast<void*>(nullptr));
    Virtual_Slot<Slot87Fn>(self, 87)(self);
    leaf::Prepare_Tactical_Player_Records_AAT(self);
}
REIMPL_REPLACE(0x1404d75a0, leaf_dl::SpaceModeClass_Refresh_Subsystems);

// Slot 41. Calls 0x14021d090 on the sound settings object with the float at
// 0x140b30194, then tail-jumps to the rolloff store with the float at
// 0x140b301a0. The method's own argument is unused.
void SpaceModeClass_Set_Sound_Floats(void*) {
    leaf::Set_Enabled_Value_RW(audio::Primary_Audio_Field<void>(), *audio::Audio_Constants_Field<float,0x34>());
    leaf::Set_Sound3D_Rolloff_Store(audio::Primary_Audio_Field<void>(), *audio::Audio_Constants_Field<float,0x40>());
}
REIMPL_REPLACE(0x1404d7ce0, leaf_dl::SpaceModeClass_Set_Sound_Floats);

}  // namespace leaf_dl
