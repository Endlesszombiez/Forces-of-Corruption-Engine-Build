#pragma once
// InvulnerableDataPackClass (RTTI name): InvulnerableBehaviorClass's data on
// the game object (+0x1f8). 0x10 bytes. Vtable 0x140899c30.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class InvulnerableDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899c30;

    InvulnerableDataPackClass();   // 0x140565c90
    ~InvulnerableDataPackClass();  // 0x140565cb0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140565d70
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140565cd0

    // Original name unknown. Saved in chunk 1, micro 0.
    std::int32_t Field_08;   // +0x08, zero at construction and destruction
};

static_assert(sizeof(InvulnerableDataPackClass) == 0x10);
static_assert(offsetof(InvulnerableDataPackClass, Field_08) == 0x08);
