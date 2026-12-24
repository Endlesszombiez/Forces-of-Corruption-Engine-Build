#pragma once
// LureDataPackClass (RTTI name): LureBehaviorClass's data on the game object
// (+0x1d8 per behavior_data.cpp). 0x20 bytes. Field names are unknown.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class LureDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a2848;

    LureDataPackClass();   // 0x14058c460

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x14058c5b0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x14058c4a0

    // Top-level chunk 1 holds micro chunks 0..3.
    std::int32_t Value08;   // micro 1, +0x08
    std::int32_t Value0C;   // micro 0, +0x0c
    std::int32_t Value10;   // micro 2, +0x10
    // micro 3: 8 bytes; Load registers a fixup for it when nonzero.
    std::uint64_t Value18;  // +0x18
};

static_assert(sizeof(LureDataPackClass) == 0x20);
static_assert(offsetof(LureDataPackClass, Value08) == 0x08);
static_assert(offsetof(LureDataPackClass, Value0C) == 0x0c);
static_assert(offsetof(LureDataPackClass, Value10) == 0x10);
static_assert(offsetof(LureDataPackClass, Value18) == 0x18);

namespace datapack {
// Restore only the native concrete table; field reset ordering belongs to QQ.
void Install_Lure_Data_Table(void* data);
}
