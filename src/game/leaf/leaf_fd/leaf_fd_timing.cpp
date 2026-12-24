#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/io/random_history.hpp"
#include "game/io/logging.hpp"
// Leaf group fd: frame-window samplers, the float accumulator, keyed lookups and
// the progress fraction of a frame window. Original names are unknown for all of
// them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

namespace leaf_fd {
namespace {

// Integer arithmetic that wraps as the original's 32-bit instructions do.
std::int32_t Wrapping_Add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

std::int32_t Wrapping_Sub(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

// The frame source is the object whose pointer is the global at 0x140b15418; its
// int at +0x10 is the current frame. The global reads as 0 while it is null.
struct Frame_Source {
    std::uint8_t Unknown00[0x10];
    std::int32_t Frame_10;
};
static_assert(offsetof(Frame_Source, Frame_10) == 0x10);

std::int32_t Current_Frame_Value() {
    Frame_Source* source = *engine::modes::Manager_Field<Frame_Source*,0x38>();
    return source != nullptr ? source->Frame_10 : 0;
}

// ---- 0x14027c2f0 -----------------------------------------------------------
// Original name unknown. Frame-window sampler A. Each call counts itself at +4.
// The window start time is at +0x4c (zero means no window yet). With no window,
// the start becomes this call's time and the window base at +0x48 is copied from
// the counter at +0, not from +4 as later windows are; the original does this,
// so it is kept. When more than 1000 units have passed since the window start,
// the calls since the base go to +0x40 and a new window starts at the current
// count.
struct Frame_Window_A {
    std::int32_t Counter_00;
    std::int32_t Calls_04;
    std::uint8_t Unknown08[0x38];
    std::int32_t Window_Calls_40;
    std::uint8_t Unknown44[0x4];
    std::int32_t Window_Base_48;
    std::int32_t Window_Time_4C;
};
static_assert(offsetof(Frame_Window_A, Calls_04) == 0x04);
static_assert(offsetof(Frame_Window_A, Window_Calls_40) == 0x40);
static_assert(offsetof(Frame_Window_A, Window_Base_48) == 0x48);
static_assert(offsetof(Frame_Window_A, Window_Time_4C) == 0x4c);
static_assert(sizeof(Frame_Window_A) == 0x50);

void Sample_Frame_Window_A(void* self_void, std::int32_t time) {
 engine::simulation::Sample_Render_Frame(self_void,time);
}

// ---- 0x14027c330 -----------------------------------------------------------
// Original name unknown. Adds the argument, read as an unsigned count of
// thousandths, to the float at +0xb09c: value = (float)count / 1000.0f + value.
// The 1000.0 divisor is the float constant at 0x1408007f8.
struct Thousandths_Accumulator {
    std::uint8_t Unknown00[0xb09c];
    float Seconds_B09C;
};
static_assert(offsetof(Thousandths_Accumulator, Seconds_B09C) == 0xb09c);

void Add_Thousandths_To_Seconds(void* self_void, std::uint32_t thousandths) {
 engine::simulation::Add_Render_Cost(self_void,thousandths);
}

// ---- 0x14027c360 -----------------------------------------------------------
// Original name unknown. Frame-window sampler B, the same window rule as sampler
// A with its own fields (counter at +0, window base at +0x38, window time at
// +0x3c, last window length at +0x1c). It sets the flag byte at +0x14 and, when
// the debug-log global at 0x140a7c080 is set, writes a "Frame %d" line for the
// new counter through 0x140214a70. Here the base is copied from the new counter.
// The tail call's return value is not modelled: the caller ignores it.
struct Frame_Window_B {
    std::int32_t Counter_00;
    std::uint8_t Unknown04[0x10];
    std::uint8_t Dirty_14;
    std::uint8_t Unknown15[0x7];
    std::int32_t Window_Calls_1C;
    std::uint8_t Unknown20[0x18];
    std::int32_t Window_Base_38;
    std::int32_t Window_Time_3C;
};
static_assert(offsetof(Frame_Window_B, Dirty_14) == 0x14);
static_assert(offsetof(Frame_Window_B, Window_Calls_1C) == 0x1c);
static_assert(offsetof(Frame_Window_B, Window_Base_38) == 0x38);
static_assert(offsetof(Frame_Window_B, Window_Time_3C) == 0x3c);
static_assert(sizeof(Frame_Window_B) == 0x40);

void Sample_Frame_Window_B_And_Log(void* self_void, std::int32_t time) {
 engine::simulation::Sample_Simulation_Frame(self_void,time);
}

// ---- 0x14027cea0 -----------------------------------------------------------
// Original name unknown. Compares the key with the current index that 0x140294a70
// returns for the global object at 0x140a16fd0. When they are equal the dword at
// +0x40 is returned; otherwise the dword at +4 of the 8-byte pair at index key of
// the table at +0xc78 (the index is sign-extended, as in the original).
struct Index_Pair {
    std::uint32_t Unknown00;
    std::uint32_t Value_04;
};
static_assert(sizeof(Index_Pair) == 8);

struct Current_Index_Owner {
    std::uint8_t Unknown00[0x40];
    std::uint32_t Default_40;
    std::uint8_t Unknown44[0xc78 - 0x44];
    Index_Pair* Pairs_C78;
};
static_assert(offsetof(Current_Index_Owner, Default_40) == 0x40);
static_assert(offsetof(Current_Index_Owner, Pairs_C78) == 0xc78);

std::uint32_t Lookup_Pair_Value_Or_Default(void* self_void, std::int32_t key) {
 return engine::simulation::Player_FPS(self_void,key);
}

// ---- 0x14027cef0 -----------------------------------------------------------
// Original name unknown. A one-entry cache at +0xb0a0 (value) and +0xb0a4 (key),
// backed by a 256-entry table of 12-byte entries at +0x54. A key equal to the
// cached key returns the cached value. Otherwise the entry for the key's low
// byte is used: its key at +0 must be neither 0xffffffff nor differ from the
// key; then its value at +4 is returned. Otherwise 0.
struct Keyed_Entry {
    std::uint32_t Key_00;
    std::uint32_t Value_04;
    std::uint32_t Unknown08;
};
static_assert(sizeof(Keyed_Entry) == 12);

struct Keyed_Table_Owner {
    std::uint8_t Unknown00[0x54];
    Keyed_Entry Entries_54[256];
    std::uint8_t Unknown0C54[0xb0a0 - 0xc54];
    std::uint32_t Cached_Value_B0A0;
    std::uint32_t Cached_Key_B0A4;
};
static_assert(offsetof(Keyed_Table_Owner, Entries_54) == 0x54);
static_assert(offsetof(Keyed_Table_Owner, Cached_Value_B0A0) == 0xb0a0);
static_assert(offsetof(Keyed_Table_Owner, Cached_Key_B0A4) == 0xb0a4);

std::uint32_t Find_Keyed_Value(void* self_void, std::uint32_t key) {
    auto* self = static_cast<Keyed_Table_Owner*>(self_void);
    if (key == self->Cached_Key_B0A4) {
        return self->Cached_Value_B0A0;
    }
    const Keyed_Entry& entry = self->Entries_54[key & 0xffu];
    if (entry.Key_00 != 0xffffffffu && entry.Key_00 == key) {
        return entry.Value_04;
    }
    return 0;
}

// ---- 0x1402814e0 and 0x140285d70 -------------------------------------------
// Frame-window state shared by the two routines below: the window start frame at
// +0x47c and the window span at +0x480.
struct Frame_Window_State {
    std::uint8_t Unknown00[0x47c];
    std::int32_t Start_47C;
    std::int32_t Span_480;
};
static_assert(offsetof(Frame_Window_State, Start_47C) == 0x47c);
static_assert(offsetof(Frame_Window_State, Span_480) == 0x480);

// ---- 0x1402814e0 -----------------------------------------------------------
// Original name unknown. Returns 0 when the marker pointer is null. Otherwise,
// when the span is positive and the current frame is before start + span, returns
// (frame - start) / span as a float. In every other case it returns 1.0.
float Window_Progress_Fraction(void* self_void, const void* marker) {
    if (marker == nullptr) {
        return 0.0f;
    }
    auto* self = static_cast<Frame_Window_State*>(self_void);
    const std::int32_t span = self->Span_480;
    if (span > 0) {
        const std::int32_t frame = Current_Frame_Value();
        const std::int32_t end = Wrapping_Add(self->Start_47C, span);
        if (frame < end) {
            return static_cast<float>(Wrapping_Sub(frame, self->Start_47C)) / static_cast<float>(span);
        }
    }
    return 1.0f;
}

// ---- 0x140285d70 -----------------------------------------------------------
// Original name unknown. When the source pointer and its inner pointer at +0x20
// are both set, the window start becomes the current frame (+0x47c) and the span
// (+0x480) becomes the result of 0x14022f9c0 for the product of the global int at
// 0x140b0a340 and the float at +0x54 of the inner object. Otherwise nothing.
struct Scaled_Inner {
    std::uint8_t Unknown00[0x54];
    float Scale_54;
};
static_assert(offsetof(Scaled_Inner, Scale_54) == 0x54);

struct Scaled_Source {
    std::uint8_t Unknown00[0x20];
    Scaled_Inner* Inner_20;
};
static_assert(offsetof(Scaled_Source, Inner_20) == 0x20);

void Set_Window_Start_And_Span(void* self_void, const void* source_void) {
    if (source_void == nullptr) {
        return;
    }
    const auto* source = static_cast<const Scaled_Source*>(source_void);
    const Scaled_Inner* inner = source->Inner_20;
    if (inner == nullptr) {
        return;
    }
    auto* self = static_cast<Frame_Window_State*>(self_void);
    self->Start_47C = Current_Frame_Value();
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * inner->Scale_54;
    self->Span_480 = leaf::Round_Float_To_Int(scale);
}

}  // namespace
}  // namespace leaf_fd

REIMPL_REPLACE(0x14027c2f0, leaf_fd::Sample_Frame_Window_A);
REIMPL_REPLACE(0x14027c330, leaf_fd::Add_Thousandths_To_Seconds);
REIMPL_REPLACE(0x14027c360, leaf_fd::Sample_Frame_Window_B_And_Log);
REIMPL_REPLACE(0x14027cea0, leaf_fd::Lookup_Pair_Value_Or_Default);
REIMPL_REPLACE(0x14027cef0, leaf_fd::Find_Keyed_Value);
REIMPL_REPLACE(0x1402814e0, leaf_fd::Window_Progress_Fraction);
REIMPL_REPLACE(0x140285d70, leaf_fd::Set_Window_Start_And_Span);
