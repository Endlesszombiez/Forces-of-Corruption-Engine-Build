#pragma once
// Chunk bookkeeping shared by ChunkReaderClass and ChunkWriterClass. Original
// type names are unknown; these are named by layout.
#include <cstdint>

// File chunk header: 4-byte id, then 4-byte size of the payload. Bit 31 of the
// size is set when the chunk contains sub-chunks; the length is the other 31 bits.
struct ChunkHeader {
    std::uint32_t Id;
    std::uint32_t Size;
};

// Micro chunk header: one-byte id, then one-byte payload length.
struct MicroChunkHeader {
    std::uint8_t Id;
    std::uint8_t Length;
};

static_assert(sizeof(ChunkHeader) == 8);
static_assert(sizeof(MicroChunkHeader) == 2);

constexpr std::uint32_t kChunkHasSubchunks = 0x80000000;
constexpr std::uint32_t kChunkSizeMask = 0x7fffffff;
