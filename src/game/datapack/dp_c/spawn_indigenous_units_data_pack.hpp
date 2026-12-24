#pragma once
// SpawnIndigenousUnitsDataPackClass (RTTI name): SpawnIndigenousUnitsBehaviorClass's
// data on the game object (+0x120 per behavior_data.cpp). 0x40 bytes. Field
// names are unknown; they describe the chunks.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/io/dynamic_vector.hpp"

class GameObjectClass;

class SpawnIndigenousUnitsDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899930;

    SpawnIndigenousUnitsDataPackClass();   // 0x14055c0d0
    // 0x14055c110. Not virtual: called directly by its owner.
    ~SpawnIndigenousUnitsDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x14055c380
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x14055c1d0

    // +0x08: vector of GameObjectClass pointers (DynamicVectorClass layout;
    // vtable 0x140800488). Saved one 8-byte pointer per micro chunk 4.
    DynamicVectorClass<GameObjectClass*> Units;
    std::int32_t Value20;   // chunk 1, micro 0
    std::int32_t Value24;   // chunk 1, micro 1
    std::int32_t Value28;   // chunk 1, micro 2
    std::int32_t Value2C;   // chunk 1, micro 2
    std::int32_t Value30;   // chunk 1, micro 2
    std::int32_t Value34;   // chunk 1, micro 3
    std::int32_t Value38;   // set to -1 by the constructor; never saved or loaded
};

static_assert(sizeof(SpawnIndigenousUnitsDataPackClass) == 0x40);
static_assert(offsetof(SpawnIndigenousUnitsDataPackClass, Units) == 0x08);
static_assert(offsetof(SpawnIndigenousUnitsDataPackClass, Value20) == 0x20);
static_assert(offsetof(SpawnIndigenousUnitsDataPackClass, Value34) == 0x34);
static_assert(offsetof(SpawnIndigenousUnitsDataPackClass, Value38) == 0x38);
