#include "game/render/postprocess_resources.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "core/hook.hpp"
namespace {
IDirect3DIndexBuffer9* Quad_Indices(){return *engine::graphics::Postprocess_Field<IDirect3DIndexBuffer9*,engine::graphics::Postprocess_Slot::Indices>();}
}
namespace leaf {
std::uint32_t Draw_Stream_Passes_TX(std::int32_t topology,void* effect,std::uintptr_t,std::uintptr_t){return static_cast<std::uint32_t>(engine::graphics::Draw_Stream_Passes(topology,effect,nullptr,Quad_Indices));}
std::uint8_t Bump_Slot_B_Then_Tail_14017fdb0(std::int32_t topology,void* effect){return engine::graphics::Draw_Stream(topology,effect,nullptr,Quad_Indices);}
}
REIMPL_REPLACE(0x14017fdb0,leaf::Draw_Stream_Passes_TX);
REIMPL_REPLACE(0x14013d520,leaf::Bump_Slot_B_Then_Tail_14017fdb0);
