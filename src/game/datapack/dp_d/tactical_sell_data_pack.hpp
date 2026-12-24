#pragma once
// TacticalSellDataPackClass (RTTI name): TacticalSellBehaviorClass's data on
// the game object. 0x10 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class TacticalSellDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408999d8;

    TacticalSellDataPackClass();   // 0x140561650
    // 0x140561670. Not virtual: the owner calls the data pack destructor directly.
    ~TacticalSellDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140561760
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140561690

    // Original name unknown. A saved 8-byte identity (chunk 1, micro chunk 0);
    // on load a non-zero value is queued for reference fixup.
    std::uint64_t Saved;   // +0x08
};

static_assert(sizeof(TacticalSellDataPackClass) == 0x10);
static_assert(offsetof(TacticalSellDataPackClass, Saved) == 0x08);
