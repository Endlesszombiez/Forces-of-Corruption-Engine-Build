#pragma once
#include <cstdint>
#include <type_traits>
struct IDirect3D9;
struct IDirect3DDevice9;

namespace engine::graphics {
// One engine-owned COM reference in each slot. Access is serialized on the
// render thread by the caller, as are D3D9 creation, reset and destruction.
IDirect3D9** Api_Storage() noexcept;
IDirect3DDevice9** Device_Storage() noexcept;
IDirect3DDevice9* Device() noexcept;
// Typed views retain the recovered source ABI while moving its storage out of
// the original image. New code should use Device() and the lifecycle functions.
template<class T> T* Device_Field() noexcept {
    static_assert(sizeof(T)==sizeof(void*) && (std::is_pointer_v<T> || std::is_same_v<T,std::uint64_t>));
    return reinterpret_cast<T*>(Device_Storage());
}
template<class T> T* Api_Field() noexcept {
    static_assert(sizeof(T)==sizeof(void*) && std::is_pointer_v<T>);
    return reinterpret_cast<T*>(Api_Storage());
}
}
