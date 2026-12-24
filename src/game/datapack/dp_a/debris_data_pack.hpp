#pragma once
// DebrisDataPackClass (RTTI name): DebrisBehaviorClass's data on the game
// object (+0x130). 0x18 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class DebrisDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899838;

    DebrisDataPackClass();   // 0x140552650
    ~DebrisDataPackClass();  // 0x140552670, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140552780
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140552690

    // Original name unknown; saved in chunk 1, micro chunk 0 (4 bytes).
    std::int32_t Field_08;   // +0x08, 0
    // +0x0c: not written by the constructor, destructor, Save or Load.
    std::uint8_t Reserved_0C[4];
    // Object pointer, saved in micro chunk 1 (8 bytes). Load queues it as a
    // reference fixup, so it holds the saved identity until resolved.
    std::uint64_t Target;   // +0x10, 0
};

static_assert(sizeof(DebrisDataPackClass) == 0x18);
static_assert(offsetof(DebrisDataPackClass, Field_08) == 0x08);
static_assert(offsetof(DebrisDataPackClass, Target) == 0x10);
