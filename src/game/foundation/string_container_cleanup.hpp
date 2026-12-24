#pragma once
#include <cstddef>
#include <cstdint>
namespace foundation {
struct StringTreeLinks {
    StringTreeLinks *Left,*Parent,*Right;
    std::uint8_t Color,IsNil;
    std::uint8_t Padding[6];
};
static_assert(sizeof(StringTreeLinks)==0x20 && offsetof(StringTreeLinks,IsNil)==0x19);
// Payload has an eight-byte prefix followed by the recovered string layout.
void Destroy_Value_String8(void* value) noexcept;
void Erase_String_Tree_Storage(void* node,std::size_t value_offset,std::size_t node_size) noexcept;
void Erase_String_Tree50(void* tree,void* allocator,void* node) noexcept;
// Trivial payloads are borrowed; only the node allocation is owned.
void Erase_Trivial_Tree_Storage(void* node,std::size_t node_size) noexcept;
// Frees non-head nodes; caller must restore head links when retaining the list.
void Free_String_List38(void* allocator,void* head) noexcept;
void Tidy_Trivial_Vector12(void* vector) noexcept;
}
