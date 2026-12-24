// Leaf group ia: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// describe what each routine does. Routines whose callees, globals or return
// contracts could not be confirmed are listed in REPORT.txt, not written here.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"

namespace {

// ---- 0x14004a340 ------------------------------------------------------------
// Original name unknown. Writes a pair (int32 at +0, float at +4) into the
// output. The int32 is the source's int at +0x48. The float is the source's
// float at +0x4c, combined with scale * unit, where unit is the float returned
// by 0x14025b880 (called with the pointer at +0x28, dl = 0, r8b = 1; that
// callee returns a float in xmm0 although Ghidra shows it as void). When the byte at +0x58 is clear the two are added, otherwise
// subtracted. The routine returns its output pointer (rax = rdi).
struct Scaled_Pair_Source_Ia {
    std::uint8_t pad_0000[0x28];
    void* object_28;
    std::uint8_t pad_0030[0x48 - 0x30];
    std::int32_t value_48;
    float value_4c;
    std::uint8_t pad_0050[0x58 - 0x50];
    std::uint8_t flag_58;
};
static_assert(offsetof(Scaled_Pair_Source_Ia, object_28) == 0x28);
static_assert(offsetof(Scaled_Pair_Source_Ia, value_48) == 0x48);
static_assert(offsetof(Scaled_Pair_Source_Ia, value_4c) == 0x4c);
static_assert(offsetof(Scaled_Pair_Source_Ia, flag_58) == 0x58);

struct Scaled_Pair_Out_Ia {
    std::int32_t first_0;
    float second_4;
};
static_assert(sizeof(Scaled_Pair_Out_Ia) == 8);

Scaled_Pair_Out_Ia* Fill_Scaled_Pair(void* source_raw, Scaled_Pair_Out_Ia* out, std::int32_t scale) {
    auto* source = static_cast<Scaled_Pair_Source_Ia*>(source_raw);
    // The unit comes from the first call, before any field is read.
    const float unit = static_cast<float>(leaf::Field_Over_Probe_Ratio(source->object_28, std::uint8_t{0}, std::uint8_t{1}));
    const std::uint8_t flag = source->flag_58;
    const float base = source->value_4c;
    out->first_0 = source->value_48;
    const float scaled = static_cast<float>(scale) * unit;
    if (flag != 0) {
        out->second_4 = base - scaled;
    } else {
        out->second_4 = scaled + base;
    }
    return out;
}
REIMPL_REPLACE(0x14004a340, Fill_Scaled_Pair);

// ---- 0x14007da50 ------------------------------------------------------------
// Original name unknown. Removes the first element equal to value from a
// pointer-sized vector whose begin is at +0x30 and end at +0x38. The tail is
// moved down by one element with memmove (0x14076bd80) and the end pointer
// drops by 8. Returns false when no element matches.
struct Pointer_Vector_Ia {
    std::uint8_t pad_0000[0x30];
    std::uintptr_t* begin_30;
    std::uintptr_t* end_38;
};
static_assert(offsetof(Pointer_Vector_Ia, begin_30) == 0x30);
static_assert(offsetof(Pointer_Vector_Ia, end_38) == 0x38);

bool Erase_First_Pointer_Match(void* self_raw, std::uintptr_t value) {
    auto* self = static_cast<Pointer_Vector_Ia*>(self_raw);
    std::uintptr_t* cursor = self->begin_30;
    std::uintptr_t* const end = self->end_38;
    while (cursor != end) {
        if (*cursor == value) {
            std::uintptr_t* next = cursor + 1;
            foundation::Move_Bytes( cursor, next,
                                static_cast<std::size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(next)));
            self->end_38 = end - 1;
            return true;
        }
        ++cursor;
    }
    return false;
}
REIMPL_REPLACE(0x14007da50, Erase_First_Pointer_Match);

}  // namespace
