#pragma once
// AffectedByShieldDataPackClass (RTTI name): AffectedByShieldBehaviorClass's
// data on the game object (+0x170). 0x20 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class AffectedByShieldDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140891828;

    AffectedByShieldDataPackClass();   // 0x14053e0f0
    // 0x14053e110. Not virtual: GameObjectClass's destructor calls each data
    // pack's destructor directly.
    ~AffectedByShieldDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x14053e300
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x14053e1d0

    // Object pointer (+0x08). Saved as an identity in micro chunk 0; Load
    // queues it as a reference fixup, so it holds the saved identity until
    // the fixup resolves it.
    std::uint64_t Target;
    // +0x10: not written by the constructor, destructor, Save or Load.
    std::uint8_t Reserved_10[8];
    // +0x18: original name unknown; 0x3fffff when there is no target. Saved
    // in micro chunk 2 (4 bytes).
    std::int32_t Index;
};

static_assert(sizeof(AffectedByShieldDataPackClass) == 0x20);
static_assert(offsetof(AffectedByShieldDataPackClass, Target) == 0x08);
static_assert(offsetof(AffectedByShieldDataPackClass, Index) == 0x18);
