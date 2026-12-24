// Leaf group ef: micro-chunk helpers over the recovered chunk reader and writer.
// Original names are unknown; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstdint>

#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"

namespace leaf_ef {
namespace {

// Original name unknown. Reads every micro chunk that the reader opens. A
// micro chunk with id 0 is read as one dword into *out (the dword is stored
// even if the read fails, and the chunk is closed every time). Returns whether
// every read succeeded, zero-extended to 32 bits (movzx eax, dil); true when
// there are no chunks.
std::uint32_t Read_Zero_Id_Micro_Dword(std::uint32_t* out, void* reader_void) {
    auto* reader = static_cast<ChunkReaderClass*>(reader_void);
    bool all_ok = true;
    bool open = reader->Open_Micro_Chunk();
    while (open) {
        if (reader->Cur_Micro_Chunk_Id() == 0) {
            std::uint32_t value = 0;
            const bool ok = reader->Read(&value, 4, nullptr);
            all_ok &= ok;
            *out = value;
        }
        reader->Close_Micro_Chunk();
        open = reader->Open_Micro_Chunk();
    }
    return all_ok ? 1u : 0u;
}

// Original name unknown. Opens a micro chunk with id 0, writes the 4 bytes at
// value, and ends the micro chunk. Returns the combined success of the three
// steps (the original evaluates all three, even after a failure).
bool Write_Dword_Micro_Chunk(const void* value, void* writer_void) {
    auto* writer = static_cast<ChunkWriterClass*>(writer_void);
    bool ok = writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(value, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}

}  // namespace

}  // namespace leaf_ef

REIMPL_REPLACE(0x140490490, leaf_ef::Read_Zero_Id_Micro_Dword);
REIMPL_REPLACE(0x140490520, leaf_ef::Write_Dword_Micro_Chunk);
