#pragma once
// The game's MSVC STL (VS2019-era x64) as inlined into game code: std::string
// / std::wstring tidy, std::allocator deallocation with the 4 KiB alignment
// tail, std::vector / std::list layouts. STL helper functions in the
// executable (vector _Tidy, _Destroy_range, list node teardown, uninitialized
// move/copy of records) are game functions like any other: recover them with
// typed records and these helpers. Storage now uses the engine CRT allocator.
// Existing original-CRT blocks must not cross this ownership boundary; full
// original-game interoperability has not been validated.
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>
#include "game/foundation/memory.hpp"

#include "core/hook.hpp"

// std::_Throw_bad_array_new_length (0x1400225f0, leaf_ir).
namespace leaf { void Throw_Bad_Array_New_Length_Entry(); }

namespace game_stl {

// _invalid_parameter_noinfo_noreturn (corrupt aligned block).
[[noreturn]] inline void Invalid_Parameter() {
    _invalid_parameter_noinfo_noreturn();
}

// operator new(size) (0x140769c58).
inline void* Game_New(std::uint64_t bytes) { return foundation::Allocate(bytes); }

// sized operator delete (0x140769c94).
inline void Game_Delete(void* block, std::uint64_t bytes) { foundation::Deallocate_Sized(block, bytes); }

// std::_Deallocate<16>(pointer, bytes): blocks of 4 KiB or more were
// over-allocated by 0x27 bytes for 32-byte alignment and keep the real block
// pointer just before the user pointer. Inlined as
//     cmp rdx, 0x1000; jb ...; mov r8,[rcx-8]; add rdx,0x27; sub rcx,r8;
//     lea rax,[rcx-8]; cmp rax,0x1f; ja <invalid>; mov rcx,r8; call delete
inline void Deallocate_Bytes(void* pointer, std::uint64_t bytes) {
    if (bytes >= 0x1000) {
        void* block = static_cast<void**>(pointer)[-1];
        bytes += 0x27;
        if (static_cast<std::uint64_t>(static_cast<std::uint8_t*>(pointer) - static_cast<std::uint8_t*>(block)) - 8 > 0x1f) {
            Invalid_Parameter();
        }
        pointer = block;
    }
    Game_Delete(pointer, bytes);
}

// std::_Allocate<16>(bytes) for a byte count already computed by the caller
// (inlined as: >= 0x1000 -> padded allocation, aligned, block pointer stored
// at [-8]; 0 -> null; else operator new). Overflow checks of the element
// count stay at the call site (they call 0x1400225f0, length_error).
inline void* Allocate_Bytes(std::uint64_t bytes) {
    if (bytes >= 0x1000) {
        const std::uint64_t padded = bytes + 0x27;
        if (padded <= bytes) throw std::bad_array_new_length();
        auto* block = static_cast<std::uint8_t*>(Game_New(padded));
        if (block == nullptr) Invalid_Parameter();
        auto** aligned = reinterpret_cast<void**>((reinterpret_cast<std::uintptr_t>(block) + 0x27) & ~std::uintptr_t{0x1f});
        aligned[-1] = block;
        return aligned;
    }
    if (bytes == 0) return nullptr;
    return Game_New(bytes);
}

// MSVC std::string (0x20 bytes): small buffer up to 15 chars.
struct String {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
    const char* c_str() const { return Capacity >= 16 ? Pointer : Buffer; }
};
static_assert(sizeof(String) == 0x20);
static_assert(offsetof(String, Size) == 0x10);
static_assert(offsetof(String, Capacity) == 0x18);

// MSVC std::wstring (0x20 bytes): small buffer up to 7 wchar_t.
struct WString {
    union {
        wchar_t Buffer[8];
        wchar_t* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
    const wchar_t* c_str() const { return Capacity >= 8 ? Pointer : Buffer; }
};
static_assert(sizeof(WString) == 0x20);

// std::string::_Tidy_deallocate: frees a heap buffer, then size 0,
// capacity 15, empty small buffer.
inline void Tidy(String* text) {
    if (text->Capacity >= 0x10) Deallocate_Bytes(text->Pointer, text->Capacity + 1);
    text->Size = 0;
    text->Capacity = 0xf;
    text->Buffer[0] = 0;
}

// std::wstring::_Tidy_deallocate (capacity 7 when small).
inline void Tidy(WString* text) {
    if (text->Capacity >= 8) Deallocate_Bytes(text->Pointer, (text->Capacity + 1) * 2);
    text->Size = 0;
    text->Capacity = 7;
    text->Buffer[0] = 0;
}

// Empty-construct a std::string in place (size 0, capacity 15, NUL).
inline void Construct_Empty(String* text) {
    text->Size = 0;
    text->Capacity = 0xf;
    text->Buffer[0] = 0;
}

// MSVC std::vector<T> (first, last, end of storage).
template <typename T>
struct Vector {
    T* First;
    T* Last;
    T* End;
    std::uint64_t size() const { return static_cast<std::uint64_t>(Last - First); }
    std::uint64_t capacity() const { return static_cast<std::uint64_t>(End - First); }
};
static_assert(sizeof(Vector<int>) == 0x18);

// Frees a vector's storage (capacity * sizeof(T) bytes) without destroying
// elements, then clears the three pointers (the end of std::vector::_Tidy).
// The original computes the capacity with a magic-number division for
// strides that are not powers of two; the result is the same.
template <typename T>
inline void Free_Storage(Vector<T>* vector) {
    Deallocate_Bytes(vector->First, vector->capacity() * sizeof(T));
    vector->First = nullptr;
    vector->Last = nullptr;
    vector->End = nullptr;
}

// MSVC std::list node header (next, prev, then the value).
struct ListNode {
    ListNode* Next;
    ListNode* Prev;
};
static_assert(sizeof(ListNode) == 0x10);

// MSVC std::list (sentinel head node pointer, size).
struct List {
    ListNode* Head;
    std::uint64_t Size;
};
static_assert(sizeof(List) == 0x10);

}  // namespace game_stl
