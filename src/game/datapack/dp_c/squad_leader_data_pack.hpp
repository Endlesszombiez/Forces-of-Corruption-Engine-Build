#pragma once
// SquadLeaderDataPackClass (RTTI name): SquadLeaderBehaviorClass's data on the
// game object (+0xe0 per behavior_data.cpp). 0x28 bytes. Field names are unknown.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/io/dynamic_vector.hpp"

class SquadLeaderDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408999a8;

    // One element of the trail vector. The original copies 0x18 bytes per
    // element (see Save). Fields are not recovered.
    struct LeaderTrailStruct {
        float Position[3];
        std::uint32_t Unknown_0c[3];  // copied from GameObjectClass +0x84..0x8c
    };

    SquadLeaderDataPackClass();   // 0x1405608c0
    // 0x140560960. Not virtual: called directly by its owner.
    ~SquadLeaderDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140561140
    // Slot 1, 0x1405609c0.
    bool Load(ChunkReaderClass* reader) override;

    // +0x08: the trail vector (DynamicVectorClass layout, vtable 0x140899998).
    DynamicVectorClass<LeaderTrailStruct> Trail;
    std::int32_t Value20;   // +0x20: micro 1 of chunk 1
    bool Flag24;            // +0x24: micro 2 of chunk 1
};

static_assert(sizeof(SquadLeaderDataPackClass) == 0x28);
static_assert(offsetof(SquadLeaderDataPackClass, Trail) == 0x08);
static_assert(offsetof(SquadLeaderDataPackClass, Value20) == 0x20);
static_assert(offsetof(SquadLeaderDataPackClass, Flag24) == 0x24);

static_assert(sizeof(SquadLeaderDataPackClass::LeaderTrailStruct) == 0x18);
static_assert(offsetof(SquadLeaderDataPackClass::LeaderTrailStruct, Unknown_0c) == 0xc);

// 0x140560e00: game DynamicVector resize specialization for LeaderTrailStruct.
void Resize_Squad_Leader_Trail(void* vector, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old);
