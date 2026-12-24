#include "player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "core/hook.hpp"
#include <cstdint>

namespace engine::graphics {
// ---- Palette of 26 RGBA slots built from byte colours ------------------------------
// Each slot (16 bytes, slot k at offset 0x10 * k) is first set to one (Float4_Set_One),
// then overwritten with its byte colour through Float4_From_Byte_Args (each byte / 255).
// Every slot is written by the colour pass, so the one-fill pass has no visible effect.
// Returns the object.



namespace {

// Byte colours (red, green, blue, alpha) of slots 0 to 25.
constexpr std::uint8_t kPaletteBytes[26][4] = {
    {0x00, 0x00, 0x00, 0xff}, {0xff, 0xff, 0xff, 0xff}, {0xdf, 0x00, 0x00, 0xff},
    {0xdf, 0x6f, 0x00, 0xff}, {0xdf, 0xdf, 0x00, 0xff}, {0x00, 0xdf, 0x00, 0xff},
    {0x00, 0xdf, 0xdf, 0xff}, {0x00, 0x00, 0xdf, 0xff}, {0xdf, 0x00, 0xdf, 0xff},
    {0x60, 0x60, 0x60, 0xff}, {0xff, 0x00, 0x00, 0xff}, {0xff, 0x7f, 0x00, 0xff},
    {0xff, 0xff, 0x00, 0xff}, {0x00, 0xff, 0x00, 0xff}, {0x00, 0xff, 0xff, 0xff},
    {0x00, 0x00, 0xff, 0xff}, {0xff, 0x00, 0xff, 0xff}, {0x80, 0x80, 0x80, 0xff},
    {0xbf, 0x00, 0x00, 0xff}, {0xbf, 0x5f, 0x00, 0xff}, {0xbf, 0xbf, 0x00, 0xff},
    {0x00, 0xbf, 0x00, 0xff}, {0x00, 0xbf, 0xbf, 0xff}, {0x00, 0x00, 0xbf, 0xff},
    {0xbf, 0x00, 0xbf, 0xff}, {0x40, 0x40, 0x40, 0xff},
};

}  // namespace

Color_Palette* Build_Color_Palette(Color_Palette* self) {
    for (int slot = 0; slot < 26; ++slot) {
        Float4_Set_One(self->Slot[slot]);
    }
    for (int slot = 0; slot < 26; ++slot) {
        const std::uint8_t* colour = kPaletteBytes[slot];
        leaf_f::Float4_From_Byte_Args(self->Slot[slot], colour[0], colour[1], colour[2], colour[3]);
    }
    return self;
}

REIMPL_REPLACE(0x1401fdda0, engine::graphics::Build_Color_Palette);


namespace {
Color_Palette& Palette() {
    // Native CRT synchronization and trivial array lifetime own all state.
    static Color_Palette palette = [] {
        Color_Palette value;
        Build_Color_Palette(&value);
        return value;
    }();
    return palette;
}
}
float* Palette_Color(std::int32_t index) {
    return static_cast<float*>(Element16_At(&Palette(), index));
}
std::int32_t Initialize_Color_Palette() {
    (void)Palette();
    return 0;
}
REIMPL_REPLACE(0x140014270, engine::graphics::Initialize_Color_Palette);

// ---- 0x1400f5c90: pick a 16-byte entry by a float threshold ----------------
// The value selects an index (5 for >= 1.0, 1 for >= 0.6, 4 for >= 0.4, 2 for
// > 0, else 9; comparisons use jb, so NaN falls through to 9). The entry at
// 0x140a7bca0 + index * 16 is copied to out, which is returned.
float* Pick_Palette_Color_By_Factor(float* out, float value) {
    std::int32_t index;
    if (!(value >= 1.0f)) {          // 0x3f800000
        if (!(value >= 0.6f)) {      // 0x3f19999a
            if (!(value >= 0.4f)) {  // 0x3ecccccd
                index = (value > 0.0f) ? 2 : 9;
            } else {
                index = 4;
            }
        } else {
            index = 1;
        }
    } else {
        index = 5;
    }
    // Element16_At (0x1401fe0d0): base + index * 16.
    const auto* entry = Palette_Color(index);
    Float4_Copy(out, entry);
    return out;
}
REIMPL_REPLACE(0x1400f5c90, engine::graphics::Pick_Palette_Color_By_Factor);

}
