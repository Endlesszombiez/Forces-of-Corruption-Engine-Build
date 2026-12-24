#pragma once
// ChunkWriterClass: writer for the nested binary chunk format read by
// ChunkReaderClass. A chunk header is written as a placeholder when the chunk
// begins and its size is patched when the chunk ends. RTTI name ChunkWriterClass;
// vtable 0x140853408 with a single slot (the deleting destructor); 0x38 bytes.
// Shares the reader's layout: Counters hold file offsets of the open headers,
// and Micro->Length accumulates the open micro chunk's payload length.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/chunk/chunk_types.hpp"
#include "game/io/file_class.hpp"

class ChunkWriterClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140853408;

    explicit ChunkWriterClass(FileClass* file);
    virtual ~ChunkWriterClass();

    bool Begin_Chunk(std::uint32_t id);
    bool End_Chunk();
    bool Begin_Micro_Chunk(std::uint8_t id);
    bool End_Micro_Chunk();

    // Writes `bytes` payload bytes; stores the count in *bytes_written on success (when non-null).
    bool Write(const void* source, std::int32_t bytes, std::int32_t* bytes_written);
    // Writes a NUL-terminated narrow string including the terminator.
    bool Write_String(const char* text, std::int32_t* bytes_written);
    // Writes a NUL-terminated wide string including the terminator.
    bool Write_WString(const wchar_t* text, std::int32_t* bytes_written);

    // Members stay public, as in the other recovered classes.
    FileClass* File;               // +0x08
    std::int32_t Depth;            // +0x10 open chunk count
    std::int32_t* Counters;        // +0x18 file offset of each open chunk header (256 entries)
    ChunkHeader* Headers;          // +0x20 in-memory header of each open chunk (256 entries)
    bool Micro_Active;             // +0x28
    std::uint8_t Micro_Flag_29;    // +0x29 set to 1 by End_Micro_Chunk, cleared by End_Chunk
    std::int32_t Micro_Consumed;   // +0x2c file offset of the current micro header
    MicroChunkHeader* Micro;       // +0x30 current micro header
};

static_assert(sizeof(ChunkWriterClass) == 0x38);
static_assert(offsetof(ChunkWriterClass, File) == 0x08);
static_assert(offsetof(ChunkWriterClass, Depth) == 0x10);
static_assert(offsetof(ChunkWriterClass, Counters) == 0x18);
static_assert(offsetof(ChunkWriterClass, Headers) == 0x20);
static_assert(offsetof(ChunkWriterClass, Micro_Active) == 0x28);
static_assert(offsetof(ChunkWriterClass, Micro_Flag_29) == 0x29);
static_assert(offsetof(ChunkWriterClass, Micro_Consumed) == 0x2c);
static_assert(offsetof(ChunkWriterClass, Micro) == 0x30);
