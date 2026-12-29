#pragma once
#include "dynamic_buffers.hpp"
#include "game/statics/msvc_stl.hpp"

namespace engine::graphics {
struct Primitive_Index_Pool {
    game_stl::Vector<Dynamic_Index_Buffer*> Buffers;
    std::int32_t Current;
    std::uint32_t Reserved1c;
    void* Locked;
    std::int32_t Count,End,Offset,Cursor;
};
struct Primitive_Vertex_Pool {
    std::uint32_t Format,Reserved04;
    game_stl::Vector<Dynamic_Vertex_Buffer*> Buffers;
    std::int32_t Current;
    std::uint32_t Reserved24;
    void* Locked;
    std::int32_t Count,End,Offset,Cursor;
};
static_assert(sizeof(Primitive_Index_Pool)==0x38);
static_assert(offsetof(Primitive_Index_Pool,Current)==0x18);
static_assert(offsetof(Primitive_Index_Pool,Locked)==0x20);
static_assert(offsetof(Primitive_Index_Pool,Count)==0x28);
static_assert(offsetof(Primitive_Index_Pool,End)==0x2c);
static_assert(offsetof(Primitive_Index_Pool,Offset)==0x30);
static_assert(offsetof(Primitive_Index_Pool,Cursor)==0x34);
static_assert(sizeof(Primitive_Vertex_Pool)==0x40);
static_assert(offsetof(Primitive_Vertex_Pool,Buffers)==8);
static_assert(offsetof(Primitive_Vertex_Pool,Current)==0x20);
static_assert(offsetof(Primitive_Vertex_Pool,Locked)==0x28);
static_assert(offsetof(Primitive_Vertex_Pool,Count)==0x30);
static_assert(offsetof(Primitive_Vertex_Pool,End)==0x34);
static_assert(offsetof(Primitive_Vertex_Pool,Offset)==0x38);
static_assert(offsetof(Primitive_Vertex_Pool,Cursor)==0x3c);

// Compatibility views for recovered draw routines. Slots are owned engine
// pointers; the small identifiers are field offsets, never image addresses.
void* Primitive_Buffer_Slot(unsigned slot) noexcept;
template<class T,unsigned Slot> T* Primitive_Buffer_Field() noexcept {
    static_assert(Slot==0x48 || Slot==0x50 || Slot==0x60 || Slot==0x68 || Slot==0x70 || Slot==0x78);
    static_assert(sizeof(T)==sizeof(void*));
    return static_cast<T*>(Primitive_Buffer_Slot(Slot));
}
Dynamic_Vertex_Buffer* Primitive_Vertex_24() noexcept;
Dynamic_Vertex_Buffer* Primitive_Vertex_36() noexcept;
Dynamic_Index_Buffer* Primitive_Indices() noexcept;
void Discard_Unused_Indices(const void* source,std::int32_t count) noexcept;
Primitive_Index_Pool* Primitive_Index_Buffers() noexcept;
Primitive_Vertex_Pool* Primitive_Vertex_Buffers_24() noexcept;
Primitive_Vertex_Pool* Primitive_Vertex_Buffers_36() noexcept;
void Initialize_Primitive_Buffers();
void Release_Primitive_Buffers() noexcept;
void Reset_Primitive_Pools() noexcept;
void Reset_Primitive_Buffer_Ranges() noexcept;
void Reset_Primitive_Index_Pool(void* storage) noexcept;
std::uint32_t Lock_Primitive_Indices(std::int32_t count,std::int32_t* index);
void Lock_Primitive_Vertex_24(std::int32_t count,std::int32_t* index);
std::int32_t Lock_Primitive_Vertex_36(std::int32_t count,std::int32_t* index);
std::uint32_t Advance_Primitive_Indices(std::int32_t count,void** output,std::int32_t* offset);
std::uint32_t Advance_Primitive_Vertex_24(std::int32_t count,void** output,std::int32_t* offset);
std::uint32_t Advance_Primitive_Vertex_36(std::int32_t count,void** output,std::int32_t* offset);
HRESULT Unlock_Primitive_Indices() noexcept;
HRESULT Unlock_Primitive_Vertex_24() noexcept;
HRESULT Unlock_Primitive_Vertex_36() noexcept;
void Commit_Primitive_Buffer_Ranges(game_stl::Vector<void*>& listeners,void* argument,
    std::int32_t count24,std::int32_t count36,std::int32_t indices);
}
