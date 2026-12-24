#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace tiny {
template<std::ptrdiff_t Offset> bool Qword_Field_Nonzero(const void* self);
}

namespace players {
// Preserve each recovered call signature over the existing shared predicate.
template<class Result, class Receiver>
inline Result Control_Source_Present(Receiver receiver) {
    static_assert(std::is_same_v<Result, bool> || std::is_same_v<Result, std::uint8_t>);
    static_assert(std::is_same_v<Receiver, void*> || std::is_same_v<Receiver, const void*>);
    return static_cast<Result>(tiny::Qword_Field_Nonzero<0x360>(receiver));
}
}

