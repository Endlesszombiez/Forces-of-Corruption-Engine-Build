#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include <cstddef>
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <vector>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace leaf {
namespace {
// Original names unknown. These are game records, not STL member replacements.
struct WeatherLoop {
    std::string Name;
    std::uint8_t Gap[0x58 - 0x20];
    std::vector<std::string> Sounds[3];
};
static_assert(offsetof(WeatherLoop, Sounds) == 0x58);
static_assert(sizeof(std::vector<std::string>) == 0x18);
struct StoryTextRecord {
    game_stl::String Key;
    game_stl::WString Text;
    std::uint32_t Id;
    std::uint8_t Flag;
    std::uint8_t Gap[3];
    std::uint32_t Value;
};
static_assert(offsetof(StoryTextRecord, Text) == 0x20);
static_assert(offsetof(StoryTextRecord, Id) == 0x40);
static_assert(offsetof(StoryTextRecord, Flag) == 0x44);
static_assert(offsetof(StoryTextRecord, Value) == 0x48);
static_assert(sizeof(StoryTextRecord) == 0x50);
struct StoryObject { std::uint8_t Prefix[0x58]; std::int32_t OwnerIndex; };
struct BattlePlayer { std::uint8_t Prefix[0x68]; std::string* Name; };
static_assert(offsetof(StoryObject, OwnerIndex) == 0x58);
static_assert(offsetof(BattlePlayer, Name) == 0x68);
void Battle_Event(void* self, void* planet, void* player, bool won, std::int32_t space,
                  const char* format) {
    const auto* owner = static_cast<BattlePlayer*>(player);
    leaf::Log_Format_JL(format, owner->Name->c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, won ? 0x13 : 0x14, player, &space, planet);
    if (won && planet && player == leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>()) &&
        !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        leaf::Remove_Object_Mode_Name_Pair_CC(engine::tutorial::Field<void>(0x0), planet,
                           static_cast<std::uint8_t>(space == 0));
    }
}
}
void Fade_Out_Weather_Loop(void*, void* loop_object) {
    auto* loop = static_cast<WeatherLoop*>(loop_object);
    if (!loop) return;
    // Original adds the three truncated 32-bit counts before its signed test.
    const std::uint32_t total = static_cast<std::uint32_t>(loop->Sounds[2].size()) +
        static_cast<std::uint32_t>(loop->Sounds[1].size()) +
        static_cast<std::uint32_t>(loop->Sounds[0].size());
    if (static_cast<std::int32_t>(total) > 0) {
        Debug_Printf("WeatherAudioManagerClass::Fade_Out_Active_Loop(): %s\012", loop->Name.c_str());
        leaf::Remove_Or_Fade_Audio_UC(audio::Primary_Sound_Manager_Field<void,0x0>(), loop, 5.0f); // .rdata 0x140803520
    }
}
REIMPL_REPLACE(0x140323800, Fade_Out_Weather_Loop);

void* Assign_Story_Text_Record(void* destination, const void* source) {
    auto* self = static_cast<StoryTextRecord*>(destination);
    const auto* other = static_cast<const StoryTextRecord*>(source);
    if (self != other) {
        leaf::Assign_String_TA(&self->Key, other->Key.c_str(), other->Key.Size);
        leaf::Assign_Wide_Text_TC(&self->Text, other->Text.c_str(), other->Text.Size);
    }
    self->Id = other->Id;
    self->Flag = other->Flag;
    self->Value = other->Value;
    return self;
}
REIMPL_REPLACE(0x140326190, Assign_Story_Text_Record);

void Story_Attack_Hardpoint(void* self, const std::string* name) {
    leaf::Log_Format_JL("STORY EVENT - Attack hardpoint %s\015\012", name->c_str());
    std::string copy(*name);
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, 0x28, reinterpret_cast<void *>(std::uintptr_t{0}), &copy, nullptr);
}
REIMPL_REPLACE(0x140326780, Story_Attack_Hardpoint);

void Story_Object_Interaction(void* self, void* target, void* object) {
    if (target && object) {
        const auto* source = static_cast<StoryObject*>(object);
        void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), source->OwnerIndex);
        leaf::Dispatch_Or_Queue_Story_Event_TY(self, 0x31, owner, target, object);
    }
}
REIMPL_REPLACE(0x140327bd0, Story_Object_Interaction);

void Story_Lost_Land_Battle(void* self, void* planet, void* player) {
    Battle_Event(self, planet, player, false, 0, "STORY - %s LOST LAND BATTLE\r\n");
}
REIMPL_REPLACE(0x14032a340, Story_Lost_Land_Battle);
void Story_Lost_Space_Battle(void* self, void* planet, void* player) {
    Battle_Event(self, planet, player, false, 1, "STORY - %s LOST SPACE BATTLE\r\n");
}
REIMPL_REPLACE(0x14032a3b0, Story_Lost_Space_Battle);
void Story_Won_Land_Battle(void* self, void* planet, void* player) {
    Battle_Event(self, planet, player, true, 0, "STORY - %s WON LAND BATTLE\r\n");
}
REIMPL_REPLACE(0x14032f4d0, Story_Won_Land_Battle);
void Story_Won_Space_Battle(void* self, void* planet, void* player) {
    Battle_Event(self, planet, player, true, 1, "STORY - %s WON SPACE BATTLE\r\n");
}
REIMPL_REPLACE(0x14032f570, Story_Won_Space_Battle);
}
