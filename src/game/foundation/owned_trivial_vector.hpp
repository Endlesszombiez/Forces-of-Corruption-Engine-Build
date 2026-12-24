#pragma once
#include "game/foundation/trivial_vector_storage.hpp"
#include <cstddef>

namespace foundation {
// Native lifetime for the recovered 0x18-byte trivial-element array layout.
template<class T>
class OwnedTrivialVector {
public:
    OwnedTrivialVector() noexcept = default;
    virtual ~OwnedTrivialVector() { Clear(); }
    OwnedTrivialVector(const OwnedTrivialVector&) = delete;
    OwnedTrivialVector& operator=(const OwnedTrivialVector&) = delete;
    void Clear() noexcept { resize_trivial_vector(Storage(),0,false,false); }
    void Append(const T& value) { append_trivial_vector(Storage(),value); }
    int Count() const noexcept { return ActiveCount; }
    T& operator[](int index) noexcept { return Vector[index]; }
    const T& operator[](int index) const noexcept { return Vector[index]; }
    DynamicVectorClass<T>* Storage() noexcept { return reinterpret_cast<DynamicVectorClass<T>*>(this); }
    T* Vector = nullptr;
    int ActiveCount = 0;
    int VectorMax : 31 = 0;
    int IsAllocated : 1 = 0;
};
static_assert(sizeof(OwnedTrivialVector<int>) == 0x18);
static_assert(offsetof(OwnedTrivialVector<int>,Vector) == 8);
static_assert(offsetof(OwnedTrivialVector<int>,ActiveCount) == 0x10);
}  // namespace foundation
