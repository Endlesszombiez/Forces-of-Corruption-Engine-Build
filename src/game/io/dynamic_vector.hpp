#pragma once
// Westwood-lineage DynamicVectorClass<T>: vtable, element array, active
// count and a 31-bit capacity sharing a word with an allocation flag.
#include <cstdint>

template <class T>
class DynamicVectorClass {
public:
    int Count() const noexcept { return ActiveCount; }
    T& operator[](int index) noexcept { return Vector[index]; }
    const T& operator[](int index) const noexcept { return Vector[index]; }

    // Layout only; methods are original code until DynamicVectorClass is recovered.
    void* VTable;
    T* Vector;
    int ActiveCount;
    int VectorMax : 31;
    int IsAllocated : 1;
};
static_assert(sizeof(DynamicVectorClass<int>) == 0x18);
