// Leaf group hk: small original routines called from one or two places each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// Four int32 values stored as micro chunks 0 to 3 inside the chunk 0xaa45bcd.
struct Four_Dwords_Hk {
    std::int32_t Dword_0;
    std::int32_t Dword_4;
    std::int32_t Dword_8;
    std::int32_t Dword_c;
};
static_assert(sizeof(Four_Dwords_Hk) == 0x10);
static_assert(offsetof(Four_Dwords_Hk, Dword_4) == 0x4);
static_assert(offsetof(Four_Dwords_Hk, Dword_8) == 0x8);
static_assert(offsetof(Four_Dwords_Hk, Dword_c) == 0xc);


// ---- 0x14015de50 ------------------------------------------------------------
// Original name unknown. Writes the four dwords of the object as chunk
// 0xaa45bcd, with micro chunks 0 to 3 each holding one 4-byte value. Every
// call runs; the results are ANDed.
bool Write_Four_Dword_Micro_Chunks(void* self, ChunkWriterClass* writer) {
    auto* object = static_cast<Four_Dwords_Hk*>(self);
    const bool begin = writer->Begin_Chunk(0xaa45bcd);
    const bool micro0_begin = writer->Begin_Micro_Chunk(0);
    const bool micro0_write = writer->Write(&object->Dword_0, 4, nullptr);
    const bool micro0_end = writer->End_Micro_Chunk();
    const bool micro1_begin = writer->Begin_Micro_Chunk(1);
    const bool micro1_write = writer->Write(&object->Dword_4, 4, nullptr);
    const bool micro1_end = writer->End_Micro_Chunk();
    const bool micro2_begin = writer->Begin_Micro_Chunk(2);
    const bool micro2_write = writer->Write(&object->Dword_8, 4, nullptr);
    const bool micro2_end = writer->End_Micro_Chunk();
    const bool micro3_begin = writer->Begin_Micro_Chunk(3);
    const bool micro3_write = writer->Write(&object->Dword_c, 4, nullptr);
    const bool micro3_end = writer->End_Micro_Chunk();
    const bool end = writer->End_Chunk();
    return begin && micro0_begin && micro0_write && micro0_end && micro1_begin &&
           micro1_write && micro1_end && micro2_begin && micro2_write && micro2_end &&
           micro3_begin && micro3_write && micro3_end && end;
}
REIMPL_REPLACE(0x14015de50, Write_Four_Dword_Micro_Chunks);

}  // namespace

#include "game/leaf/leaf_hk/leaf_api_hk.hpp"
namespace leaf {
// ---- 0x14015df60 ------------------------------------------------------------
// Original name unknown. Reads the inverse of Write_Four_Dword_Micro_Chunks:
// every top-level chunk is opened and closed. Chunk 0xaa45bcd is walked
// micro chunk by micro chunk; micro ids 0 to 3 read 4 bytes into the matching
// dword and any other id is skipped. Returns true when the stream ends,
// whatever it contained.
bool Read_Four_Dword_Micro_Chunks(void* self, ChunkReaderClass* reader) {
    auto* object = static_cast<Four_Dwords_Hk*>(self);
    bool more_chunks = reader->Open_Chunk();
    while (more_chunks) {
        if (reader->Cur_Chunk_Id() == 0xaa45bcd) {
            bool more_micro = reader->Open_Micro_Chunk();
            while (more_micro) {
                void* destination = nullptr;
                const std::uint32_t micro_id = reader->Cur_Micro_Chunk_Id();
                if (micro_id == 0) {
                    destination = &object->Dword_0;
                } else if (micro_id == 1) {
                    destination = &object->Dword_4;
                } else if (micro_id == 2) {
                    destination = &object->Dword_8;
                } else if (micro_id == 3) {
                    destination = &object->Dword_c;
                }
                if (destination != nullptr) {
                    reader->Read(destination, 4, nullptr);
                }
                reader->Close_Micro_Chunk();
                more_micro = reader->Open_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
        more_chunks = reader->Open_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x14015df60, leaf::Read_Four_Dword_Micro_Chunks);

}  // namespace
