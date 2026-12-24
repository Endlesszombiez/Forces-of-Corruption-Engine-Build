#pragma once
#include <cstdint>
#include <type_traits>
namespace engine::graphics {
void** Asset_Manager_Storage() noexcept;
void* Initialize_Startup_Asset_Manager();
void Destroy_Startup_Asset_Manager();
template<class T> T* Asset_Manager_Field() noexcept {
    static_assert(sizeof(T)==sizeof(void*) && std::is_pointer_v<T>);
    return reinterpret_cast<T*>(Asset_Manager_Storage());
}
}
