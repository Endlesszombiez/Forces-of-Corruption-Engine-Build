#include "game/gameobject/animation_state.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"

namespace gameobject {
std::uint64_t Object_Animation_State_Bits(void* object) {
    const auto* member = reinterpret_cast<const std::uint8_t*>(
        tiny::Get_Qword_Field<0x2a0>(object));
    if (!member) return std::uint64_t{0xffffffffu};
    return static_cast<std::uint32_t>(
        statics::Field_If_Attached_Or_Minus_One<0xc8>(member));
}

std::int32_t Object_Animation_State(void* object) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(Object_Animation_State_Bits(object)));
}

std::uint64_t Object_Animation_State_Raw(void* object, std::uintptr_t, std::uintptr_t, std::uintptr_t) {
    return Object_Animation_State_Bits(object);
}
}


namespace gameobject {
float& Firing_Animation_Blend() noexcept {static float value=0.4f;return value;}
}
