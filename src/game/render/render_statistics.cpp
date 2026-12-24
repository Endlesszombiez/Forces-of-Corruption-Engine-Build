#include "render_statistics.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
namespace {
struct alignas(16) Storage {std::byte Prefix[16]{};Render_Statistics Value{};};
Storage& Owner() noexcept {static Storage owner;return owner;}
}
Render_Statistics& Statistics() noexcept {return Owner().Value;}
std::byte* Statistics_Bytes() noexcept {return reinterpret_cast<std::byte*>(&Owner())+offsetof(Storage,Value);}
void Reset_Render_Statistics() noexcept {
    auto& state=Statistics();
    for(auto& frame:state.Samples)for(auto& value:frame.Values)value=0;
    for(auto& value:state.Average.Values)value=0;
    state.Index=0;
    // Original reset preserves the rate and header counters.
}
void* Advance_Render_Statistics(float elapsed) noexcept {
    auto& state=Statistics();state.Samples[state.Index].Values[11]=elapsed;
    float sums[12]{};
    // Preserve the original SSE grouping, including its two ten-sample blocks.
    for(unsigned block=0;block<20;block+=10)for(unsigned field=0;field<12;++field) {
        const auto* sample=state.Samples+block;
        float first=sums[field]+sample[0].Values[field];
        first=first+sample[1].Values[field];first=first+sample[2].Values[field];
        const float middle=sample[4].Values[field]+sample[3].Values[field];
        float tail=sample[6].Values[field]+sample[5].Values[field];
        tail=tail+sample[7].Values[field];tail=tail+(sample[9].Values[field]+sample[8].Values[field]);
        sums[field]=(first+middle)+tail;
    }
    for(unsigned field=0;field<11;++field)state.Average.Values[field]=sums[field]*0.05f;
    state.Average.Values[11]=sums[11];state.Rate=20.0f/sums[11];
    state.Index=state.Index+1;if(state.Index>=20)state.Index=0;
    for(auto& value:state.Samples[state.Index].Values)value=0;
    return state.Samples;
}
REIMPL_REPLACE(0x14017b110,engine::graphics::Reset_Render_Statistics);
REIMPL_REPLACE(0x14017b420,engine::graphics::Advance_Render_Statistics);
}
