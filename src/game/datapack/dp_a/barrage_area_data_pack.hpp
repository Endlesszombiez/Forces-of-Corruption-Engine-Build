#pragma once
// BarrageAreaDataPackClass (RTTI name): BarrageAreaBehaviorClass's data on the
// game object (+0x178). 0x10 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class BarrageAreaDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899ab0;

    BarrageAreaDataPackClass();   // 0x140562eb0
    ~BarrageAreaDataPackClass();  // 0x140562ed0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140562fb0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140562ef0

    // Original names unknown; saved in chunk 1, micro chunks 0 and 1.
    std::int32_t Index;   // +0x08, 0x3fffff when unset
    std::uint8_t Flag;    // +0x0c
};

static_assert(sizeof(BarrageAreaDataPackClass) == 0x10);
static_assert(offsetof(BarrageAreaDataPackClass, Index) == 0x08);
static_assert(offsetof(BarrageAreaDataPackClass, Flag) == 0x0c);
