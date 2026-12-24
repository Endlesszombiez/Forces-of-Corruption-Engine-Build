#include "game/render/particle_sampling.hpp"
#include "game/foundation/random_state.hpp"
#include "game/render/irradiance.hpp"
#include "game/render/render_state.hpp"
// Leaf group kb: ready-retry routines whose direct callees are recovered (or runtime helpers).
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists every assigned address and whether it was done or skipped.

#include "core/hook.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/statics/static_templates.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

// Global function of leaf_jw.cpp (0x140197980): flushes the staged SH irradiance terms.
// It takes no parameters and has external linkage.
void Accumulate_Staged_SH_Irradiance();

namespace {

// .rdata float constants are written by their bit patterns so that they are exact.
float Float_From_Bits(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

// cvttss2si: truncation to int32. NaN and out-of-range values give the integer indefinite
// value 0x80000000.
constexpr std::int32_t kIntegerIndefinite = static_cast<std::int32_t>(0x80000000u);

std::int32_t Truncate_Float_To_Int32(float value) {
    if (value >= -2147483648.0f && value < 2147483648.0f) {
        return static_cast<std::int32_t>(value);
    }
    return kIntegerIndefinite;
}

// ucomiss against zero with `je` taken on equal and on unordered: true only for a value that
// is neither zero nor NaN.
bool Ordered_Nonzero(float value) {
    return value != 0.0f && !std::isnan(value);
}

// ---- Record layouts shared by the routines below -----------------------------------------

// Element of the owner's array at +0xc8 (stride 0x70).
struct Phase_Element {
    std::uint8_t Pad_00[0x3c];
    float Weight_3c;       // compared with zero by the active-count routine
    float Gate_40;         // nonzero (and not NaN) selects the scaled step
    std::uint8_t Pad_44[0x10];
    float Rate_54;         // multiplies Weight_3c to form the step
    float Phase_58;        // accumulated phase, wrapped by 2*pi
    std::uint16_t Level_5c;
    std::uint16_t Level_5e;
    std::uint8_t Pad_60[0x0c];
    std::uint8_t Mirror_6c;  // inverts the level when the state's mirror flag is set
    std::uint8_t Pad_6d[0x01];
    std::uint8_t Active_6e;  // activation flag toggled by the active-count routine
    std::uint8_t Pad_6f;
};
static_assert(sizeof(Phase_Element) == 0x70);
static_assert(offsetof(Phase_Element, Weight_3c) == 0x3c);
static_assert(offsetof(Phase_Element, Gate_40) == 0x40);
static_assert(offsetof(Phase_Element, Rate_54) == 0x54);
static_assert(offsetof(Phase_Element, Phase_58) == 0x58);
static_assert(offsetof(Phase_Element, Level_5c) == 0x5c);
static_assert(offsetof(Phase_Element, Level_5e) == 0x5e);
static_assert(offsetof(Phase_Element, Mirror_6c) == 0x6c);
static_assert(offsetof(Phase_Element, Active_6e) == 0x6e);

// State object at +0x118 of the owner.
struct Phase_State {
    std::uint8_t Pad_000[0x7c4];
    float Table_7c4[32];     // 32-entry table; the interpolation reads entries i and i+1
    std::uint8_t Pad_844[0x20];
    float Scale_864;
    std::uint8_t Mirror_868; // bool
    std::uint8_t Pad_869[0x07];
    std::int32_t Gain_870;
    std::uint8_t Pad_874[0x0b];
    std::uint8_t Enabled_87f;
};
static_assert(offsetof(Phase_State, Table_7c4) == 0x7c4);
static_assert(offsetof(Phase_State, Scale_864) == 0x864);
static_assert(offsetof(Phase_State, Mirror_868) == 0x868);
static_assert(offsetof(Phase_State, Gain_870) == 0x870);
static_assert(offsetof(Phase_State, Enabled_87f) == 0x87f);

struct Phase_Owner {
    std::uint8_t Pad_00[0xc8];
    Phase_Element* Elements_c8;
    std::uint8_t Pad_d0[0x28];
    std::int32_t Accumulator_f8;
    std::uint8_t Pad_fc[0x04];
    void* Slot_Source_100;   // passed to 0x140173400 (slot lookup) with index 0
    std::uint8_t Pad_108[0x10];
    Phase_State* State_118;
    std::uint8_t Pad_120[0xd4];
    std::int32_t Count_1f4;
};
static_assert(offsetof(Phase_Owner, Elements_c8) == 0xc8);
static_assert(offsetof(Phase_Owner, Accumulator_f8) == 0xf8);
static_assert(offsetof(Phase_Owner, Slot_Source_100) == 0x100);
static_assert(offsetof(Phase_Owner, State_118) == 0x118);
static_assert(offsetof(Phase_Owner, Count_1f4) == 0x1f4);

// Record of five game strings (0x14007b520).
struct Text_Block {
    std::uint8_t Pad_00[0x10];
    statics::GameString Text_10;
    statics::GameString Text_30;
    statics::GameString Text_50;
    statics::GameString Text_70;
    statics::GameString Text_90;
};
static_assert(offsetof(Text_Block, Text_10) == 0x10);
static_assert(offsetof(Text_Block, Text_90) == 0x90);

// Record cleared by 0x140168470.
struct Record_Reset {
    std::uint8_t Pad_00[0xc8];
    void* Buffer_c8;
    std::uint8_t Pad_d0[0x18];
    std::uint64_t Pair_e8;
    std::uint64_t Pair_f0;
    std::uint8_t Pad_f8[0x1f4 - 0xf8];
    std::int32_t Counter_1f4;
    std::uint8_t Pad_1f8[0x270 - 0x1f8];
    std::uint64_t Value_270;
    std::uint64_t Copy_278;
    std::uint8_t Pad_280[0x08];
    void* Buffer_288;
    std::uint8_t Pad_290[0x08];
    void* Object_298;        // 0x48-byte object whose destructor is tiny::Do_Nothing
};
static_assert(offsetof(Record_Reset, Buffer_c8) == 0xc8);
static_assert(offsetof(Record_Reset, Pair_e8) == 0xe8);
static_assert(offsetof(Record_Reset, Counter_1f4) == 0x1f4);
static_assert(offsetof(Record_Reset, Value_270) == 0x270);
static_assert(offsetof(Record_Reset, Copy_278) == 0x278);
static_assert(offsetof(Record_Reset, Buffer_288) == 0x288);
static_assert(offsetof(Record_Reset, Object_298) == 0x298);

// ---- 0x14007b520: clears five game strings ----------------------------------------------
// Tidies Text_90, Text_70, Text_50, Text_30, Text_10 in that order (each frees its buffer
// when capacity is at least 16, then resets size 0, capacity 15 and the first byte).

void Clear_Five_Game_Strings(void* self_void) {
    auto* self = static_cast<Text_Block*>(self_void);
    statics::Tidy_Game_String(&self->Text_90);
    statics::Tidy_Game_String(&self->Text_70);
    statics::Tidy_Game_String(&self->Text_50);
    statics::Tidy_Game_String(&self->Text_30);
    statics::Tidy_Game_String(&self->Text_10);
}

REIMPL_REPLACE(0x14007b520, Clear_Five_Game_Strings);


// ---- 0x14016b830: advances the phase of one element and stores its level -----------------
// The float constants are the .rdata values read from the image: 31.0, 1.0, 2*pi, 2^-14 (as
// bits 0x38800100), 1.0, 1/(2*pi) (0x3e22f983) and 256/(2*pi) (0x4222f983). The random
// state is the 32-bit linear congruential generator at 0x140a13e20 (multiplier 0x41c64e6d,
// increment 0xbdf). Every product and sum keeps the original single-precision order.

void Advance_Phase_Element(void* self_void, std::int32_t index) {
    auto* self = static_cast<Phase_Owner*>(self_void);
    Phase_Element* element = &self->Elements_c8[index];
    Phase_State* state = self->State_118;

    const float two_pi = Float_From_Bits(0x40c90fdbu);
    const float scale_by_turns = Float_From_Bits(0x3e22f983u);
    const float scale_to_levels = Float_From_Bits(0x4222f983u);
    const float noise_scale = Float_From_Bits(0x38800100u);

    const float gate = element->Gate_40;
    float step = 0.0f;
    if (Ordered_Nonzero(gate)) {
        step = element->Rate_54 * element->Weight_3c;
    }
    step = step * 31.0f;

    // Linear interpolation of the 32-entry table over the step (table ends are clamped).
    const std::int32_t slot = Truncate_Float_To_Int32(step);
    float shape;
    if (slot > 0) {
        if (slot < 0x1f) {
            const float fraction = step - static_cast<float>(slot);
            shape = (1.0f - fraction) * state->Table_7c4[slot] + fraction * state->Table_7c4[slot + 1];
        } else {
            shape = state->Table_7c4[31];
        }
    } else {
        shape = state->Table_7c4[0];
    }
    shape = shape * two_pi;
    if (Ordered_Nonzero(gate)) {
        shape = shape * gate;
    }

    // Advance the generator: seed = seed * 0x41c64e6d + 0xbdf (mod 2^32).
    std::uint32_t* seed_slot = foundation::Free_Random_State_Field<std::uint32_t>();
    const std::uint32_t seed = *seed_slot * 0x41c64e6du + 0xbdfu;
    *seed_slot = seed;

    const float scale = state->Scale_864;
    const std::uint32_t random_bits = (seed >> 10) & 0x7fffu;
    float wobble = static_cast<float>(static_cast<std::int32_t>(random_bits));
    wobble = wobble * scale;
    wobble = wobble * noise_scale;
    wobble = wobble - scale;
    wobble = wobble + 1.0f;

    float amount = wobble * shape;
    amount = amount + element->Phase_58;
    element->Phase_58 = amount;
    if (amount >= two_pi) {
        const std::int32_t turns = Truncate_Float_To_Int32(amount * scale_by_turns);
        amount = amount - static_cast<float>(turns) * two_pi;
        element->Phase_58 = amount;
    }

    const float angle_levels = amount * scale_to_levels;
    std::int32_t level = Truncate_Float_To_Int32(angle_levels);
    if (state->Mirror_868 != 0 && element->Mirror_6c != 0) {
        level = static_cast<std::int32_t>(0xffu - static_cast<std::uint32_t>(level));
    }
    if (level < 0) {
        level = 0;
    } else if (level > 0xff) {
        level = 0xff;
    }
    const auto product = static_cast<std::uint32_t>(level) * static_cast<std::uint32_t>(state->Gain_870);
    element->Level_5c = static_cast<std::uint16_t>(level);
    element->Level_5e = static_cast<std::uint16_t>(product);
}

REIMPL_REPLACE(0x14016b830, Advance_Phase_Element);


}  // namespace

// Entry points called by reimpl::call forwarders in leaf_ht and leaf_ag (declared in leaf_api_kb.hpp).
namespace leaf {

// ---- 0x140168470: releases the owned buffers of a record ---------------------------------
// The two buffer deletes are made with the game's sized delete, but rdx is not set before the
// first one (it holds the caller's value); the delete ignores its size argument, so 0 is
// passed. The object at +0x298 is destroyed by tiny::Do_Nothing (`ret 0`), which has no
// effect, so that call is not made.


// ---- 0x140163c40: moves the active-element count toward a slot-driven target -------------
// The target is the slot value clamped to [0, 1], scaled by the element count and rounded
// away from zero (ceil for non-negative products, trunc otherwise). The difference from the
// accumulator is applied by activating (positive) or deactivating (negative) elements in
// order, and the accumulator then absorbs the number of elements whose weight is not
// positive (activation) or is positive (deactivation).

// ---- 0x140197520: flushes the staged SH irradiance terms, then returns the global ------
// Calls the parameterless 0x140197980 (leaf_jw), then returns the address of the global at
// 0x140a70410 (lea rax, [rip + ...]).

void* Flush_Staged_SH_Irradiance_Global() {
    return engine::graphics::Fill_Irradiance();
}

REIMPL_REPLACE(0x140197520, Flush_Staged_SH_Irradiance_Global);

}  // namespace

namespace leaf { void Clear_Five_Strings_LH(void* self) { ::Clear_Five_Game_Strings(self); } } // 0x14007b520

namespace engine::graphics {
void Advance_Particle_Phase(void* particles,std::int32_t index){Advance_Phase_Element(particles,index);}
}
