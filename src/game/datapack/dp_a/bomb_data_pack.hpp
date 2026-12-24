#pragma once
// BombDataPackClass (RTTI name): BombBehaviorClass's data on the game object
// (+0x190). 0x18 bytes. Save and Load are shared with DemolitionDataPackClass
// (same bodies at 0x140551d60 and 0x140551cd0); they are registered here only.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class BombDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899800;

    BombDataPackClass();   // 0x140551c90
    ~BombDataPackClass();  // 0x140551cb0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140551d60 (shared)
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140551cd0 (shared)

    // Original names unknown. Constructor writes 0x3fffff and 1; the Save and
    // Load bodies never touch them.
    std::uint64_t Field_08;   // +0x08
    std::uint64_t Field_10;   // +0x10
};

static_assert(sizeof(BombDataPackClass) == 0x18);
static_assert(offsetof(BombDataPackClass, Field_08) == 0x08);
static_assert(offsetof(BombDataPackClass, Field_10) == 0x10);
