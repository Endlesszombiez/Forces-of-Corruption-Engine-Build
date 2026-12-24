#include "game/render/primitive_drawing.hpp"
#include "game/render/primitive_topology.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include <bit>
namespace engine::graphics {
namespace {
void Consume(Dynamic_Vertex_Buffer& buffer,std::uint8_t consume) {
    if(consume) {
        buffer.Position=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(buffer.Position)+static_cast<std::uint32_t>(buffer.Pending));
        buffer.Pending=0;
    }
}
}
std::uint8_t Draw_Vertex_Buffer(Dynamic_Vertex_Buffer& buffer,std::int32_t topology,
    std::uint8_t consume,std::uint32_t stride) {
    if(topology!=4) {
        auto count=buffer.Pending;
        if(topology==0) count/=3;
        else if(topology==1 || topology==2) count=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(count)-2U);
        else if(topology==3) count/=2;
        leaf::Set_Global_FVF_RX(buffer.Format);
        leaf::Set_Stream_Source_MS(0,buffer.Buffer,0,stride);
        leaf::Draw_Primitive_MF(Primitive_Types[topology],buffer.Position,count);
    }
    Consume(buffer,consume);
    return 1;
}
bool Draw_Indexed_Vertex_Buffer(Dynamic_Vertex_Buffer& buffer,std::int32_t topology,
    IDirect3DIndexBuffer9* indices,std::uint32_t primitive_count,std::uint8_t consume,
    std::uint32_t stride) {
    if(topology!=4) {
        leaf::Set_Cached_Indices_LY(indices);
        leaf::Set_Global_FVF_RX(buffer.Format);
        leaf::Set_Stream_Source_MS(0,buffer.Buffer,0,stride);
        leaf::Draw_Indexed_Primitive_NA(Primitive_Types[topology],buffer.Position,0,
            static_cast<std::uint32_t>(buffer.Pending),0,primitive_count);
    }
    Consume(buffer,consume);
    return true;
}
}
namespace leaf {
std::uint8_t Draw_Buffer_36_CT(void* self,std::int32_t topology,std::uint8_t consume) {
    return engine::graphics::Draw_Vertex_Buffer(*static_cast<engine::graphics::Dynamic_Vertex_Buffer*>(self),topology,consume,36);
}
std::uint8_t Draw_Buffer_24_CT(void* self,std::int32_t topology,std::uint8_t consume) {
    return engine::graphics::Draw_Vertex_Buffer(*static_cast<engine::graphics::Dynamic_Vertex_Buffer*>(self),topology,consume,24);
}
bool Stream_Entry_Stride36_Apply(void* self,std::int32_t topology,std::uintptr_t indices,std::uint32_t count,std::uint8_t consume) {
    return engine::graphics::Draw_Indexed_Vertex_Buffer(*static_cast<engine::graphics::Dynamic_Vertex_Buffer*>(self),topology,reinterpret_cast<IDirect3DIndexBuffer9*>(indices),count,consume,36);
}
bool Stream_Entry_Stride24_Apply(void* self,std::int32_t topology,std::uintptr_t indices,std::uint32_t count,std::uint8_t consume) {
    return engine::graphics::Draw_Indexed_Vertex_Buffer(*static_cast<engine::graphics::Dynamic_Vertex_Buffer*>(self),topology,reinterpret_cast<IDirect3DIndexBuffer9*>(indices),count,consume,24);
}
}
REIMPL_REPLACE(0x140185850,leaf::Draw_Buffer_36_CT);
REIMPL_REPLACE(0x140185920,leaf::Draw_Buffer_24_CT);
REIMPL_REPLACE(0x1401859f0,leaf::Stream_Entry_Stride36_Apply);
REIMPL_REPLACE(0x140185b70,leaf::Stream_Entry_Stride24_Apply);
