#include "game/render/dynamic_buffers.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"

namespace {
// Original names unknown. Buffer creation and lock callers establish these
// fields; the 24-, 32- and 36-byte vertex variants share this layout.
struct DynamicVertexBufferState {
    void* Buffer;
    std::uint32_t Capacity;
    std::uint32_t Cursor;
    std::uint32_t PendingVertices;
    std::uint8_t Discard;
    std::uint8_t Unknown15[3];
    std::uint32_t VertexFormat;
    std::uint8_t Unknown1c[4];
};
static_assert(sizeof(DynamicVertexBufferState) == 0x20);
static_assert(offsetof(DynamicVertexBufferState, Buffer) == 0);
static_assert(offsetof(DynamicVertexBufferState, Capacity) == 8);
static_assert(offsetof(DynamicVertexBufferState, Cursor) == 0xc);
static_assert(offsetof(DynamicVertexBufferState, PendingVertices) == 0x10);
static_assert(offsetof(DynamicVertexBufferState, Discard) == 0x14);
static_assert(offsetof(DynamicVertexBufferState, VertexFormat) == 0x18);
struct TextureSourceData {
    std::uint32_t MipReduction;
    std::uint32_t Unknown04;
    void* EncodedData;
    std::uint32_t EncodedBytes;
    std::uint32_t Unknown14;
};
static_assert(sizeof(TextureSourceData) == 0x18);
static_assert(offsetof(TextureSourceData, EncodedData) == 8);
static_assert(offsetof(TextureSourceData, EncodedBytes) == 0x10);
struct TextureWithSource {
    std::uint8_t Unknown00[0x70];
    TextureSourceData* Source;
};
static_assert(offsetof(TextureWithSource, Source) == 0x70);

} // namespace

namespace leaf {
void* Init_Vertex_Buffer_36(void* self, std::uint32_t format) {return engine::graphics::Construct_Dynamic_Vertex_36(self,format);}

void* Init_Vertex_Buffer_24(void* self, std::uint32_t format) {return engine::graphics::Construct_Dynamic_Vertex_24(self,format);}

void* Get_Shared_Vertex_Buffer_32() {return engine::graphics::Shared_Dynamic_Vertex_32();}

} // namespace leaf
