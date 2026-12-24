#pragma once
// ChunkReaderClass: reader for the nested binary chunk format used by model,
// animation and map files. Chunks carry an id and a size; a micro chunk has a
// one-byte id and length. The reader tracks nesting depth in a 256-entry stack
// of consumed-byte counters and headers. RTTI name ChunkReaderClass; vtable
// 0x140853418 with a single slot (the deleting destructor); 0x38 bytes.
// Original method names are unknown; the names here describe behavior.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/chunk/chunk_types.hpp"
#include "game/io/file_class.hpp"

namespace game_stl {struct String;}

class ChunkReaderClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140853418;

    explicit ChunkReaderClass(FileClass* file);
    virtual ~ChunkReaderClass();

    // Enters the next chunk header of the enclosing chunk, if it has bytes left.
    bool Open_Chunk();
    // Skips the unread rest of the current chunk and charges the chunk to its parent.
    bool Close_Chunk();
    std::uint32_t Cur_Chunk_Id();
    std::uint32_t Cur_Chunk_Length();
    bool Open_Micro_Chunk();
    bool Close_Micro_Chunk();
    // Byte fields returned zero-extended to 32 bits, as the original does
    // (movzx eax); callers may read the full register.
    std::uint32_t Cur_Micro_Chunk_Id();
    std::uint32_t Cur_Micro_Chunk_Length();

    // Reads exactly `bytes` payload bytes; on success stores the count in
    // *bytes_read (when non-null). A short input reports bytes consumed before failure.
    bool Read(void* destination, std::int32_t bytes, std::int32_t* bytes_read);
    // Reads a 4-byte value.
    bool Read_Dword(void* destination, std::int32_t* bytes_read);
    // Reads three 4-byte values as one bounded payload operation.
    bool Read_Three_Dwords(void* destination, std::int32_t* bytes_read);
    // Reads the rest of the current chunk (or micro chunk) as a NUL-terminated narrow string.
    bool Read_String(std::string* text, std::int32_t* bytes_read);
    // Original220800 contract with engine-owned allocation: payload-minus-one
    // logical size, one raw read, no NUL validation; short read clears text.
    bool Read_Engine_String(game_stl::String* text, std::int32_t* bytes_read);
    // Reads the rest of the current chunk (or micro chunk) as a NUL-terminated wide string.
    bool Read_WString(std::wstring* text, std::int32_t* bytes_read);
    bool Skip(std::uint32_t bytes);

    // File accessors; the reader's own file, or null when none.
    const char* Get_Filename();
    std::uint32_t Get_File_Size();
    std::uint32_t Get_Position();

    // Members stay public, as in the other recovered classes.
    FileClass* File;               // +0x08
    std::int32_t Depth;            // +0x10 open chunk count
    std::int32_t* Counters;        // +0x18 per-depth bytes consumed (256 entries)
    ChunkHeader* Headers;          // +0x20 per-depth chunk headers (256 entries)
    bool Micro_Active;             // +0x28
    std::uint8_t Micro_Flag_29;    // +0x29 unused by reader; the writer sets it
    std::int32_t Micro_Consumed;   // +0x2c bytes of the current micro chunk consumed
    MicroChunkHeader* Micro;       // +0x30 current micro chunk header
};

static_assert(sizeof(ChunkReaderClass) == 0x38);
static_assert(offsetof(ChunkReaderClass, File) == 0x08);
static_assert(offsetof(ChunkReaderClass, Depth) == 0x10);
static_assert(offsetof(ChunkReaderClass, Counters) == 0x18);
static_assert(offsetof(ChunkReaderClass, Headers) == 0x20);
static_assert(offsetof(ChunkReaderClass, Micro_Active) == 0x28);
static_assert(offsetof(ChunkReaderClass, Micro_Consumed) == 0x2c);
static_assert(offsetof(ChunkReaderClass, Micro) == 0x30);
