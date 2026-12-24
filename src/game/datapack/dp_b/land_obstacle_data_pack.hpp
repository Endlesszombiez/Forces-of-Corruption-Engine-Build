#pragma once
// LandObstacleDataPackClass (RTTI name): LandObstacleBehaviorClass's data on
// the game object (+0x208). 0x10 bytes. Vtable 0x1408a3278. Its vtable has three
// slots: Save (0), Load (1) and the scalar deleting destructor (2).
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class LandObstacleDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a3278;

    LandObstacleDataPackClass();   // 0x140592490
    // Vtable slot 2, scalar deleting destructor (0x1405924b0): flags bit 0
    // frees the 0x10-byte block.
    virtual ~LandObstacleDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140592590
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1405924e0

    // Original name unknown. Saved in chunk 0, micro 0, one byte.
    std::uint8_t Flag_08;   // +0x08
};

static_assert(sizeof(LandObstacleDataPackClass) == 0x10);
static_assert(offsetof(LandObstacleDataPackClass, Flag_08) == 0x08);
