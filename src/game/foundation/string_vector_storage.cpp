#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/string_vector_storage.hpp"

#include <windows.h>

#include <new>
#include <limits>
#include <stdexcept>
#include <string>

#include "core/hook.hpp"

namespace foundation {
namespace {

using StringVector = DynamicVectorClass<std::string>;

// Element count of an array block: sizeof(std::string) == 0x20 elements plus the cookie.
// Overflow gives SIZE_MAX as in the original.
std::size_t CookieBlockBytes(std::uint32_t count) {
    const std::uint64_t bytes = static_cast<std::uint64_t>(count) * 0x20;
    return bytes > 0xfffffffffffffff7ull ? static_cast<std::size_t>(-1)
                                         : static_cast<std::size_t>(bytes + 8);
}

// Allocates a cookie block and default-constructs `count` strings after the cookie.
// Allocation throws before publishing storage when it fails.
std::string* AllocateStrings(std::uint32_t count) {
    void* block = foundation::Allocate(CookieBlockBytes(count));
    auto* cookie = static_cast<std::uint64_t*>(block);
    *cookie = count;
    auto* strings = reinterpret_cast<std::string*>(cookie + 1);
    for (std::uint32_t i = 0; i < count; ++i) {
        auto* text = reinterpret_cast<game_stl::String*>(strings + i);
        text->Pointer = nullptr; // Original clears the first qword, not just byte 0.
        game_stl::Construct_Empty(text);
    }
    return strings;
}

// Destroys a cookie-prefixed array in reverse order and frees its block.
void DestroyStrings(std::string* strings) {
    auto* cookie = reinterpret_cast<std::uint64_t*>(strings) - 1;
    const std::uint64_t count = *cookie;
    for (std::uint64_t i = count; i > 0; --i) game_stl::Tidy(reinterpret_cast<game_stl::String*>(strings + i - 1));
    foundation::Deallocate(static_cast<void*>(cookie));
}

}  // namespace

void clear_string_vector(StringVector* vector) {
    if (vector->Vector == nullptr) return;
    if (vector->IsAllocated == 0) {
        DestroyStrings(vector->Vector);
    } else {
        // Quirk kept: heap-owned arrays are freed without destroying their strings.
        HeapFree(GetProcessHeap(), 0, vector->Vector);
    }
    vector->VectorMax = 0;
    vector->Vector = nullptr;
    vector->ActiveCount = 0;
}
REIMPL_REPLACE(0x1400674e0, clear_string_vector);

void set_string_vector_capacity(StringVector* vector, std::uint32_t capacity, char set_count,
                                char copy_old) {
    if (capacity > static_cast<unsigned>((std::numeric_limits<int>::max)() >> 1))
        throw std::length_error("String vector capacity exceeded");
    const int new_max = static_cast<int>(capacity);
    if (capacity == 0) {
        clear_string_vector(vector);
    } else {
        std::string* data = vector->Vector;
        if (data == nullptr) {
            if (vector->IsAllocated != 0) {
                // Heap-owned: raw storage, elements are not constructed (as the original).
                data = static_cast<std::string*>(
                    HeapAlloc(GetProcessHeap(), 0, static_cast<std::size_t>(new_max) * 0x20));
            } else {
                data = AllocateStrings(capacity);
            }
            if (!data) throw std::bad_alloc();
            vector->Vector = data;
            vector->VectorMax = new_max & 0x7fffffff;
            vector->ActiveCount = 0;
        } else {
            std::string* fresh;
            if (vector->IsAllocated != 0) {
                // HeapReAlloc keeps the raw bytes; no string is constructed or copied here.
                fresh = static_cast<std::string*>(
                    HeapReAlloc(GetProcessHeap(), 0, data, static_cast<std::size_t>(new_max) * 0x20));
            } else {
                fresh = AllocateStrings(capacity);
                try {
                    if (copy_old != '\0') {
                        int copy = vector->VectorMax;  // old capacity
                        if (new_max < copy) copy = new_max;
                        for (int i = 0; i < copy; ++i) {
                            auto* from = reinterpret_cast<game_stl::String*>(data + i);
                            leaf::Assign_String_TA(fresh + i, from->c_str(), from->Size);
                        }
                    }
                } catch (...) {
                    DestroyStrings(fresh);
                    throw;
                }
                if (data != nullptr) DestroyStrings(data);
            }
            if (!fresh) throw std::bad_alloc();
            vector->Vector = fresh;
            vector->VectorMax = new_max & 0x7fffffff;
            // Active count is clamped to the new capacity (signed comparison).
            if (vector->ActiveCount >= new_max) vector->ActiveCount = new_max;
        }
    }
    if (set_count != '\0') vector->ActiveCount = vector->VectorMax;
}
REIMPL_REPLACE(0x140069970, set_string_vector_capacity);

}  // namespace foundation
