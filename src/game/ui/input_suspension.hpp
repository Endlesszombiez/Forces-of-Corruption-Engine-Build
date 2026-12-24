#pragma once
#include <cstdint>
namespace engine::ui {
// Cinematic input suspension and radar visibility use the same nested count.
std::int32_t& Input_Disable_Count();
template<class T=std::int32_t> T* Input_Disable_Count_Field() {
 static_assert(sizeof(T)==4);return reinterpret_cast<T*>(&Input_Disable_Count());
}
}
