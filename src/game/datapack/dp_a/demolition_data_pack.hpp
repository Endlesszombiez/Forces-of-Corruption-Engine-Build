#pragma once
// DemolitionDataPackClass (RTTI name): DemolitionBehaviorClass's data on the
// game object (+0x188). 0x50 bytes. Save and Load bodies are the ones at
// 0x140551d60 and 0x140551cd0, registered under BombDataPackClass; the
// overrides here repeat the same code without registration.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class DemolitionDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899850;

    DemolitionDataPackClass();   // 0x140552830
    ~DemolitionDataPackClass();  // 0x140552870, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, shared with Bomb
    bool Load(ChunkReaderClass* reader) override;   // slot 1, shared with Bomb

    // Original names unknown; the constructor and destructor write all of
    // these, Save and Load do not touch them.
    std::uint64_t Field_08;   // +0x08, 0
    std::int32_t Field_10;    // +0x10, 0x3fffff
    std::uint64_t Field_18;   // +0x18, 0
    std::uint64_t Field_20;   // +0x20, 0
    std::int32_t Field_28;    // +0x28, 0
    std::uint64_t Field_30;   // +0x30, 0
    std::int32_t Field_38;    // +0x38, 1
    std::int32_t Field_3C;    // +0x3c, -1
    std::uint64_t Field_40;   // +0x40, 0
    std::uint64_t Field_48;   // +0x48, 0
};

static_assert(sizeof(DemolitionDataPackClass) == 0x50);
static_assert(offsetof(DemolitionDataPackClass, Field_08) == 0x08);
static_assert(offsetof(DemolitionDataPackClass, Field_10) == 0x10);
static_assert(offsetof(DemolitionDataPackClass, Field_18) == 0x18);
static_assert(offsetof(DemolitionDataPackClass, Field_20) == 0x20);
static_assert(offsetof(DemolitionDataPackClass, Field_28) == 0x28);
static_assert(offsetof(DemolitionDataPackClass, Field_30) == 0x30);
static_assert(offsetof(DemolitionDataPackClass, Field_38) == 0x38);
static_assert(offsetof(DemolitionDataPackClass, Field_3C) == 0x3c);
static_assert(offsetof(DemolitionDataPackClass, Field_40) == 0x40);
static_assert(offsetof(DemolitionDataPackClass, Field_48) == 0x48);
