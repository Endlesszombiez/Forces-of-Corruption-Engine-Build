#pragma once
// Save/Load of two consecutive dwords as one micro chunk (original names
// unknown; used by Idle, Transport and four other callers for 8-byte
// values such as frame pairs).
#include <cstdint>

class ChunkReaderClass;
class ChunkWriterClass;

namespace foundation {

// 0x1404ad430: micro chunk `id` holding pair[0] and pair[1].
bool save_dword_pair(std::int32_t* pair, ChunkWriterClass* writer, std::uint32_t id);
// 0x1404ad3d0: reads pair[0] and pair[1] from the open micro chunk.
bool load_dword_pair(std::int32_t* pair, ChunkReaderClass* reader);

}  // namespace foundation
