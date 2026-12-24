#pragma once
// TelekinesisDataPackClass (RTTI name): TelekinesisTargetBehaviorClass's data
// on the game object. 0x58 bytes. The original names are unknown; fields are
// 4-byte values, grouped by the micro chunk that saves them. Their types
// (int or float) are not determined, so they are declared as int32.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class TelekinesisDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899a08;

    TelekinesisDataPackClass();   // 0x140561a30
    // 0x140561a80. Not virtual. Resets the fields; frees nothing.
    ~TelekinesisDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140561d10
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140561ac0

    std::int32_t Value_08;   // +0x08, micro 0
    std::int32_t Value_0c;   // +0x0c, micro 1
    std::int32_t Value_10;   // +0x10, micro 1
    std::int32_t Value_14;   // +0x14, micro 1
    std::int32_t Value_18;   // +0x18, micro 2
    std::int32_t Value_1c;   // +0x1c, micro 2
    std::int32_t Value_20;   // +0x20, micro 2
    std::int32_t Value_24;   // +0x24, micro 3
    std::int32_t Value_28;   // +0x28, micro 4
    std::int32_t Value_2c;   // +0x2c, micro 4
    std::int32_t Value_30;   // +0x30, micro 4
    std::int32_t Value_34;   // +0x34, micro 5
    std::int32_t Value_38;   // +0x38, micro 5
    std::int32_t Value_3c;   // +0x3c, micro 5
    std::int32_t Value_40;   // +0x40, micro 6
    std::int32_t Value_44;   // +0x44, micro 7
    std::int32_t Value_48;   // +0x48, micro 8
    std::int32_t Value_4c;   // +0x4c, micro 9
    std::int32_t Value_50;   // +0x50, micro 10
};

static_assert(sizeof(TelekinesisDataPackClass) == 0x58);
static_assert(offsetof(TelekinesisDataPackClass, Value_08) == 0x08);
static_assert(offsetof(TelekinesisDataPackClass, Value_3c) == 0x3c);
static_assert(offsetof(TelekinesisDataPackClass, Value_40) == 0x40);
static_assert(offsetof(TelekinesisDataPackClass, Value_50) == 0x50);
