#pragma once
#include <cstdint>
#include "game/chunk/chunk_reader.hpp"

namespace engine::saves {
// Optional fork field in the object core (0x4b0). Keep the existing field
// 0x2b at four bytes. The next word uses the synchronizer, not mode time.
struct Damage_Tick_Record {
    static constexpr std::uint8_t Tag = 0xf3;
    static constexpr std::uint32_t Magic = 0x4b544446; // FDTK
    std::uint32_t Signature = Magic;
    std::uint32_t Version = 1;
    std::uint32_t Object = 0;
    std::int32_t Tick = 0;
};
static_assert(sizeof(Damage_Tick_Record) == 16);

class Saved_Damage_Tick {
    Damage_Tick_Record record{};
    bool seen = false;
public:
    // Close_Micro_Chunk skips unconsumed bytes. Ambiguous or unsupported
    // records leave the legacy zero sentinel, including a second copy.
    void Read(ChunkReaderClass& reader) {
        if (seen || reader.Cur_Micro_Chunk_Length() != sizeof record ||
            !reader.Read(&record, sizeof record, nullptr))
            record = {};
        seen = true;
    }

    std::int32_t For_Object(std::uint32_t id) const {
        if (record.Signature != Damage_Tick_Record::Magic || record.Version != 1 ||
            record.Object != id) return 0;
        return record.Tick;
    }
};
}
