#pragma once
#include "game/foundation/memory.hpp"
#include <limits>
#include <new>
#include <type_traits>
namespace foundation {
template<class T> struct Allocator {
    using value_type=T;
    using is_always_equal=std::true_type;
    Allocator() noexcept=default;
    template<class U> Allocator(const Allocator<U>&) noexcept {}
    T* allocate(std::size_t count){if(count>(std::numeric_limits<std::size_t>::max)()/sizeof(T))throw std::bad_array_new_length();return static_cast<T*>(Allocate(count*sizeof(T)));}
    void deallocate(T* pointer,std::size_t) noexcept {Deallocate(pointer);}
    template<class U> bool operator==(const Allocator<U>&) const noexcept {return true;}
};
}
