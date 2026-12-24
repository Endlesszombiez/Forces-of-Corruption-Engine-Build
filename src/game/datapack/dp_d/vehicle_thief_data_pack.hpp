#pragma once
// VehicleThiefDataPackClass (RTTI name): VehicleThiefBehaviorClass's data on
// the game object. 0x18 bytes. Original names unknown; fields are 4-byte
// values saved in chunk 1, micro chunks 0-3.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class VehicleThiefDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899a28;

    VehicleThiefDataPackClass();   // 0x140562010
    // 0x140562040. Not virtual. Resets the fields; frees nothing.
    ~VehicleThiefDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140562160
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140562070

    std::int32_t Value_08;   // +0x08, micro 0
    std::int32_t Value_0c;   // +0x0c, micro 1
    std::int32_t Value_10;   // +0x10, micro 2 (constructor value 0x3fffff)
    std::int32_t Value_14;   // +0x14, micro 3 (constructor value -1)
};

static_assert(sizeof(VehicleThiefDataPackClass) == 0x18);
static_assert(offsetof(VehicleThiefDataPackClass, Value_08) == 0x08);
static_assert(offsetof(VehicleThiefDataPackClass, Value_0c) == 0x0c);
static_assert(offsetof(VehicleThiefDataPackClass, Value_10) == 0x10);
static_assert(offsetof(VehicleThiefDataPackClass, Value_14) == 0x14);
