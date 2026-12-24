#pragma once
#include "game/collision/collision_common.hpp"
#include <bit>
#include <type_traits>
namespace players {
namespace detail {
template<class Function>struct Index_Lookup;
// Recovered callers use signed or unsigned 32-bit IDs and typed pointer results.
// The original implementation consumes EDX as signed int32. Keep that bit pattern
// while calling the existing native registry lookup through a compatible thunk.
template<class Result,class Index>struct Index_Lookup<Result(*)(void*,Index)> {
 static Result Call(void* registry,Index index){
  static_assert(std::is_pointer_v<Result>&&std::is_integral_v<Index>&&sizeof(Index)==4);
  return static_cast<Result>(collision::Find_Owner_By_Index(registry,std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(index))));
 }
};
}
template<class Function>constexpr Function Native_Index_Lookup() noexcept{return &detail::Index_Lookup<Function>::Call;}
}
