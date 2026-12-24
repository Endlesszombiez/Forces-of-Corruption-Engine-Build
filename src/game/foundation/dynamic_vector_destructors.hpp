#pragma once
// DynamicVectorClass<T> destructors. Every instantiation of the template has
// its own copy of these two functions in the original (one per element type,
// 157 vtables), all with the same body:
//
//   ~DynamicVectorClass(): installs the instantiation's vtable, then, if an
//   element array exists, frees it (HeapFree on the process heap when bit 31
//   of the capacity word is set, else delete[] of the element array), keeps
//   only bit 31 of the capacity word and clears the array and count.
//
//   scalar deleting destructor: the above, then operator delete(this, 0x18)
//   when bit 0 of the flags is set.
//
// The template parameters say what differs between instantiations:
//   VTable      the instantiation's vtable address.
//   ArrayDelete how delete[] frees the element array:
//               kTrivialElements for element types without a destructor (the
//               original calls operator delete 0x140769c94 directly), or the
//               address of the element type's vector deleting destructor,
//               which the original calls with flags 3.
//   Destructor  (deleting form only) the instantiation's destructor address,
//               used to tell which function is replaced; the deleting form
//               runs the recovered destructor body directly.
// The vector is accessed through the shared layout (game/io/dynamic_vector.hpp);
// the element type itself does not change these bodies.
#include "game/foundation/memory.hpp"
#include <windows.h>

#include <cstdint>

#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"

namespace foundation {

inline constexpr std::uintptr_t kTrivialElements = 0;

using AnyDynamicVector = DynamicVectorClass<void*>;

// Shared storage contract for native tables and recovered table instantiations.
inline void Free_Dynamic_Vector_Storage(AnyDynamicVector* vector,void(*array_delete)(void*)) {
    void* elements = vector->Vector;
    if (elements == nullptr) return;
    if (vector->IsAllocated != 0) {
        HeapFree(GetProcessHeap(), 0, elements);
    } else if (array_delete) {
        array_delete(elements);
    } else {
        foundation::Deallocate(elements);
    }
    vector->VectorMax = 0;
    vector->Vector = nullptr;
    vector->ActiveCount = 0;
}

template <std::uintptr_t VTable, std::uintptr_t ArrayDelete>
void Dynamic_Vector_Destructor(AnyDynamicVector* vector) {
    reimpl::use_original_vtable(vector,VTable);
    if constexpr(ArrayDelete==kTrivialElements)Free_Dynamic_Vector_Storage(vector,nullptr);
    else Free_Dynamic_Vector_Storage(vector,[](void* p){reimpl::call<void*>(ArrayDelete,p,std::uint32_t{3});});
}

template <std::uintptr_t VTable, std::uintptr_t ArrayDelete>
AnyDynamicVector* Dynamic_Vector_Deleting_Destructor(AnyDynamicVector* vector, std::uint32_t flags) {
    Dynamic_Vector_Destructor<VTable, ArrayDelete>(vector);
    if ((flags & 1) != 0) foundation::Deallocate_Sized(vector, std::uint64_t{0x18});
    return vector;
}

}  // namespace foundation

// Registers both destructors of one DynamicVectorClass<T> instantiation.
#define REIMPL_DYNAMIC_VECTOR(destructor_va, deleting_va, vtable, array_delete)                  \
    REIMPL_REPLACE(destructor_va,                                                                \
                   (::foundation::Dynamic_Vector_Destructor<vtable, array_delete>));             \
    REIMPL_REPLACE(deleting_va,                                                                  \
                   (::foundation::Dynamic_Vector_Deleting_Destructor<vtable, array_delete>))
