#pragma once
#include <cstdint>
#include <type_traits>
namespace engine::simulation {
// Optional development observer. A lookup may consume zero or several
// steps. Report the value before access, never advance the stream here.
using Random_Access_Observer = void (*)(std::uint32_t, std::uint32_t) noexcept;
inline thread_local Random_Access_Observer random_observer = nullptr;
inline thread_local std::uint32_t updating_object = 0xffffffffu;
// Shared deterministic stream. Separate from free/effect RNG state.
std::uint32_t& Random_State() noexcept;
void Seed_From_Mode_Manager(const void* manager) noexcept;
template<class T=std::uint32_t>T* Random_State_Field() noexcept {
 if constexpr(!std::is_void_v<T>)static_assert(sizeof(T)<=sizeof(std::uint32_t));
 return reinterpret_cast<T*>(&Random_State());
}
}
