#pragma once
#include "game/statics/tiny_templates.hpp"
#include <type_traits>
namespace engine::graphics {
// alScene's borrowed root pointer; the established tiny owner reads +0x208.
// Preserve the original non-null scene precondition and pointer/raw-bit returns.
template<class T=void*> T Scene_Root(const void* scene){
 const auto value=tiny::Get_Qword_Field<0x208>(scene);
 if constexpr(std::is_pointer_v<T>)return reinterpret_cast<T>(value);
 else return static_cast<T>(value);
}
}
