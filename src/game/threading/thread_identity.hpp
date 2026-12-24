#pragma once
#include <cstdint>
namespace engine::threading {
std::uint32_t* Main_Id_Storage();
template<class T> T* Main_Id_Field(){static_assert(sizeof(T)==4);return reinterpret_cast<T*>(Main_Id_Storage());}
}
