#include "color_components.hpp"
#include "core/hook.hpp"
#include <cstring>

namespace {
void Store_Byte_As_Unit_Float(float* out, std::uint8_t value) {
    *out = static_cast<float>(value) / engine::graphics::Color_Channel_Divisor;
}
void Set_Component(void* color, std::size_t offset, std::uint8_t value) {
    const float component = static_cast<float>(value) / engine::graphics::Color_Channel_Divisor;
    std::memcpy(static_cast<std::uint8_t*>(color) + offset, &component, sizeof(component));
}
}
namespace engine::graphics {
void Set_Color_Green(void* color, std::uint8_t value) { Set_Component(color, 4, value); }
void Set_Color_Blue(void* color, std::uint8_t value) { Set_Component(color, 8, value); }
void Set_Color_Alpha(void* color, std::uint8_t value) { Set_Component(color, 12, value); }
}
namespace leaf {
void Store_Byte_As_Unit_Float_LO_Entry(float* out, std::uint8_t value) {
    Store_Byte_As_Unit_Float(out, value);
}
}
REIMPL_REPLACE(0x1401f9530, Store_Byte_As_Unit_Float);
REIMPL_REPLACE(0x1401f9550, engine::graphics::Set_Color_Green);
REIMPL_REPLACE(0x1401f9570, engine::graphics::Set_Color_Blue);
REIMPL_REPLACE(0x1401f9590, engine::graphics::Set_Color_Alpha);
