#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <cstddef>
#include <cstdint>
namespace {
struct RenderParametersCW {std::uint8_t Unknown00[0x60];std::uint32_t First,Second,Values[3];std::uint8_t Flag;};
static_assert(offsetof(RenderParametersCW,First)==0x60 && offsetof(RenderParametersCW,Second)==0x64 && offsetof(RenderParametersCW,Values)==0x68 && offsetof(RenderParametersCW,Flag)==0x74);
}
namespace leaf {
// Original name unknown. Save the shared render parameter chunk and its micros.
std::uint8_t Save_Render_Parameters_CW(void* self,ChunkWriterClass* writer) {
    auto* fields=static_cast<RenderParametersCW*>(self);
    bool ok=writer->Begin_Chunk(0);
    ok&=writer->Begin_Micro_Chunk(0);
    ok&=writer->Write(&fields->Values[0],4,nullptr);
    ok&=writer->Write(&fields->Values[1],4,nullptr);
    ok&=writer->Write(&fields->Values[2],4,nullptr);
    ok&=writer->End_Micro_Chunk();
    ok&=writer->Begin_Micro_Chunk(1);
    ok&=writer->Write(&fields->Flag,1,nullptr);
    ok&=writer->End_Micro_Chunk();
    ok&=writer->Begin_Micro_Chunk(2);
    ok&=writer->Write(&fields->First,4,nullptr);
    ok&=writer->End_Micro_Chunk();
    ok&=writer->Begin_Micro_Chunk(3);
    ok&=writer->Write(&fields->Second,4,nullptr);
    ok&=writer->End_Micro_Chunk();
    ok&=writer->End_Chunk();
    return ok;
}
REIMPL_REPLACE(0x140267db0,Save_Render_Parameters_CW);
}
