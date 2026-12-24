#include "game/render/global_colors.hpp"
// Leaf group hs: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// describe what each routine does. Routines whose callees have no public
// header or whose return contract is unclear are listed in REPORT.txt, not
// written here.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// ---- 0x14003f860 ------------------------------------------------------------
// Original name unknown. rcx is overwritten before any read, so the only
// parameter is rdx. Returns the address of one of four globals:
//   null object                 -> 0x140a617b8
//   object byte at +0x6e == 1   -> 0x140a61770
//   otherwise, with f = the float from 0x140385a70 (leaf::Clamp_Field_28_By_Value):
//     f >= 0.66f                -> 0x140a61790
//     f >= 0.33f                -> 0x140a617d8
//     else (also NaN)           -> 0x140a617a8
// The original tests with comiss/jb and jae, so NaN falls through to the
// last global, which the negated comparisons below reproduce.
struct Band_Object_6e {
    std::uint8_t pad_0000[0x6e];
    std::uint8_t flag_6e;
};
static_assert(offsetof(Band_Object_6e, flag_6e) == 0x6e);

void* Pick_Band_Global_By_Factor(std::uintptr_t, void* object) {
    if (object == nullptr) {
        return engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Health_Unavailable);
    }
    if (static_cast<Band_Object_6e*>(object)->flag_6e == 1) {
        return engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Health_Disabled);
    }
    const float factor = leaf::Clamp_Field_28_By_Value(object);
    return engine::graphics::Health_Color_For_Factor(factor);
}
REIMPL_REPLACE(0x14003f860, Pick_Band_Global_By_Factor);

// ---- 0x14010c0e0 and 0x14010c260 --------------------------------------------
// Original names unknown. Two ordering predicates over objects in rcx and
// rdx. The "rank" of an object is the number of non-null pointers among its
// fields at +0x80 and +0xa8 (0, 1 or 2). 0x14010c0e0 returns
// rank(first) > rank(second) (seta); 0x14010c260 returns
// rank(first) < rank(second) (setb). Both return a bool in al.
struct Ranked_Object {
    std::uint8_t pad_0000[0x80];
    void* field_80;
    std::uint8_t pad_0088[0x20];
    void* field_a8;
};
static_assert(offsetof(Ranked_Object, field_80) == 0x80);
static_assert(offsetof(Ranked_Object, field_a8) == 0xa8);

std::uint32_t Nonnull_Field_Rank(void* object) {
    const auto* ranked = static_cast<Ranked_Object*>(object);
    return (ranked->field_80 != nullptr ? 1u : 0u) + (ranked->field_a8 != nullptr ? 1u : 0u);
}

bool Rank_Is_Greater(void* first, void* second) {
    return Nonnull_Field_Rank(first) > Nonnull_Field_Rank(second);
}
REIMPL_REPLACE(0x14010c0e0, Rank_Is_Greater);

bool Rank_Is_Less(void* first, void* second) {
    return Nonnull_Field_Rank(first) < Nonnull_Field_Rank(second);
}
REIMPL_REPLACE(0x14010c260, Rank_Is_Less);

}  // namespace
