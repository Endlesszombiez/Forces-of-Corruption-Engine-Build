#pragma once
#include <cstdint>
#include <span>
#include <type_traits>
namespace engine::ai {
struct Perception_Token_Descriptor{const char* Name;std::uintptr_t Identity;};
std::span<const Perception_Token_Descriptor> Perception_Token_Descriptors() noexcept;
std::int32_t& Perception_Token_Slot(std::uintptr_t);
bool Initialize_Perception_Token_Ids();
void Reset_Perception_Token_Ids() noexcept;
template<class T,std::uintptr_t Identity>T* Perception_Token_Field(){if constexpr(!std::is_void_v<T>)static_assert(sizeof(T)==4);return reinterpret_cast<T*>(&Perception_Token_Slot(Identity));}
}
