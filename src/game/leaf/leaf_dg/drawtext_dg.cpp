#include "game/render/draw_text.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include <cstddef>
#include <cstdint>

namespace leaf_dg {
namespace {

// DrawTextClass fields touched by the functions in this file.
struct DrawTextClass {
    std::uint8_t Unknown00[0x60];
    std::int32_t Field60;
    std::int32_t Field64;
};
static_assert(offsetof(DrawTextClass, Field60) == 0x60);
static_assert(offsetof(DrawTextClass, Field64) == 0x64);

// Slot 17. Returns (float)this->+0x64 / (float)helper(), where the helper at
// 0x14025e930 takes no arguments (it ignores rcx) and returns an int32 in eax.
float DrawTextClass_Get_Ratio_Field64(DrawTextClass* self) {return engine::graphics::Draw_Text_Height(self);}
REIMPL_REPLACE(0x14025b690, DrawTextClass_Get_Ratio_Field64);

// Slot 16. Same as slot 17 with the field at +0x60 and the helper at 0x14025e960.
float DrawTextClass_Get_Ratio_Field60(DrawTextClass* self) {return engine::graphics::Draw_Text_Width(self);}
REIMPL_REPLACE(0x14025ba30, DrawTextClass_Get_Ratio_Field60);

}  // namespace
}  // namespace leaf_dg
