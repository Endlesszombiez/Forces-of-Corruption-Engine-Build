#pragma once
// DamageTrackingDataPackClass (RTTI name): DamageTrackingBehaviorClass's data
// on the game object (+0x1a0). 0x58 bytes: three ints and a
// std::unordered_map<int, float> (MSVC layout, 0x18-byte list nodes).
//
// Its destructor is not a standalone function: the compiler inlined it into
// GameObjectClass's destructor (0x1403893e0).
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/foundation/hash_map_layout.hpp"

class DamageTrackingDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866158;

    DamageTrackingDataPackClass();   // 0x140552220
    ~DamageTrackingDataPackClass();  // nonvirtual; originally inlined in GameObject teardown

    bool Save(ChunkWriterClass* writer) override;   // slot 0 (0x140552470)
    bool Load(ChunkReaderClass* reader) override;   // slot 1 (0x1405522b0)

    using DamageMap = foundation::HashMapLayout<std::int32_t, float>;
    using MapNode = DamageMap::Node;

    // Original names unknown; chunk 0 micro chunk ids in comments.
    std::int32_t Value_08;   // +0x08, id 1
    std::int32_t Value_0C;   // +0x0c, id 2
    DamageMap Damage;        // +0x10, chunk 4 (one chunk per entry: id 1 key, id 2 value)
    std::int32_t Value_50;   // +0x50, id 3 (constructed as -1)
};

static_assert(sizeof(DamageTrackingDataPackClass) == 0x58);
static_assert(offsetof(DamageTrackingDataPackClass, Value_08) == 0x08);
static_assert(offsetof(DamageTrackingDataPackClass, Value_0C) == 0x0c);
static_assert(offsetof(DamageTrackingDataPackClass, Damage) == 0x10);
static_assert(offsetof(DamageTrackingDataPackClass, Value_50) == 0x50);
