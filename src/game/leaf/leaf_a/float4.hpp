#pragma once
#include <cstdint>
// The constructor accepts signed integers without clamping to the byte range.
float* Float4_From_Bytes(float* out, std::int32_t a, std::int32_t b,
                         std::int32_t c, std::int32_t d);

#include <bit>
#include <type_traits>

namespace engine::graphics {
namespace detail {
template<class Signature> struct Color_Construction;
template<class Result, class Destination, class A, class B, class C, class D>
struct Color_Construction<Result (*)(Destination*, A, B, C, D)> {
    static Result Invoke(Destination* out, A a, B b, C c, D d) {
        static_assert(sizeof(A) == 4 && sizeof(B) == 4 && sizeof(C) == 4 && sizeof(D) == 4);
        static_assert(std::is_integral_v<A> && std::is_integral_v<B> &&
                      std::is_integral_v<C> && std::is_integral_v<D>);
        static_assert(std::is_void_v<Result> || std::is_pointer_v<Result>);
        // Recovered unsigned declarations still pass signed 32-bit channel bits.
        auto* result = Float4_From_Bytes(reinterpret_cast<float*>(out),
            std::bit_cast<std::int32_t>(a), std::bit_cast<std::int32_t>(b),
            std::bit_cast<std::int32_t>(c), std::bit_cast<std::int32_t>(d));
        if constexpr (!std::is_void_v<Result>) return reinterpret_cast<Result>(result);
    }
};
}
// Keep each reviewed caller's parameter conversion and pointer result type.
template<class Signature>
inline constexpr Signature Color_Constructor = &detail::Color_Construction<Signature>::Invoke;
}

float* Float4_Set_One(float* out);
float* Float4_Copy(float* dst, const float* src);
float* Float4_Set(float* out, float x, float y, float z, float w);

namespace engine::graphics {
namespace detail {
template<class Signature> struct Color_White_Entry;
template<class Result, class Destination>
struct Color_White_Entry<Result (*)(Destination*)> {
    static Result Invoke(Destination* out) {
        static_assert(std::is_void_v<Result> || std::is_pointer_v<Result>);
        auto* result = Float4_Set_One(reinterpret_cast<float*>(out));
        if constexpr (!std::is_void_v<Result>) return reinterpret_cast<Result>(result);
    }
};
template<class Signature> struct Color_Copy_Entry;
template<class Result, class Destination, class Source>
struct Color_Copy_Entry<Result (*)(Destination*, Source*)> {
    static Result Invoke(Destination* out, Source* source) {
        static_assert(std::is_void_v<Result> || std::is_pointer_v<Result>);
        auto* result = Float4_Copy(reinterpret_cast<float*>(out), reinterpret_cast<const float*>(source));
        if constexpr (!std::is_void_v<Result>) return reinterpret_cast<Result>(result);
    }
};
template<class Signature> struct Color_Set_Entry;
template<class Result, class Destination>
struct Color_Set_Entry<Result (*)(Destination*, float, float, float, float)> {
    static Result Invoke(Destination* out, float x, float y, float z, float w) {
        static_assert(std::is_void_v<Result> || std::is_pointer_v<Result>);
        auto* result = Float4_Set(reinterpret_cast<float*>(out), x, y, z, w);
        if constexpr (!std::is_void_v<Result>) return reinterpret_cast<Result>(result);
    }
};
}
template<class Signature>
inline constexpr Signature Color_White = &detail::Color_White_Entry<Signature>::Invoke;
template<class Signature>
inline constexpr Signature Color_Copy = &detail::Color_Copy_Entry<Signature>::Invoke;
template<class Signature>
inline constexpr Signature Color_Set = &detail::Color_Set_Entry<Signature>::Invoke;
}

namespace leaf_f {
void Float4_From_Byte_Args(float* out, std::uint8_t a, std::uint8_t b, std::uint8_t c, std::uint8_t d);
}
