#pragma once
#include "game/foundation/memory.hpp"
#include "game/io/dynamic_vector.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <type_traits>

namespace foundation {
// Shared storage for trivial recovered arrays; preserves their allocation flag.
template<class T>
void resize_trivial_vector(DynamicVectorClass<T>* vector, std::uint32_t capacity, bool activate, bool preserve) {
    static_assert(std::is_trivially_copyable_v<T>);
    constexpr auto maximum = static_cast<unsigned>((std::numeric_limits<int>::max)() >> 1);
    if (capacity > maximum || capacity > (std::numeric_limits<std::size_t>::max)() / sizeof(T))
        throw std::length_error("Dynamic vector capacity exceeded");
    T* old = vector->Vector;
    if (!capacity) {
        if (old) {
            if (vector->IsAllocated) HeapFree(GetProcessHeap(),0,old);
            else Deallocate(old);
            vector->Vector = nullptr;
            vector->VectorMax = vector->ActiveCount = 0;
        }
    } else {
        const auto bytes = static_cast<std::size_t>(capacity)*sizeof(T);
        T* fresh;
        if (vector->IsAllocated) {
            fresh = static_cast<T*>(old ? HeapReAlloc(GetProcessHeap(),0,old,bytes)
                                        : HeapAlloc(GetProcessHeap(),0,bytes));
            if (!fresh) throw std::bad_alloc();
        } else {
            fresh = static_cast<T*>(Allocate(bytes));
            if (old && preserve)
                std::memcpy(fresh,old,static_cast<std::size_t>(std::min(vector->VectorMax,static_cast<int>(capacity)))*sizeof(T));
            Deallocate(old);
        }
        // Allocation failure must leave the previous pointer, count and capacity intact.
        vector->Vector = fresh;
        vector->VectorMax = static_cast<int>(capacity);
        vector->ActiveCount = old ? std::min(vector->ActiveCount,static_cast<int>(capacity)) : 0;
    }
    if (activate) vector->ActiveCount = vector->VectorMax;
}
template<class T>
void append_trivial_vector(DynamicVectorClass<T>* vector, const T& value) {
    // Save before growth so appending an element already in this array is valid.
    const T saved = value;
    if (vector->ActiveCount >= vector->VectorMax) {
        const auto capacity = static_cast<std::uint32_t>(vector->VectorMax);
        const auto growth = std::max(capacity/10,10u);
        resize_trivial_vector(vector,capacity+growth,false,true);
    }
    vector->Vector[vector->ActiveCount++] = saved;
}
}  // namespace foundation
