#pragma once
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <type_traits>
namespace engine::lua {
// Recovered signed-int32 -> nonowning script pointer map. The common storage
// lifecycle only touches links/buckets; signed lookup/insertion stay in JK/QJ/KU.
foundation::IdentityMap& Instance_Registry();
const foundation::IdentityMap* Peek_Instance_Registry() noexcept;
int Initialize_Instance_Registry();
void Destroy_Instance_Registry() noexcept;
template<class T,std::size_t Offset=0> T* Instance_Registry_Field(){
    if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=sizeof(foundation::IdentityMap));
    return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Instance_Registry())+Offset);
}
}
