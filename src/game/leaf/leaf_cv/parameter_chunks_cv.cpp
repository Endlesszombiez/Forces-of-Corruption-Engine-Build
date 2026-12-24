#include "leaf_api_cv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
namespace {
struct ParameterCollections { std::uint8_t Unknown00[0xa0]; std::int32_t CurrentIndex; std::uint32_t Parameter; };
static_assert(offsetof(ParameterCollections,CurrentIndex)==0xa0);
static_assert(offsetof(ParameterCollections,Parameter)==0xa4);
}
namespace leaf {
// Original name unknown. Both subordinate save results are intentionally
// ignored; chunk and payload operations alone determine this return byte.
std::uint8_t Save_Parameter_Collections_CV(void* self,ChunkWriterClass* writer) {
    auto* state=static_cast<ParameterCollections*>(self);
    std::uint8_t result=std::uint8_t(writer->Begin_Chunk(4))&1;
    leaf::Save_Scene_Records_PZ(self,writer);
    result&=std::uint8_t(writer->End_Chunk());
    result&=std::uint8_t(writer->Begin_Chunk(2));
    (void)leaf::Save_Render_Parameters_CW(self,writer);
    result&=std::uint8_t(writer->End_Chunk());
    result&=std::uint8_t(writer->Begin_Chunk(8));
    result&=std::uint8_t(writer->Begin_Micro_Chunk(0x25));
    result&=std::uint8_t(writer->Write(&state->CurrentIndex,4,nullptr));
    result&=std::uint8_t(writer->End_Micro_Chunk());
    result&=std::uint8_t(writer->Begin_Micro_Chunk(0x2a));
    result&=std::uint8_t(writer->Write(&state->Parameter,4,nullptr));
    result&=std::uint8_t(writer->End_Micro_Chunk());
    result&=std::uint8_t(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x140275730,Save_Parameter_Collections_CV);
// Original name unknown. Once a payload fails all later appends are suppressed,
// while every remaining chunk is still read and closed. Close results ignored.
std::uint32_t Load_Dword_Collection_CV(ChunkReaderClass* reader,void* output) {
    auto* list=static_cast<DynamicVectorClass<std::uint32_t>*>(output);
    std::uint8_t result=1;
    while(reader->Open_Micro_Chunk()) {
        if(reader->Cur_Micro_Chunk_Id()==4) {
            std::uint32_t value;
            result&=std::uint8_t(reader->Read(&value,4,nullptr));
            if(result) {
                auto count=list->ActiveCount;
                const auto capacity=list->VectorMax;
                if(count>=capacity) {
                    auto growth=capacity/10;
                    if(growth<10) growth=10;
                    foundation::set_dword_vector_capacity(list,std::uint32_t(capacity)+std::uint32_t(growth),0,1);
                    count=list->ActiveCount;
                }
                list->Vector[count]=value;
                list->ActiveCount=std::bit_cast<std::int32_t>(std::uint32_t(list->ActiveCount)+1U);
            }
        }
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140298320,Load_Dword_Collection_CV);
}
