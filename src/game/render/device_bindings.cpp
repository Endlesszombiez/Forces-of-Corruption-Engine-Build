#include "core/hook.hpp"
#include "mesh_submission.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include <d3d9.h>
#include <cstdint>
#include <cstring>
namespace {
IDirect3DDevice9* Device(){return engine::graphics::Device();}
template<class F> F Slot(void* object,std::size_t index){return (*static_cast<F**>(object))[index];}
std::uint32_t Float_Bits(float f){std::uint32_t bits;std::memcpy(&bits,&f,4);return bits;}
using Device_Set_Texture_Stage_State_Fn=std::int32_t(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t);
}
namespace leaf {
std::uint64_t Set_Mode_And_Notify_Global() {
    using Method = std::uint64_t (*)(void*, std::uint32_t, std::uint32_t);
    const bool flag = static_cast<bool>(*engine::graphics::Transform_Field<std::uint8_t,0x7b8>());
    ++*engine::graphics::Device_Cache_Field<std::int32_t,0x1d04>();
    std::uint32_t mode;
    if (!flag) {
        if (*engine::graphics::Device_Cache_Field<std::int32_t,0x138>() == 2) {
            return 0;  // al holds the flag (false)
        }
        *engine::graphics::Device_Cache_Field<std::int32_t,0x138>() = 2;
        mode = 2;
    } else {
        if (*engine::graphics::Device_Cache_Field<std::int32_t,0x138>() == 3) {
            return 1;  // al holds the flag (true)
        }
        *engine::graphics::Device_Cache_Field<std::int32_t,0x138>() = 3;
        mode = 3;
    }
    void* object = *engine::graphics::Device_Field<void*>();
    return (*static_cast<Method**>(object))[57](object, 0x16u, mode);
}
REIMPL_REPLACE(0x140177790,leaf::Set_Mode_And_Notify_Global);

std::uint64_t Set_Current_And_Notify(void* value) {
    using Method = std::uint64_t (*)(void*, void*);
    if (value != *engine::graphics::Device_Cache_Field<void*,0x0>()) {
        ++*engine::graphics::Device_Cache_Field<std::int32_t,0x1c>();
        *engine::graphics::Device_Cache_Field<void*,0x0>() = value;
        void* object = *engine::graphics::Device_Field<void*>();
        return (*static_cast<Method**>(object))[92](object, value);
    }
    ++*engine::graphics::Device_Cache_Field<std::int32_t,0x4dc>();
    return 0;  // rax is not set on this path
}
REIMPL_REPLACE(0x140177820,leaf::Set_Current_And_Notify);

std::int32_t Set_Cached_Texture_LY(std::int32_t stage, void* value) {
    auto* texture = static_cast<IDirect3DBaseTexture9*>(value);
    auto*& cached = engine::graphics::Device_Cache_Field<IDirect3DBaseTexture9*,0x20>()[stage];
    if (cached == texture) {
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cdc>();
        return 0; // original unchanged-state path leaves incoming RAX unspecified.
    }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cd8>();
    cached = texture;
    return (*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetTexture(static_cast<DWORD>(stage), texture);
}
REIMPL_REPLACE(0x140177d70,leaf::Set_Cached_Texture_LY);

std::int32_t Set_Cached_Indices_LY(void* value) {
    // IDirect3DDevice9 slot 104 (0x340) is SetIndices: this caches the index buffer.
    auto* indices = static_cast<IDirect3DIndexBuffer9*>(value);
    auto*& cached = *engine::graphics::Device_Cache_Field<IDirect3DIndexBuffer9*,0x10>();
    if (cached == indices) {
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cec>();
        return 0;
    }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1ce8>();
    cached = indices;
    if (auto* draw=engine::graphics::submission::recording) {
        draw->change_indices=true;
        if (!draw->external) draw->indices=indices;
        return 0;
    }
    return (*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetIndices(indices);
}
REIMPL_REPLACE(0x140177e50,leaf::Set_Cached_Indices_LY);

std::int32_t Set_Cached_Pixel_Shader_LZ(void* shader) {
    if (*engine::graphics::Device_Cache_Field<void*,0x8>() == shader) {
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cd4>();
        return 0;
    }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cd0>();
    *engine::graphics::Device_Cache_Field<void*,0x8>() = shader;
    return Device()->SetPixelShader(static_cast<IDirect3DPixelShader9*>(shader));
}
REIMPL_REPLACE(0x140177960,leaf::Set_Cached_Pixel_Shader_LZ);

std::uintptr_t Cache_Sampler_State_MF(std::uint32_t sampler, std::int32_t state, std::uint32_t value) {
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1d04>();
    const std::int64_t index=static_cast<std::int64_t>(static_cast<std::uint64_t>(sampler)*16)+state;
    auto& cached=engine::graphics::Device_Cache_Field<std::uint32_t,0x4e0>()[index];
    if(cached==value) return reinterpret_cast<std::uintptr_t>(engine::graphics::Device_Cache_Field<void,0x4e0>());
    auto* device=*engine::graphics::Device_Field<IDirect3DDevice9*>();
    cached=value;
    return static_cast<std::uint32_t>(device->SetSamplerState(sampler,static_cast<D3DSAMPLERSTATETYPE>(state),value));
}
REIMPL_REPLACE(0x140177b10,leaf::Cache_Sampler_State_MF);

std::uint32_t Draw_Primitive_MF(std::uint32_t type, std::uint32_t first, std::uint32_t count) {
    Flush_Vertex_Shader_Constants();
    return static_cast<std::uint32_t>((*engine::graphics::Device_Field<IDirect3DDevice9*>())->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(type),first,count));
}
REIMPL_REPLACE(0x140177e90,leaf::Draw_Primitive_MF);

std::uintptr_t Set_Texture_Object_MN(std::int32_t stage, void* object) {
    IDirect3DBaseTexture9* native = nullptr;
    if (object) {
        // alD3dTexture2D 0x14018d9e0 / alD3dTextureCube 0x140199310, slot 7.
        using Get = IDirect3DBaseTexture9* (*)(void*);
        native = (*static_cast<Get**>(object))[7](object);
    }
    auto*& cached = engine::graphics::Device_Cache_Field<IDirect3DBaseTexture9*,0x20>()[stage];
    if (native == cached) { ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cdc>(); return reinterpret_cast<std::uintptr_t>(native); }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cd8>();
    cached = native;
    // IDirect3DDevice9 slot 65, SetTexture.
    return static_cast<std::uint32_t>((*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetTexture(static_cast<DWORD>(stage), native));
}
REIMPL_REPLACE(0x140177cd0,leaf::Set_Texture_Object_MN);

std::uintptr_t Set_Texture_Cached_OV(std::int32_t stage,void* texture) {
    // alD3dTexture slot 7: 2D 14018d9e0/Cube 140199310, native texture pointer.
    auto* native=texture?Slot<IDirect3DBaseTexture9*(*)(void*)>(texture,7)(texture):nullptr;
    auto** cached=engine::graphics::Device_Cache_Field<IDirect3DBaseTexture9*,0x20>()+stage;
    if(*cached==native) { ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cdc>(); return texture?reinterpret_cast<std::uintptr_t>(native):0; }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cd8>(); *cached=native;
    // IDirect3DDevice9 slot 65 SetTexture.
    return static_cast<std::uint32_t>((*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetTexture(static_cast<DWORD>(stage),native));
}
REIMPL_REPLACE(0x140177c30,leaf::Set_Texture_Cached_OV);

std::uint32_t Set_Stream_Source_MS(std::uint32_t stream, void* buffer, std::uint32_t offset, std::uint32_t stride) {
    auto* cached = engine::graphics::Device_Cache_Field<std::uintptr_t,0xa0>();
    const auto key = reinterpret_cast<std::uintptr_t>(buffer) + offset + stride;
    if (cached[stream] == key) {
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1ce4>();
        return 0;
    }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1ce0>();
    cached[stream] = key;
    if (auto* draw=engine::graphics::submission::recording) {
        draw->change_stream=true;
        if (!draw->external) draw->stream=static_cast<IDirect3DVertexBuffer9*>(buffer);
        draw->stride=stride;
        return 0;
    }
    // IDirect3DDevice9 slot 100: SetStreamSource. Cache deliberately uses a sum.
    return static_cast<std::uint32_t>((*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetStreamSource(stream, static_cast<IDirect3DVertexBuffer9*>(buffer), offset, stride));
}
REIMPL_REPLACE(0x140177df0,leaf::Set_Stream_Source_MS);

void Cache_Vertex_Shader_Constants(std::uint32_t first, const void* values, std::uint32_t count) {
    // The multiply by four wraps in 32 bits before widening in the original.
    float* destination = engine::graphics::Device_Cache_Field<float,0xce0>() + (first * 4u);
    const std::uint64_t bytes = static_cast<std::uint64_t>(count * 4u) * 4u;
    foundation::Move_Bytes( destination, values, bytes);
    const std::uint32_t end = first + count;
    if (first <= 0x47u) {
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cf0>();
        auto& low_end = *engine::graphics::Device_Cache_Field<std::uint32_t,0x18>();
        if (low_end <= end) low_end = end;
    } else {
        auto& high_begin = *engine::graphics::High_Constant_Begin();
        auto& high_end = *engine::graphics::High_Constant_End();
        if (first < high_begin) high_begin = first;
        if (high_end <= end) high_end = end;
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cf0>();
    }
}
REIMPL_REPLACE(0x140177860,leaf::Cache_Vertex_Shader_Constants);

void Flush_Vertex_Shader_Constants() {
    const auto low_end = *engine::graphics::Device_Cache_Field<std::uint32_t,0x18>();
    if (low_end != 0) {
        const auto* data=engine::graphics::Device_Cache_Field<float,0xce0>();
        if (auto* draw=engine::graphics::submission::recording) draw->Upload(0,data,low_end);
        else (*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetVertexShaderConstantF(0,data,low_end);
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cf4>();
    }
    const auto high_end = *engine::graphics::High_Constant_End();
    if (high_end > 0x48u) {
        const auto high_begin = *engine::graphics::High_Constant_Begin();
        // This path sign-extends the wrapped index, unlike the cache writer.
        const auto float_index = static_cast<std::int32_t>(high_begin * 4u);
        const auto* data=engine::graphics::Device_Cache_Field<float,0xce0>() + float_index;
        if (auto* draw=engine::graphics::submission::recording) draw->Upload(high_begin,data,high_end - high_begin);
        else (*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetVertexShaderConstantF(high_begin,data,high_end - high_begin);
        ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1cf4>();
    }
    ++*engine::graphics::Device_Cache_Field<std::uint32_t,0x1d00>();
    *engine::graphics::Device_Cache_Field<std::uint32_t,0x18>() = 0;
    // The high end is intentionally left unchanged.
    *engine::graphics::High_Constant_Begin() = 0x48;
}
REIMPL_REPLACE(0x14017aed0,leaf::Flush_Vertex_Shader_Constants);

void Flush_Dirty_Transforms(std::uint8_t force) {
    auto& view_and_projection_dirty = *engine::graphics::Transform_Field<std::uint8_t,0x0>();
    if (view_and_projection_dirty != 0 || force != 0) {
        Forward_Two_Args_To_Global_Slot44(3, reinterpret_cast<std::uint64_t>(engine::graphics::Transform_Field<void,0x3c4>()));
        Forward_Two_Args_To_Global_Slot44(2, reinterpret_cast<std::uint64_t>(engine::graphics::Transform_Field<void,0x384>()));
        view_and_projection_dirty = 0;
    }
    auto& world_dirty = *engine::graphics::Transform_Field<std::uint8_t,0x1>();
    if (world_dirty != 0 || force != 0) {
        Forward_Two_Args_To_Global_Slot44(0x100, reinterpret_cast<std::uint64_t>(engine::graphics::Transform_Field<void,0x344>()));
        world_dirty = 0;
    }
}
REIMPL_REPLACE(0x14017f710,leaf::Flush_Dirty_Transforms);

std::int32_t Set_Texture_Stage_State_Counted(std::int32_t stage, std::int32_t type, float value) {
    ++*engine::graphics::Device_Cache_Field<std::int32_t,0x1d04>();
    void* device = Device();
    auto* vtable = *static_cast<Device_Set_Texture_Stage_State_Fn**>(device);
    return vtable[67](device, static_cast<std::uint32_t>(stage), static_cast<std::uint32_t>(type),
                      Float_Bits(value));
}
REIMPL_REPLACE(0x140177b90,leaf::Set_Texture_Stage_State_Counted);

std::uint64_t Forward_Two_Args_To_Global_Slot44(std::uint32_t a, std::uint64_t b) {
    using Method = std::uint64_t (*)(void*, std::uint32_t, std::uint64_t, std::uint32_t);
    void* object = *engine::graphics::Device_Field<void*>();
    return (*static_cast<Method**>(object))[44](object, a, b, a);  // r9d = a as well
}
REIMPL_REPLACE(0x140177800,leaf::Forward_Two_Args_To_Global_Slot44);
std::uint64_t Count_And_Forward_Three_To_Global_Slot67(std::uint32_t a, std::uint32_t b,
                                                       std::uint32_t c) {
    using Method = std::uint64_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    std::uint32_t& counter = *engine::graphics::Device_Cache_Field<std::uint32_t,0x1d04>();
    counter = counter + 1;
    void* object = *engine::graphics::Device_Field<void*>();
    return (*static_cast<Method**>(object))[67](object, a, b, c);
}
REIMPL_REPLACE(0x140177b60,leaf::Count_And_Forward_Three_To_Global_Slot67);
std::int32_t Set_Global_FVF_RX(std::uint32_t format) {
    return (*engine::graphics::Device_Field<IDirect3DDevice9*>())->SetFVF(format);
}
REIMPL_REPLACE(0x140177db0,leaf::Set_Global_FVF_RX);
std::int32_t Draw_Indexed_Primitive_NA(std::uint32_t type, std::int32_t base_vertex, std::uint32_t minimum_vertex, std::uint32_t vertex_count, std::uint32_t start_index, std::uint32_t primitive_count) {
    Flush_Vertex_Shader_Constants();
    // Device from Direct3DCreate9/CreateDevice; slot 82 = DrawIndexedPrimitive.
    return (*engine::graphics::Device_Field<IDirect3DDevice9*>())->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(type), base_vertex, minimum_vertex, vertex_count, start_index, primitive_count);
}
REIMPL_REPLACE(0x140177ee0,leaf::Draw_Indexed_Primitive_NA);

// Effect-state ABI adapters keep the recovered unconditional S_OK result.
std::int64_t Effect_Texture_Binding(void*,std::uint32_t stage,std::uint64_t texture){Set_Cached_Texture_LY(static_cast<std::int32_t>(stage),reinterpret_cast<void*>(texture));return 0;}
std::int64_t Effect_Vertex_Binding(void*,std::uint64_t shader){Set_Current_And_Notify(reinterpret_cast<void*>(shader));return 0;}
std::int64_t Effect_Vertex_Constants(void*,std::uint32_t first,std::uint64_t values,std::uint32_t count){Cache_Vertex_Shader_Constants(first,reinterpret_cast<void*>(values),count);return 0;}
std::int64_t Effect_Pixel_Binding(void*,std::uint64_t shader){Set_Cached_Pixel_Shader_LZ(reinterpret_cast<void*>(shader));return 0;}
REIMPL_REPLACE(0x1401b5370,leaf::Effect_Texture_Binding);
REIMPL_REPLACE(0x1401b5430,leaf::Effect_Vertex_Binding);
REIMPL_REPLACE(0x1401b5450,leaf::Effect_Vertex_Constants);
REIMPL_REPLACE(0x1401b54e0,leaf::Effect_Pixel_Binding);
}
