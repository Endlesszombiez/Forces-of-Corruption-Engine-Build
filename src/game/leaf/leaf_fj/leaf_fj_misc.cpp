#include "game/render/scene_render_settings.hpp"
#include "game/render/render_state.hpp"
// Leaf group fj: a 12-byte entry copy from two arrays, a store of three
// globals into a float triple, and a two-global float store that tail-calls
// leaf_bi's update routine. Original names are unknown for all of them; the
// names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf_fj {
namespace {

// Three-dword element copied verbatim by 0x1401885d0 (12-byte stride).
struct Int3 {
    std::int32_t Value[3];
};
static_assert(sizeof(Int3) == 12);

// The routine reads two Int3 array pointers from this object, at +0xc0 and
// +0xd8. The fields between them are not touched by this routine.
struct Int3PairOwner {
    std::uint8_t Unknown00[0xc0];
    Int3* First_C0;
    std::uint8_t UnknownC8[0x10];
    Int3* Second_D8;
};
static_assert(offsetof(Int3PairOwner, First_C0) == 0xc0);
static_assert(offsetof(Int3PairOwner, Second_D8) == 0xd8);

// ---- 0x1401885d0 -----------------------------------------------------------
// Original name unknown. Copies entry `index` of the array at +0xc0 to out_a
// and entry `index` of the array at +0xd8 to out_b. Each output is checked for
// null on its own; a null output skips its copy and that array is not read.
// The index is sign-extended from its 32-bit argument and is not bounds
// checked.
void Copy_Int3_Pair_Entries(void* self, std::int32_t index, Int3* out_a, Int3* out_b) {
    auto* owner = static_cast<Int3PairOwner*>(self);
    if (out_a != nullptr) {
        *out_a = owner->First_C0[index];
    }
    if (out_b != nullptr) {
        *out_b = owner->Second_D8[index];
    }
}

// ---- 0x140196a00 -----------------------------------------------------------
// Original name unknown. Writes the three floats at the writable globals
// 0x140a12b30, 0x140a12b34 and 0x140a12b38 into the vector at out, in that
// order; a null out returns at once. The globals live in .data, so their
// values are read at run time rather than written as literals.
struct Float3 {
    float Value[3];
};
static_assert(sizeof(Float3) == 12);

void Store_Global_Float3(Float3* out) {
 engine::graphics::Get_Scene_Background(out?out->Value:nullptr);
}

// ---- 0x140196bc0 -----------------------------------------------------------
// Original name unknown. Stores the two float arguments (xmm0, xmm1) into the
// writable globals 0x140a7032c and 0x140a7036c, then tail-jumps to 0x140197f10.
// That target is leaf_bi's Update_Depth_Range_Coefficients, which overwrites
// xmm0 and xmm1 before reading them and takes no arguments, so the tail jump
// passes nothing through. It returns void, so this routine does too.


}  // namespace
}  // namespace leaf_fj

REIMPL_REPLACE(0x1401885d0, leaf_fj::Copy_Int3_Pair_Entries);


namespace leaf {
void Copy_Int3_Pair_Entries(void* self, std::int32_t index, void* out_a, void* out_b) {  // 0x1401885d0
    leaf_fj::Copy_Int3_Pair_Entries(self, index, static_cast<leaf_fj::Int3*>(out_a), static_cast<leaf_fj::Int3*>(out_b));
}
}  // namespace leaf
