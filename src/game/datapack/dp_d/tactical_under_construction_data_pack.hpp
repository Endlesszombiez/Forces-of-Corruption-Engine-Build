#pragma once
// TacticalUnderConstructionDataPackClass (RTTI name): data of
// TacticalUnderConstructionBehaviorClass on the game object. 0x20 bytes; the
// bytes at +0x1c are padding that neither the constructor nor Save touches.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class TacticalUnderConstructionDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408999f0;

    TacticalUnderConstructionDataPackClass();   // 0x1405617e0
    // 0x140561800. Not virtual. Resets the fields; frees nothing.
    ~TacticalUnderConstructionDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140561920
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140561820

    // Original names unknown. Micro chunk 0 holds an 8-byte identity that is
    // queued for reference fixup on load when non-zero; micro chunks 1-3 hold
    // 4-byte values whose load results are discarded by the original.
    std::uint64_t Saved_08;   // +0x08
    std::int32_t Value_10;    // +0x10
    std::int32_t Value_14;    // +0x14
    std::int32_t Value_18;    // +0x18
};

static_assert(sizeof(TacticalUnderConstructionDataPackClass) == 0x20);
static_assert(offsetof(TacticalUnderConstructionDataPackClass, Saved_08) == 0x08);
static_assert(offsetof(TacticalUnderConstructionDataPackClass, Value_10) == 0x10);
static_assert(offsetof(TacticalUnderConstructionDataPackClass, Value_14) == 0x14);
static_assert(offsetof(TacticalUnderConstructionDataPackClass, Value_18) == 0x18);
