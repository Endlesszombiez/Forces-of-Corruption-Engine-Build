#pragma once
// AbilityCountdownDataPackClass (RTTI name): AbilityCountdownBehaviorClass's
// data on the game object (+0x1e8). 0x2c8 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class AbilityCountdownDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899a90;

    AbilityCountdownDataPackClass();   // 0x140562970
    ~AbilityCountdownDataPackClass();  // 0x1405629b0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140562d30
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1405629f0

    // Three 77-entry tables. The constructor and destructor zero
    // Table_08 through Table_270 (0x2b5 bytes from +0x08); the three bytes
    // at +0x2bd are not touched. Original names unknown.
    std::int32_t Table_08[77];     // +0x08, saved in chunk 2 (micro chunk 0 each)
    std::int32_t Table_13C[77];    // +0x13c, saved in chunk 2 (after Table_08), chunk 3
    std::uint8_t Table_270[77];    // +0x270, saved in chunk 2 (after Table_13C), chunk 3, chunk 4
    std::uint8_t Padding_2BD[3];   // +0x2bd
    std::int32_t Value;            // +0x2c0, saved in chunk 0, micro chunk 1
};

static_assert(sizeof(AbilityCountdownDataPackClass) == 0x2c8);
static_assert(offsetof(AbilityCountdownDataPackClass, Table_08) == 0x08);
static_assert(offsetof(AbilityCountdownDataPackClass, Table_13C) == 0x13c);
static_assert(offsetof(AbilityCountdownDataPackClass, Table_270) == 0x270);
static_assert(offsetof(AbilityCountdownDataPackClass, Value) == 0x2c0);
