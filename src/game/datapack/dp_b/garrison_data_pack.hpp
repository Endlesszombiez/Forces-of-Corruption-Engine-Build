#pragma once
// GarrisonDataPackClass (RTTI name): garrison behaviors' data on the game
// object (+0x210; GarrisonUnit/GarrisonVehicle/GarrisonHoverTransport share the
// creator 0x140443690). 0x38 bytes. Vtable 0x140899b18.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class GarrisonDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899b18;

    GarrisonDataPackClass();   // 0x140563b30
    ~GarrisonDataPackClass();  // 0x140563b80, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140563d30
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140563bb0

    // Original names unknown. All values are saved in chunk 0, micros 0 to 5.
    std::int32_t Field_08;        // +0x08 (micro 0)
    std::int32_t Field_0C;        // +0x0c, 0x3fffff at construction (micro 1)
    std::int32_t Values_10[3];    // +0x10, 12 bytes (micro 2)
    float Values_1C[5];           // +0x1c, 20 bytes (micro 3), 1.0 1.0 0 1.0 1.0 at construction
    std::int32_t Field_30;        // +0x30 (micro 4), -1 at construction
    std::int32_t Field_34;        // +0x34 (micro 5)
};

static_assert(sizeof(GarrisonDataPackClass) == 0x38);
static_assert(offsetof(GarrisonDataPackClass, Field_08) == 0x08);
static_assert(offsetof(GarrisonDataPackClass, Field_0C) == 0x0c);
static_assert(offsetof(GarrisonDataPackClass, Values_10) == 0x10);
static_assert(offsetof(GarrisonDataPackClass, Values_1C) == 0x1c);
static_assert(offsetof(GarrisonDataPackClass, Field_30) == 0x30);
static_assert(offsetof(GarrisonDataPackClass, Field_34) == 0x34);
