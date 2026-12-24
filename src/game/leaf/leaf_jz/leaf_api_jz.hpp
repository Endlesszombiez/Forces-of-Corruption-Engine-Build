#pragma once

// Entry points of this group's routines that other groups may call. Object parameters
// are untyped; the definitions in leaf_jz.cpp cast them to their own layouts.

#include <cstdint>
#include <type_traits>

namespace leaf {
void* Concat_Two_Pieces_String_JZ(void*,std::uintptr_t,std::uintptr_t,const char*,std::uint64_t,const char*,std::uint64_t);

// Entry of 0x1402408c0 (leaf_jq.cpp, anonymous namespace): leaf_jq.cpp appends the
// wrapper at its end. Used by the tail jump of 0x140220eb0.
bool Find_Dword_Key_And_Detach_Entry(void* self, std::uint32_t key, void* object);

// Entries of this group that other groups call (their callers use reimpl::call; the
// orchestrator rewrites them). Object parameters are untyped; see leaf_jz.cpp.
std::uintptr_t Find_Dword_Key_Or_Return_Self_JZ(void* unused, void* self, void* object, std::uint32_t key);  // 0x140220eb0
void* Move_Element_Range_JZ(void* array, std::int32_t dst, std::int32_t src, std::int32_t count);  // 0x14032a420
void* Copy_String_Vector_Record_JZ(void* unused, void* destination, const void* source);  // 0x140341250

// Callers written for reimpl::call pass these arguments as pointers or as integers;
// the adapter converts each to the entry's parameter type.
namespace jz_detail {
template <class T>
inline void* As_Pointer(T value) {
    if constexpr (std::is_pointer_v<T>) {
        return const_cast<void*>(static_cast<const void*>(value));
    } else {
        return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
    }
}
}  // namespace jz_detail

template <class A, class B, class C, class K>
inline std::uintptr_t Find_Dword_Key_Or_Return_Self_JZ_Call(A unused, B self, C object, K key) {
    return Find_Dword_Key_Or_Return_Self_JZ(jz_detail::As_Pointer(unused), jz_detail::As_Pointer(self),
                                            jz_detail::As_Pointer(object), static_cast<std::uint32_t>(key));
}

}  // namespace leaf
