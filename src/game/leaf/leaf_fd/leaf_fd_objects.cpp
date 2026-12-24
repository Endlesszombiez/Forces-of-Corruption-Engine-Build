#include "game/players/credit_queues.hpp"
#include "game/video/playback.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/tutorial_state.hpp"
// Leaf group fd: owned-object release, capped counter, mode scale and the
// logged-window predicate. Original names are unknown for all of them; the
// names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"

namespace leaf_fd {
namespace {

// ---- 0x1402857f0 -----------------------------------------------------------
// Original name unknown. Releases the object at +0x3a0 (a 0xb8-byte object,
// destroyed by 0x140496830 and freed with the sized operator delete), clears the
// pointer, and sets the byte at +0x400 to 1 and the dword at +0x3fc to 0. When the
// pointer at +0x360 is set, 0x1404b0a10 is called on it first with the second
// argument (rdx) unchanged; that routine reads rdx. 0x140496830 does not read rdx.
struct Owned_Object_Owner {
    std::uint8_t Unknown00[0x360];
    void* Pointer_360;
    std::uint8_t Unknown368[0x3a0 - 0x368];
    void* Owned_3A0;
    std::uint8_t Unknown3A8[0x3fc - 0x3a8];
    std::int32_t Value_3FC;
    std::uint8_t Flag_400;
};
static_assert(offsetof(Owned_Object_Owner, Pointer_360) == 0x360);
static_assert(offsetof(Owned_Object_Owner, Owned_3A0) == 0x3a0);
static_assert(offsetof(Owned_Object_Owner, Value_3FC) == 0x3fc);
static_assert(offsetof(Owned_Object_Owner, Flag_400) == 0x400);

void Release_Owned_Object_3A0(void* self,void* argument) {engine::players::credits::Release_Player(self,argument);}

// ---- 0x14028a9e0 -----------------------------------------------------------
// Original name unknown. Increments the counter at +0x80. A value of 0x3ffffe is
// first raised to 0x3fffff, so the counter never passes 0x3fffff.
struct Capped_Counter_Owner {
    std::uint8_t Unknown00[0x80];
    std::int32_t Counter_80;
};
static_assert(offsetof(Capped_Counter_Owner, Counter_80) == 0x80);

// Returns eax as the original leaves it: the value before the increment
// (after the 0x3ffffe -> 0x3fffff step); a caller tail-jumps here.
std::uint32_t Increment_Capped_Counter_80(void* self_void) {
    auto* self = static_cast<Capped_Counter_Owner*>(self_void);
    std::int32_t value = self->Counter_80;
    if (value == 0x3ffffe) {
        value = 0x3fffff;
    }
    self->Counter_80 = static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 1u);
    return static_cast<std::uint32_t>(value);
}

// ---- 0x14028aaf0 -----------------------------------------------------------
// Original name unknown. Returns a float chosen by the mode at +0xb8: 0.5 for mode
// 0, 2.0 for mode 2, and 1.0 for any other mode. The three values are the float
// constants in .rdata: 0.5f at 0x1408007c0, 2.0f at 0x1408007d4, 1.0f at 0x1407ffaf8.
struct Mode_Owner {
    std::uint8_t Unknown00[0xb8];
    std::int32_t Mode_B8;
};
static_assert(offsetof(Mode_Owner, Mode_B8) == 0xb8);

float Scale_Factor_By_Mode(void* self_void) {
    const auto* self = static_cast<const Mode_Owner*>(self_void);
    switch (self->Mode_B8) {
        case 0:
            return 0.5f;
        case 2:
            return 2.0f;
        default:
            return 1.0f;
    }
}

// ---- 0x14028bc10 -----------------------------------------------------------
// Original name unknown. Returns false unless the byte at 0x140b30470 is zero, the
// mode at +0x18 is outside 1 to 4 or equal to 3, and the byte at 0x140b15af8 is
// set. In that case it calls 0x1402d2790 on the global at 0x140b27dc0 and returns
// the result of 0x14044d920 with the string at 0x140b306dd, the second argument,
// 0, the callback at 0x14028ba60, and the bool arguments true and false.
struct Mode_18_Owner {
    std::uint8_t Unknown00[0x18];
    std::int32_t Mode_18;
};
static_assert(offsetof(Mode_18_Owner, Mode_18) == 0x18);

bool Log_Mode_Window_Or_False(void* self_void, std::uint64_t argument) {
    if (*engine::tutorial::Field<std::uint8_t>(0x120) != 0) {
        return false;
    }
    auto* self = static_cast<Mode_18_Owner*>(self_void);
    const std::int32_t mode = self->Mode_18;
    const bool mode_outside_1_to_4 = ((static_cast<std::uint32_t>(mode) - 1u) & ~3u) != 0;
    if (!mode_outside_1_to_4 && mode != 3) {
        return false;
    }
    if (*engine::config::Game_Constants_Field<std::uint8_t,0x2f8>() == 0) {
        return false;
    }
    leaf::Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
    return leaf::Play_Movie_WI(engine::video::Field<void,0x140b306dd>(), reinterpret_cast<const char*>(argument), std::uint8_t{0},
                               reinterpret_cast<void (*)()>(reimpl::at<void>(0x14028ba60)), std::uint8_t{1},
                               std::uint8_t{0});
}

}  // namespace
}  // namespace leaf_fd

REIMPL_REPLACE(0x1402857f0, leaf_fd::Release_Owned_Object_3A0);
REIMPL_REPLACE(0x14028a9e0, leaf_fd::Increment_Capped_Counter_80);
REIMPL_REPLACE(0x14028aaf0, leaf_fd::Scale_Factor_By_Mode);
REIMPL_REPLACE(0x14028bc10, leaf_fd::Log_Mode_Window_Or_False);
namespace leaf { std::uint32_t Increment_Capped_Counter_80(void* self) { return leaf_fd::Increment_Capped_Counter_80(self); } }  // 0x14028a9e0
