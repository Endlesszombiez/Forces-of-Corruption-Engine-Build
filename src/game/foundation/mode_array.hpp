#pragma once
#include <cstddef>
#include <cstdint>
namespace foundation {
// Recovered value/pointer array shared by display enumeration and its consumers.
struct Mode_Array {
    std::uint32_t Kind,Padding;
    void* Data;
    std::uint32_t Stride,Count,Capacity,Tail;
};
static_assert(sizeof(Mode_Array)==0x20 && offsetof(Mode_Array,Data)==8 && offsetof(Mode_Array,Capacity)==0x18);
void* Initialize_Mode_Array(void* self,std::int32_t kind,std::int32_t stride) noexcept;
void Destroy_Mode_Array(void* self) noexcept;
void* Mode_Array_Element(void* self,std::uint32_t index) noexcept;
bool Mode_Array_Contains(void* self,const void* value) noexcept;
std::uint32_t Append_Mode_Array(void* self,std::uintptr_t value) noexcept;
}
