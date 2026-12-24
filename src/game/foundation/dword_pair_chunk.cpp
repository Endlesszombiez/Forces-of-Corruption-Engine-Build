#include "game/foundation/dword_pair_chunk.hpp"

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"

namespace foundation {

bool save_dword_pair(std::int32_t* pair, ChunkWriterClass* writer, std::uint32_t id) {
    bool ok = writer->Begin_Micro_Chunk(static_cast<std::uint8_t>(id));
    ok &= writer->Write(&pair[0], 4, nullptr);
    ok &= writer->Write(&pair[1], 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}
REIMPL_REPLACE(0x1404ad430, save_dword_pair);

bool load_dword_pair(std::int32_t* pair, ChunkReaderClass* reader) {
    bool ok = reader->Read(&pair[0], 4, nullptr);
    ok &= reader->Read(&pair[1], 4, nullptr);
    return ok;
}
REIMPL_REPLACE(0x1404ad3d0, load_dword_pair);

}  // namespace foundation
