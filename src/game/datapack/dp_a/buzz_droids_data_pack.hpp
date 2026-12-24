#pragma once
// BuzzDroidsDataPackClass (RTTI name): BuzzDroidsBehaviorClass's data on the
// game object (+0x228). 0x40 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class BuzzDroidsDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899b70;

    BuzzDroidsDataPackClass();   // 0x1405645a0
    ~BuzzDroidsDataPackClass();  // 0x1405645f0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x1405647d0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140564610

    // Original names unknown.
    std::int32_t Field_08;   // +0x08, 0 at construction, saved in micro chunk 0
    std::int32_t Field_0C;   // +0x0c, 0, saved in micro chunk 1
    std::int32_t Field_10;   // +0x10, 0, saved in micro chunk 2
    // +0x18: SFX event reference embedded in this object. The constructor
    // registers it through 0x1404c3ee0 (which zeroes both words) and the
    // destructor unregisters it through 0x1404c47c0.
    std::uint64_t SfxResolved;   // +0x18, resolved value (not saved)
    // +0x20: the SFX event name, a NUL-terminated string. Saved in micro chunk 3.
    const char* SfxName;
    std::int32_t Field_28;   // +0x28, 0, saved in micro chunk 4
    std::int32_t Field_2C;   // +0x2c, 0, saved in micro chunk 5
    std::int32_t Field_30[3];   // +0x30, 12 bytes, saved in micro chunk 6
    // +0x3c: padding
};

static_assert(sizeof(BuzzDroidsDataPackClass) == 0x40);
static_assert(offsetof(BuzzDroidsDataPackClass, Field_08) == 0x08);
static_assert(offsetof(BuzzDroidsDataPackClass, Field_0C) == 0x0c);
static_assert(offsetof(BuzzDroidsDataPackClass, Field_10) == 0x10);
static_assert(offsetof(BuzzDroidsDataPackClass, SfxResolved) == 0x18);
static_assert(offsetof(BuzzDroidsDataPackClass, SfxName) == 0x20);
static_assert(offsetof(BuzzDroidsDataPackClass, Field_28) == 0x28);
static_assert(offsetof(BuzzDroidsDataPackClass, Field_2C) == 0x2c);
static_assert(offsetof(BuzzDroidsDataPackClass, Field_30) == 0x30);
