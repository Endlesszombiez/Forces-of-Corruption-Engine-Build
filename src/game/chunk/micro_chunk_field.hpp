#pragma once
#include "chunk_writer.hpp"
namespace chunk_io
{
// All three operations run, including after a failed begin or payload write.
inline bool Write_Micro_Field(ChunkWriterClass *writer, std::uint8_t id, const void *source,
                              std::int32_t bytes)
{
    const bool begin = writer->Begin_Micro_Chunk(id);
    const bool wrote = writer->Write(source, bytes, nullptr);
    const bool end = writer->End_Micro_Chunk();
    return begin && wrote && end;
}
} // namespace chunk_io
