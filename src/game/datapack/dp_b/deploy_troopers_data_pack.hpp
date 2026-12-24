#pragma once
// DeployTroopersDataPackClass (RTTI name): DeployTroopersBehaviorClass's data on
// the game object (+0x1f0). 0x60 bytes. Vtable 0x140899ac8.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"

class DeployTroopersDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899ac8;

    DeployTroopersDataPackClass();   // 0x140563060
    // 0x1405630a0. Not virtual: GameObjectClass's destructor calls it directly.
    ~DeployTroopersDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140563350
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1405630e0

    // Original names unknown.
    std::int32_t Field_08;                 // +0x08, zero at construction (micro 0 of chunk 1)
    GameObjectVectorClass Refs_10;         // +0x10: list saved in chunk 1
    GameObjectVectorClass Refs_28;         // +0x28: list saved in chunk 2
    // +0x40 is not set by the constructor (the original leaves it as allocated);
    // it is saved and loaded as micro 1 of chunk 1.
    std::int32_t Field_40;                 // +0x40
    GameObjectVectorClass Refs_48;         // +0x48: list saved in chunk 0
};

static_assert(sizeof(DeployTroopersDataPackClass) == 0x60);
static_assert(offsetof(DeployTroopersDataPackClass, Field_08) == 0x08);
static_assert(offsetof(DeployTroopersDataPackClass, Refs_10) == 0x10);
static_assert(offsetof(DeployTroopersDataPackClass, Refs_28) == 0x28);
static_assert(offsetof(DeployTroopersDataPackClass, Field_40) == 0x40);
static_assert(offsetof(DeployTroopersDataPackClass, Refs_48) == 0x48);
