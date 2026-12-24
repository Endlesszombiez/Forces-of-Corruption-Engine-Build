#pragma once
#include <cstdint>
#include <type_traits>

#include "game/statics/tiny_templates.hpp"

namespace engine::lua {
// Preserve the caller's pointer or integer type over the shared borrowed getter.
template<class Result>
inline Result Wrapped_Object_Value(void* wrapper) {
    static_assert(std::is_pointer_v<Result> || std::is_same_v<Result, std::uintptr_t>);
    static_assert(sizeof(Result) == sizeof(std::uint64_t));
    const auto value = tiny::Get_Qword_Field<0x60>(wrapper);
    if constexpr (std::is_pointer_v<Result>) {
        return reinterpret_cast<Result>(value);
    } else {
        return static_cast<Result>(value);
    }
}
}  // namespace engine::lua
