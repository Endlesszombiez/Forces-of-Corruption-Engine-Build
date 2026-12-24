#include "global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>

namespace engine::graphics {
namespace {
// Four bytes read at +0, +4, +8 and +0xc (0x140106b80).
struct Byte_Quad_Source {
    std::uint8_t A_00;
    std::uint8_t Pad_01[3];
    std::uint8_t B_04;
    std::uint8_t Pad_05[3];
    std::uint8_t C_08;
    std::uint8_t Pad_09[3];
    std::uint8_t D_0c;
};
static_assert(offsetof(Byte_Quad_Source, B_04) == 0x4);
static_assert(offsetof(Byte_Quad_Source, C_08) == 0x8);
static_assert(offsetof(Byte_Quad_Source, D_0c) == 0xc);

}
// 0x140106b80. Original name unknown. Passes the four bytes at +0, +4, +8 and
// +0xc of the object to Float4_From_Byte_Args, with the float block at
// 0x140a62310 as the output. The callee is void, so nothing is returned.
void Set_Tutorial_Color_From_Bytes(void* self) {
    auto* source = static_cast<Byte_Quad_Source*>(self);
    leaf_f::Float4_From_Byte_Args(engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text), source->A_00, source->B_04,
                                  source->C_08, source->D_0c);
}
REIMPL_REPLACE(0x140106b80, Set_Tutorial_Color_From_Bytes);

}
