#pragma once
#include <windows.h>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
namespace engine::net {
inline constexpr std::size_t kBroadcasterSize=0x250;
using Broadcaster_Mutex_Factory=HANDLE(*)();
// Constructs the recovered members in caller-owned storage. Unknown fields are
// untouched; the process-global backing is separately zero-initialized.
void* Construct_Broadcaster(void*,Broadcaster_Mutex_Factory create=nullptr);
void Destroy_Broadcaster(void*);
void* Broadcaster();
void Release_Broadcaster();
template<class T=void>T* Broadcaster_Field(std::size_t offset=0){
    if constexpr(std::is_void_v<T>){if(offset>=kBroadcasterSize)throw std::out_of_range("Broadcaster offset");}
    else if(offset>kBroadcasterSize || sizeof(T)>kBroadcasterSize-offset)throw std::out_of_range("Broadcaster field");
    return reinterpret_cast<T*>(static_cast<std::byte*>(Broadcaster())+offset);
}
}
