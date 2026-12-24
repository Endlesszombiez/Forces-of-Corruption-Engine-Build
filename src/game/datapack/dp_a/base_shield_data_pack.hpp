#pragma once
// BaseShieldDataPackClass (RTTI name): BaseShieldBehaviorClass's data on the
// game object (+0x1c8). 0x18 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class BaseShieldDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899ae0;

    BaseShieldDataPackClass();   // 0x140563580
    ~BaseShieldDataPackClass();  // 0x1405635a0, vtable write only, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140563660
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1405635b0

    // Original names unknown. Saved in chunk 0, micro chunks 1, 2 and 3.
    std::int32_t Field_08;   // +0x08
    std::uint8_t Field_0C;   // +0x0c
    std::int32_t Field_10;   // +0x10
};

static_assert(sizeof(BaseShieldDataPackClass) == 0x18);
static_assert(offsetof(BaseShieldDataPackClass, Field_08) == 0x08);
static_assert(offsetof(BaseShieldDataPackClass, Field_0C) == 0x0c);
static_assert(offsetof(BaseShieldDataPackClass, Field_10) == 0x10);
