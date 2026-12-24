// Leaf group fs: a pair append to a global array, a float colour pack and a
// one-instruction forward. Original names are unknown for every routine; the
// names describe what each one does.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"

namespace leaf_fs {
namespace {

// ---- 0x14013cfa0 ----------------------------------------------------------
// Original name unknown. Reads four floats at v: x at +0, y at +4, z at +8 and
// w at +0xc. Each is multiplied by 255.0f (the constant at 0x1408054e8) and
// truncated to a 32-bit int with cvttss2si. The low byte of each is packed as
// w << 24 | x << 16 | y << 8 | z, and the packed value is passed to 0x140178470
// (a store of ecx into a global). The routine returns the int from z * 255,
// which is the eax value the original leaves when it jumps to that store.
std::uint64_t Pack_Float4_Bytes_And_Store(const float* v) {
    constexpr float kScale = 255.0f;  // .rdata constant at 0x1408054e8
    const std::int32_t x = _mm_cvttss_si32(_mm_set_ss(v[0] * kScale));
    const std::int32_t y = _mm_cvttss_si32(_mm_set_ss(v[1] * kScale));
    const std::int32_t z = _mm_cvttss_si32(_mm_set_ss(v[2] * kScale));
    const std::int32_t w = _mm_cvttss_si32(_mm_set_ss(v[3] * kScale));
    const auto low_byte = [](std::int32_t value) {
        return static_cast<std::uint32_t>(static_cast<std::uint8_t>(value));
    };
    const std::uint32_t packed = (low_byte(w) << 24) | (low_byte(x) << 16) | (low_byte(y) << 8) | low_byte(z);
    // A tail jump to the store 0x140178470, which leaves rax untouched: the
    // result is eax = z (cvttss2si zero-extends).
    leaf::Set_Render_Global_RW(packed);
    return static_cast<std::uint32_t>(z);
}

// ---- 0x14013daa0 ----------------------------------------------------------
// Original name unknown. A one-instruction jump to 0x140196e20, which copies
// the four floats at v into two global float4s (0x140a12b80 and 0x140a700a8).
void Store_Float4_Into_Globals(const float* v) {
    statics::Set_Two_Global_Float4<0x140a12b80, 0x140a700a8>(v);
}

}  // namespace
}  // namespace leaf_fs

REIMPL_REPLACE(0x14013cfa0, leaf_fs::Pack_Float4_Bytes_And_Store);
REIMPL_REPLACE(0x14013daa0, leaf_fs::Store_Float4_Into_Globals);
