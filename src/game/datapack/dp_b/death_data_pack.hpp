#pragma once
// DeathDataPackClass (RTTI name): DeathBehaviorClass's data on the game object
// (+0x1d0). 0x48 bytes. Vtable 0x1408a2830.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_b/spline_handle.hpp"

class DeathDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a2830;

    DeathDataPackClass();   // 0x14058bfb0
    // 0x14058c000. Not virtual: GameObjectClass's destructor calls it directly.
    ~DeathDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x14058c240
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x14058c030

    // Original names unknown. Five floats: 1, 1, 0, 1, 1 at construction (micro 0).
    float Values[5];                 // +0x08
    std::int32_t Field_1C;           // +0x1c, -1 at construction (micro 1)
    SplineClass* Path;               // +0x20, ref-counted spline of points (micro 3)
    std::int32_t Field_28;           // +0x28 (micro 4)
    std::int32_t Field_2C;           // +0x2c (micro 5)
    std::int32_t Field_30;           // +0x30 (micro 7)
    std::uint8_t Field_34;           // +0x34 (micro 6)
    std::int32_t Field_38;           // +0x38 (micro 2)
    std::int32_t Field_3C;           // +0x3c (micro 2)
    std::int32_t Field_40;           // +0x40 (micro 2)
};

static_assert(sizeof(DeathDataPackClass) == 0x48);
static_assert(offsetof(DeathDataPackClass, Values) == 0x08);
static_assert(offsetof(DeathDataPackClass, Field_1C) == 0x1c);
static_assert(offsetof(DeathDataPackClass, Path) == 0x20);
static_assert(offsetof(DeathDataPackClass, Field_28) == 0x28);
static_assert(offsetof(DeathDataPackClass, Field_2C) == 0x2c);
static_assert(offsetof(DeathDataPackClass, Field_30) == 0x30);
static_assert(offsetof(DeathDataPackClass, Field_34) == 0x34);
static_assert(offsetof(DeathDataPackClass, Field_38) == 0x38);
static_assert(offsetof(DeathDataPackClass, Field_3C) == 0x3c);
static_assert(offsetof(DeathDataPackClass, Field_40) == 0x40);
