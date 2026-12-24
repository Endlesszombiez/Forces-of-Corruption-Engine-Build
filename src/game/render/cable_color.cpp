#include "cable_color.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
#include "game/statics/tiny_templates.hpp"
#include "color_conversion.hpp"
#include "game/leaf/leaf_add/leaf_api_add.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Color at +0x1e8 and its packed ARGB at +0x208, from 0x1407e0460.
struct Cable_Color_ADD {
    std::uint8_t Pad[0x1e8]; float Color[4];
    std::uint8_t Pad1f8[0x10]; std::uint32_t Packed;
};
static_assert(offsetof(Cable_Color_ADD,Color)==0x1e8);
static_assert(offsetof(Cable_Color_ADD,Packed)==0x208);
}
namespace leaf {
void Set_Cable_Color_ADD(void* self,const float* color) {
    auto* c=static_cast<Cable_Color_ADD*>(self);
    // Original MOVUPS captures all 16 bytes before storing, including overlap.
    std::memmove(c->Color,color,16);
    std::uint8_t r,g,b,a;
    engine::graphics::Float_Color_To_Bytes(color,&r,&g,&b,&a);
    c->Packed=(((static_cast<std::uint32_t>(a)*256+r)*256+g)*256+b);
    // Native float color has trivial lifetime; no original destructor call.
}
REIMPL_REPLACE(0x1407e0460,leaf::Set_Cable_Color_ADD);

}

namespace {
struct Color_Owner_ADB { std::uint8_t Padding[0x1f8]; std::uint32_t Color[4]; };
static_assert(offsetof(Color_Owner_ADB, Color) == 0x1f8);
}
namespace leaf {
void Set_Color_ADB(void* self, void* color) {
    auto* owner = static_cast<Color_Owner_ADB*>(self);
    std::uint32_t copy[4];
    std::memcpy(copy, color, sizeof copy);
    std::memcpy(owner->Color, copy, sizeof copy);
     // Rule 15, empty color destructor.
}
REIMPL_REPLACE(0x1407e04e0, leaf::Set_Color_ADB);
}

namespace engine::graphics {
void Set_Cable_Scale(void* cable, float value) { tiny::Set_Float_Field<0x20c>(cable, value); }
}
REIMPL_REPLACE(0x1407e0500, engine::graphics::Set_Cable_Scale);
