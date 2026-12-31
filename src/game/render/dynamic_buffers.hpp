#pragma once
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Dynamic_Index_Buffer {
    IDirect3DIndexBuffer9* Buffer;
    std::int32_t Capacity,Position,Pending;
    std::uint8_t Discard,Reserved[3];
};
struct Dynamic_Vertex_Buffer {
    IDirect3DVertexBuffer9* Buffer;
    std::int32_t Capacity,Position,Pending;
    std::uint8_t Discard,Reserved15[3];
    std::uint32_t Format;
    std::uint8_t Reserved1c[4];
};
static_assert(sizeof(Dynamic_Index_Buffer)==0x18);
static_assert(sizeof(Dynamic_Vertex_Buffer)==0x20);
static_assert(offsetof(Dynamic_Vertex_Buffer,Position)==0xc);
static_assert(offsetof(Dynamic_Vertex_Buffer,Pending)==0x10);
static_assert(offsetof(Dynamic_Vertex_Buffer,Discard)==0x14);
static_assert(offsetof(Dynamic_Vertex_Buffer,Format)==0x18);
void* Construct_Dynamic_Index_Buffer(void* storage);
void* Construct_Dynamic_Vertex_24(void* storage,std::uint32_t format);
void* Construct_Dynamic_Vertex_36(void* storage,std::uint32_t format);
void* Lock_Dynamic_Vertex_24(void* storage,std::int32_t count);
// Internal listener scope only. The registered direct lock never grants ownership.
void* Lock_Batch_Vertex_24(Dynamic_Vertex_Buffer*,std::int32_t);
HRESULT Unlock_Batch_Vertex_24(Dynamic_Vertex_Buffer*,const void* released) noexcept;
void* Lock_Dynamic_Vertex_32(void* storage,std::int32_t count);
void* Lock_Dynamic_Vertex_36(void* storage,std::int32_t count);
void* Lock_Dynamic_Index_Buffer(void* storage,std::int32_t count);
HRESULT Unlock_Dynamic_Vertex_Buffer(void* storage) noexcept;
HRESULT Unlock_Dynamic_Index_Buffer(void* storage) noexcept;
std::uintptr_t Unlock_Dynamic_Index_Entry(void* storage,std::uintptr_t,std::uintptr_t,std::uintptr_t) noexcept;
std::uint32_t Release_Dynamic_Index_Storage(void* storage) noexcept;
std::uint32_t Release_Dynamic_Vertex_Storage(void* storage) noexcept;
bool Recreate_Dynamic_Index_Buffer(void* storage,std::int32_t count);
void Destroy_Dynamic_Vertex_Buffer(void* storage) noexcept;
void Destroy_Dynamic_Index_Buffer(void* storage) noexcept;
void* Shared_Dynamic_Vertex_32();
Dynamic_Vertex_Buffer* Existing_Shared_Vertex_32() noexcept;
void Release_Shared_Vertex_32() noexcept;
}
