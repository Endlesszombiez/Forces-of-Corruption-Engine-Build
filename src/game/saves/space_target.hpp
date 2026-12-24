#pragma once
#include <cstdint>
#include <cstring>
#include "game/chunk/chunk_reader.hpp"

namespace engine::saves {
// Targeting slot 33 reads +0xf4. The combat pack saves +0xf5 and +0xf6
// separately. Keep their layout and bind the missing byte to the same
// unresolved target identity as field 0 in the pack.
struct Space_Target {
    static constexpr std::uint8_t Tag = 0xf4; // object identities, chunk 0x454
    static constexpr std::uint32_t Magic = 0x54475446; // FTGT
    std::uint32_t Signature = Magic;
    std::uint32_t Version = 1;
    std::int32_t Actor = 0;
    std::uint32_t Flag = 0;
    std::uint64_t Target = 0;

    static std::uint64_t Identity(const void* pack) {
        std::uint64_t target;
        std::memcpy(&target, static_cast<const std::uint8_t*>(pack) + 8, sizeof target);
        return target;
    }

    bool Capture(std::int32_t actor, const void* pack) {
        Actor = actor;
        Flag = static_cast<const std::uint8_t*>(pack)[0xf4];
        Target = Identity(pack);
        return Flag == 1 && Target != 0;
    }
};
static_assert(sizeof(Space_Target) == 24);

class Saved_Space_Target {
    Space_Target record{};
    bool seen = false;
public:
    void Read(ChunkReaderClass& reader) {
        if (seen || reader.Cur_Micro_Chunk_Length() != sizeof record ||
            !reader.Read(&record, sizeof record, nullptr))
            record = {};
        seen = true;
    }

    // Before reference fixups. Never install a pointer from the extension.
    void Restore(std::int32_t actor, void* pack) const {
        if (pack && record.Signature == Space_Target::Magic && record.Version == 1 &&
            record.Actor == actor && record.Flag == 1 && record.Target &&
            record.Target == Space_Target::Identity(pack))
            static_cast<std::uint8_t*>(pack)[0xf4] = static_cast<std::uint8_t>(record.Flag);
    }
};
}
