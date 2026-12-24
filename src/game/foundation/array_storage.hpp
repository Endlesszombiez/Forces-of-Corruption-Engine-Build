#pragma once
#include <cstdint>
#include <type_traits>
namespace foundation {
// Recovered release-layout three-pointer arrays of trivial 2/8-byte values.
// These entries always reallocate; callers implement reserve's capacity guard.
void* Reallocate_Words(void* vector,std::uint64_t capacity);
void* Reallocate_Qwords(void* vector,std::uint64_t capacity);
void Append_Qword(void* vector,std::uint64_t value);
void* Insert_Qword(void* vector,void* position,const std::uint64_t* value);
template<class R> R Reserve_Words_As(void* vector,std::uint64_t capacity){
    void* end=Reallocate_Words(vector,capacity);
    if constexpr(std::is_void_v<R>)return;
    else if constexpr(std::is_pointer_v<R>)return static_cast<R>(end);
    else return reinterpret_cast<std::uintptr_t>(end);
}
template<class R> R Reserve_Qwords_As(void* vector,std::uint64_t capacity){
    void* end=Reallocate_Qwords(vector,capacity);
    if constexpr(std::is_void_v<R>)return;
    else if constexpr(std::is_pointer_v<R>)return static_cast<R>(end);
    else return reinterpret_cast<std::uintptr_t>(end);
}
}
