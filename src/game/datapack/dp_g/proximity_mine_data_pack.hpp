#pragma once
// ProximityMineDataPackClass; RTTI vtable0x140899b50, GameObject+0x220.
#include <cstddef>
#include <cstdint>
#include "game/datapack/base_data_pack.hpp"

class ProximityMineDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899b50;
    ProximityMineDataPackClass(); // Compatibility ctor entry registered by leaf_ab.
    ~ProximityMineDataPackClass();
    bool Save(ChunkWriterClass* writer) override;
    bool Load(ChunkReaderClass* reader) override;
    std::int32_t Value08, Value0c;
    std::uint64_t SfxResolved;
    const char* SfxName;
    std::int32_t Value20;
};
static_assert(sizeof(ProximityMineDataPackClass) == 0x28);
static_assert(offsetof(ProximityMineDataPackClass, Value08) == 8);
static_assert(offsetof(ProximityMineDataPackClass, Value0c) == 0xc);
static_assert(offsetof(ProximityMineDataPackClass, SfxResolved) == 0x10);
static_assert(offsetof(ProximityMineDataPackClass, SfxName) == 0x18);
static_assert(offsetof(ProximityMineDataPackClass, Value20) == 0x20);
