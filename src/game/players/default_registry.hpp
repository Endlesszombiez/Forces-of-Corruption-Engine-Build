#pragma once
#include "game/players/registry_access.hpp"
namespace players {
void* Default_Storage() noexcept;
int Initialize_Default_Registry();
void Shutdown_Default_Registry();
template<class T,std::size_t Offset=0>T* Default_Field() noexcept {
 static_assert(Offset<kRegistryBytes);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Default_Storage())+Offset);
}
}
