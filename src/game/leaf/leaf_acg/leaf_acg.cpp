#include "game/foundation/byte_calculation.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/render/weather_system.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/input/ime_state.hpp"
// Leaf group acg. Descriptive method names; the original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"
#include "game/leaf/leaf_acd/leaf_api_acd.hpp"
#include "game/leaf/leaf_ace/leaf_api_ace.hpp"
#include "game/leaf/leaf_acg/leaf_api_acg.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// Player coordinator list nodes, read by both tactical mode updates.
struct Coordinator_Node_ACG {
    Coordinator_Node_ACG* Next;
    Coordinator_Node_ACG* Previous;
    std::int32_t Player_Id;
    std::uint8_t Pad14[4];
    void* Coordinator;
};
static_assert(offsetof(Coordinator_Node_ACG, Next) == 0);
static_assert(offsetof(Coordinator_Node_ACG, Player_Id) == 0x10);
static_assert(offsetof(Coordinator_Node_ACG, Coordinator) == 0x18);

// Land bombing-run records: 0x78-byte stride, active byte at +28.
struct Bombing_Run_ACG {
    std::uint8_t Pad00[0x28];
    std::uint8_t Active;
    std::uint8_t Pad29[0x4f];
};
static_assert(offsetof(Bombing_Run_ACG, Active) == 0x28);
static_assert(sizeof(Bombing_Run_ACG) == 0x78);
struct Bombing_Run_Table_ACG {
    std::uint8_t Enabled;
    std::uint8_t Pad01[0x1f];
    Bombing_Run_ACG* Records;
    std::int32_t Count;
};
static_assert(offsetof(Bombing_Run_Table_ACG, Enabled) == 0);
static_assert(offsetof(Bombing_Run_Table_ACG, Records) == 0x20);
static_assert(offsetof(Bombing_Run_Table_ACG, Count) == 0x28);

// LandModeClass, RTTI vtable 1408673a0. Field evidence: 1403bb440.
struct Land_Mode_ACG {
    std::uint8_t Pad00[0x28];
    void* Victory;
    std::uint8_t Pad30[8];
    Bombing_Run_Table_ACG* Bombing_Runs;
    void* Bombardment;
    std::uint8_t Pad48[0x2e0];
    void* Environment;
    std::uint8_t Pad330[0x20];
    Coordinator_Node_ACG* Coordinators;
    std::uint8_t Pad358[0xa0];
    std::uint8_t Listeners[0x18];
    std::uint32_t Quiet_Frames;
    std::int32_t Countdown;
};
static_assert(offsetof(Land_Mode_ACG, Victory) == 0x28);
static_assert(offsetof(Land_Mode_ACG, Bombing_Runs) == 0x38);
static_assert(offsetof(Land_Mode_ACG, Bombardment) == 0x40);
static_assert(offsetof(Land_Mode_ACG, Environment) == 0x328);
static_assert(offsetof(Land_Mode_ACG, Coordinators) == 0x350);
static_assert(offsetof(Land_Mode_ACG, Listeners) == 0x3f8);
static_assert(offsetof(Land_Mode_ACG, Quiet_Frames) == 0x410);
static_assert(offsetof(Land_Mode_ACG, Countdown) == 0x414);

// SpaceModeClass, RTTI vtable 1408792f8. Field evidence: 1404d95a0.
struct Space_Mode_ACG {
    std::uint8_t Pad00[0x28];
    void* Victory;
    std::uint8_t Pad30[0x318];
    Coordinator_Node_ACG* Coordinators;
    std::uint8_t Pad350[0x70];
    std::uint32_t Quiet_Frames;
    std::int32_t Countdown;
};
static_assert(offsetof(Space_Mode_ACG, Victory) == 0x28);
static_assert(offsetof(Space_Mode_ACG, Coordinators) == 0x348);
static_assert(offsetof(Space_Mode_ACG, Quiet_Frames) == 0x3c0);
static_assert(offsetof(Space_Mode_ACG, Countdown) == 0x3c4);

// PlayerClass id is read after Find_Owner_By_Index returns (both updates).
struct Player_ACG {
    std::uint8_t Pad00[0x4c];
    std::int32_t Id;
};
static_assert(offsetof(Player_ACG, Id) == 0x4c);

// GUIGadgetIMEEditboxClass, RTTI vtable 140850bb8; 1401f7130 clears
// the embedded buffer at +298 and the first visible character at +2d0.
struct IME_Editbox_ACG {
    void** Vtable;
    std::uint8_t Pad08[0x290];
    std::uint8_t Text_Buffer[0x28];
    std::uint8_t Pad2c0[0x10];
    std::uint32_t First_Visible_Character;
};
static_assert(offsetof(IME_Editbox_ACG, Vtable) == 0);
static_assert(offsetof(IME_Editbox_ACG, Text_Buffer) == 0x298);
static_assert(offsetof(IME_Editbox_ACG, First_Visible_Character) == 0x2d0);

std::int32_t Player_Count_ACG() {
    const auto* players = ::players::Primary_Field<game_stl::Vector<void*>>();
    const auto span = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(players->Last) -
        reinterpret_cast<std::uintptr_t>(players->First));
    return static_cast<std::int32_t>(span >> 3);
}

} // namespace

namespace leaf {

void Update_Land_Mode_ACG(void* self, std::int32_t frame) {
    auto* mode = static_cast<Land_Mode_ACG*>(self);
    if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) != 0) {
        Update_Cinematic_State_ABI(engine::camera::Motion_Field<void,0x0>());
    }
    for (auto* node = mode->Coordinators->Next; node != mode->Coordinators; node = node->Next) {
        if (node->Coordinator != nullptr) {
            // 140527dd0 reads RCX only; the original's EDX=frame is unused.
            Prune_Coordinator_Lists_LA(node->Coordinator);
            const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if (node->Player_Id == player &&
                tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) == 0) {
                *engine::graphics::Radar_Field<std::uint8_t,0x4ec>() = engine::calculation::Coordinator_Eligibility(node->Coordinator);
            }
        }
    }

    Initialize_Cache_Buffers_TW(engine::pathfinding::Get_Space_Pathfinder());
    if (mode->Environment != nullptr) {
        // 14046a0c0 overwrites EDX before reading it.
        Update_Weather_Transition_ZX(static_cast<void*>(&engine::graphics::Weather_System()));
    }
    Update_Listener_List_UQ(&mode->Listeners, frame);
    ++mode->Quiet_Frames; // Preserve the original dword wrap before signed conversion.
    if (*audio::Music_Field<std::int32_t,0xc>() == 7) {
        const float threshold = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                                *audio::Audio_Constants_Field<float,0x98>();
        // COMISS/JB skips unordered as well as less-than.
        if (static_cast<float>(static_cast<std::int32_t>(mode->Quiet_Frames)) >= threshold) {
            Play_Tactical_Environment_UF(engine::modes::Manager_Field<void,0x0>(), 0);
        }
    }
    if (mode->Countdown > 0) --mode->Countdown;
    if (mode->Bombing_Runs != nullptr) {
        const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        const auto* runs = mode->Bombing_Runs; // Reloaded after the call, as in the original.
        if (runs->Enabled != 0 && player >= 0 && player < runs->Count && runs->Records[player].Active == 1) {
            mode->Quiet_Frames = 0;
        }
    }
    if (mode->Bombardment != nullptr) {
        const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if (static_cast<std::uint8_t>(reimpl::original<std::uint32_t (*)(void*, std::int32_t)>(
                0x1405289e0)(mode->Bombardment, player)) == 1) {
            mode->Quiet_Frames = 0;
        }
    }
    if (mode->Victory != nullptr) {
        for (std::int32_t index = 0; index < Player_Count_ACG(); ++index) {
            auto* player = static_cast<Player_ACG*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
            if (player != nullptr) {
                leaf::Flag_Lookup_Or_Tail_V_Entry(mode->Victory, 0x11, player->Id);
            }
        }
    }
    // Rule 15: the tail callee is void, reads RCX only, and no path sets a return value.
    Update_Game_Mode_ACD(self);
}
REIMPL_REPLACE(0x1403bb440, leaf::Update_Land_Mode_ACG);

void Update_Space_Mode_ACG(void* self, std::int32_t /*frame*/) {
    auto* mode = static_cast<Space_Mode_ACG*>(self);
    if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) != 0) {
        Update_Cinematic_State_ABI(engine::camera::Motion_Field<void,0x0>());
    }
    for (auto* node = mode->Coordinators->Next; node != mode->Coordinators; node = node->Next) {
        if (node->Coordinator != nullptr) {
            // 140527dd0 reads RCX only; the original's EDX=frame is unused.
            Prune_Coordinator_Lists_LA(node->Coordinator);
            const auto player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if (node->Player_Id == player &&
                tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()) == 0) {
                *engine::graphics::Radar_Field<std::uint8_t,0x4ec>() = engine::calculation::Coordinator_Eligibility(node->Coordinator);
            }
        }
    }
    Initialize_Cache_Buffers_TW(engine::pathfinding::Get_Space_Pathfinder());
    ++mode->Quiet_Frames;
    if (*audio::Music_Field<std::int32_t,0xc>() == 7) {
        const float threshold = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                                *audio::Audio_Constants_Field<float,0x9c>();
        if (static_cast<float>(static_cast<std::int32_t>(mode->Quiet_Frames)) >= threshold) {
            Play_Tactical_Environment_UF(engine::modes::Manager_Field<void,0x0>(), 0);
        }
    }
    if (mode->Countdown > 0) --mode->Countdown;
    if (mode->Victory != nullptr) {
        for (std::int32_t index = 0; index < Player_Count_ACG(); ++index) {
            auto* player = static_cast<Player_ACG*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
            if (player != nullptr) {
                leaf::Flag_Lookup_Or_Tail_V_Entry(mode->Victory, 0x11, player->Id);
            }
        }
    }
    // Rule 15: void base update, RCX only; the restored EDX=frame is unused.
    Update_Game_Mode_ACD(self);
}
REIMPL_REPLACE(0x1404d95a0, leaf::Update_Space_Mode_ACG);

void Set_IME_Editbox_Text_ACG(void* self, const void* text) {
    auto* editbox = static_cast<IME_Editbox_ACG*>(self);
    const auto* value = static_cast<const game_stl::WString*>(text);
    Clear_Short_Vector_Mark_Dirty(&editbox->Text_Buffer);
    Complete_IME_Composition_ACE(self, *engine::ime::State_Alias<void*>(engine::ime::Shared_State().Window), 0);
    editbox->First_Visible_Character = 0;
    Update_Hook_Origin_KW(self, 0, 1);
    std::uint32_t index = 0;
    if (value->Size != 0) {
        do {
            // R8=0 is unused by 1401f4fa0; reload the string's storage and
            // size after each character callback, preserving aliasing.
            Handle_Editbox_Character_ACA(self, static_cast<std::uint64_t>(value->c_str()[index]));
            ++index;
        } while (static_cast<std::uint64_t>(index) < value->Size);
    }
    // GUIGadgetIMEEditboxClass slot 27 (+d8), implementation 1401f69c0:
    // RCX only. Both its return paths leave residual RAX (rule 15), as does
    // the base slot implementation 1401e6c90; this text setter is void.
    using Refresh_Text = void (*)(void*);
    reinterpret_cast<Refresh_Text>(editbox->Vtable[27])(self);
}
REIMPL_REPLACE(0x1401f7130, leaf::Set_IME_Editbox_Text_ACG);

} // namespace leaf
