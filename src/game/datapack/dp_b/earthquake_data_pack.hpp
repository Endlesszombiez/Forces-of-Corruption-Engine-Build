#pragma once
// EarthquakeDataPackClass (RTTI name): EarthquakeTargetBehaviorClass's data on
// the game object (+0x168). 0x58 bytes. Vtable 0x140899af8.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class EarthquakeDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899af8;

    EarthquakeDataPackClass();   // 0x140563740
    // 0x140563790. Not virtual: GameObjectClass's destructor calls it directly.
    ~EarthquakeDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140563940
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1405637d0

    // Original names unknown. All values are saved in chunk 1.
    std::int32_t Field_08;     // +0x08 (micro 0)
    std::uint8_t Unused_0C[4]; // +0x0c, zero at construction, never saved
    float Values_10[3];        // +0x10, +0x14, +0x18 (micro 1, three reads)
    std::int32_t Field_1C;     // +0x1c (micro 3)
    std::uint8_t Unused_20[0x20];   // +0x20..+0x3f, zero at construction, never saved
    std::int32_t Field_40;     // +0x40 (micro 4)
    std::int32_t Field_44;     // +0x44 (micro 5)
    std::int32_t Field_48;     // +0x48 (micro 6)
    std::int32_t Field_4C;     // +0x4c (micro 7), 0x3fffff at construction
    std::int32_t Field_50;     // +0x50 (micro 8), 0x3fffff at construction
};

static_assert(sizeof(EarthquakeDataPackClass) == 0x58);
static_assert(offsetof(EarthquakeDataPackClass, Field_08) == 0x08);
static_assert(offsetof(EarthquakeDataPackClass, Values_10) == 0x10);
static_assert(offsetof(EarthquakeDataPackClass, Field_1C) == 0x1c);
static_assert(offsetof(EarthquakeDataPackClass, Field_40) == 0x40);
static_assert(offsetof(EarthquakeDataPackClass, Field_44) == 0x44);
static_assert(offsetof(EarthquakeDataPackClass, Field_48) == 0x48);
static_assert(offsetof(EarthquakeDataPackClass, Field_4C) == 0x4c);
static_assert(offsetof(EarthquakeDataPackClass, Field_50) == 0x50);
