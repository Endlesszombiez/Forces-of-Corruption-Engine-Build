#pragma once
// CorruptSystemsDataPackClass (RTTI name): CorruptSystemsBehaviorClass's data
// on the game object (+0x230). 0x18 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class CorruptSystemsDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899b88;

    CorruptSystemsDataPackClass();   // 0x1405649f0
    ~CorruptSystemsDataPackClass();  // 0x140564a10, vtable write only, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140564b10
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140564a20

    // Original names unknown. Saved in chunk 0, micro chunks 0..3 (4 bytes each).
    std::int32_t Field_08;   // +0x08, 0 at construction
    std::int32_t Field_0C;   // +0x0c, 0x3fffff at construction
    std::int32_t Field_10;   // +0x10, 0 at construction
    std::int32_t Field_14;   // +0x14, 0 at construction
};

static_assert(sizeof(CorruptSystemsDataPackClass) == 0x18);
static_assert(offsetof(CorruptSystemsDataPackClass, Field_08) == 0x08);
static_assert(offsetof(CorruptSystemsDataPackClass, Field_0C) == 0x0c);
static_assert(offsetof(CorruptSystemsDataPackClass, Field_10) == 0x10);
static_assert(offsetof(CorruptSystemsDataPackClass, Field_14) == 0x14);
