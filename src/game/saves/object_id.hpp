#pragma once
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/modes/manager.hpp"

namespace engine::saves {
// Optional field in manager chunk 1. Rebuilding the allocator from live objects
// alone lets new objects reuse IDs lost shortly before the campaign was saved.
struct Object_Id_Record {
    static constexpr std::uint8_t Tag = 0xf1;
    static constexpr std::uint32_t Magic = 0x44494f46; // FOID
    std::uint32_t Signature = Magic;
    std::uint32_t Version = 1;
    std::uint32_t Next = 0;

    bool Valid() const {
        return Signature == Magic && Version == 1 && Next > 0 && Next < 0x3ffffe;
    }
};
static_assert(sizeof(Object_Id_Record) == 12);

inline bool Save_Object_Id(ChunkWriterClass& writer, const modes::ModeManagerGlobals& manager) {
    Object_Id_Record record;
    record.Next = manager.State80;
    // Leave the native exhausted/sentinel behavior alone.
    if (!record.Valid()) return true;
    if (!writer.Begin_Micro_Chunk(Object_Id_Record::Tag)) return false;
    const bool wrote = writer.Write(&record, sizeof record, nullptr);
    return writer.End_Micro_Chunk() && wrote;
}

class Saved_Object_Id {
    bool seen = false;
    Object_Id_Record record{};
public:
    // A damaged or ambiguous optional field falls back to legacy reservation.
    // The caller closes the micro chunk, skipping any unread bytes.
    void Read(ChunkReaderClass& reader) {
        if (seen || reader.Cur_Micro_Chunk_Length() != sizeof record ||
            !reader.Read(&record, sizeof record, nullptr) || !record.Valid())
            record = {};
        seen = true;
    }

    std::uint32_t Reserve(void* manager) const {
        if (record.Valid())
            leaf::GameMode_Reserve_Object_Id(manager, static_cast<std::int32_t>(record.Next - 1));
        return record.Next;
    }
};
}
