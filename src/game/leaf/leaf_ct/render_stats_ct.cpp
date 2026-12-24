#include "game/render/render_statistics.hpp"
#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
namespace {
struct alignas(16) RenderFrameStatsCT {float First[4],Second[4];std::uint64_t Tail0,Tail1;};
struct RenderStatsCT {RenderFrameStatsCT Frames[20];float AggregateFirst[4],AggregateSecond[4];std::uint64_t AggregateTail0,AggregateTail1;};
static_assert(sizeof(RenderFrameStatsCT)==0x30 && offsetof(RenderFrameStatsCT,Tail0)==0x20 && offsetof(RenderStatsCT,AggregateFirst)==0x3c0 && offsetof(RenderStatsCT,AggregateTail0)==0x3e0);
}
namespace leaf {
// Original name unknown. Reset all20 frames, aggregate totals and current index.
void Reset_Render_Statistics_CT() {engine::graphics::Reset_Render_Statistics();}
}
