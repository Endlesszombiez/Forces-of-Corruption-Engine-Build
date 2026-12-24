#pragma once
#include "game/gameobject/go_c/go_c.hpp"
#include <type_traits>

namespace gameobject {
// Keep each recovered pointer signature over the existing position owner.
template<class Result, class Output>
inline Result Position_With_Type_Offset(void* object, Output output) {
    static_assert(std::is_pointer_v<Result> && std::is_pointer_v<Output>);
    return static_cast<Result>(static_cast<void*>(Get_Position_With_Type_Offset(
        static_cast<GameObjectClass*>(object),
        static_cast<float*>(static_cast<void*>(output)))));
}
}

