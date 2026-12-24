#pragma once
// InfectionDataPackClass (RTTI name): InfectionBehaviorClass's data on the game
// object (+0x218). 0x38 bytes. Vtable 0x140899b30.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class InfectionDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899b30;

    InfectionDataPackClass();   // 0x140563ea0
    ~InfectionDataPackClass();  // 0x140563ed0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140564060
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140563ee0

    // Original names unknown. All values are saved in chunk 0, micros 0 to 7.
    std::int32_t Field_08;        // +0x08 (micro 0)
    std::uint64_t Field_10;       // +0x10, 8 bytes (micro 1)
    std::int32_t Field_18;        // +0x18 (micro 2)
    std::int32_t Field_1C;        // +0x1c (micro 3)
    std::int32_t Field_20;        // +0x20 (micro 4)
    // +0x28: object found by the id saved in micro 5 (lookup 0x140407db0 in the
    // table at 0x140b2f020). Its +0x11c dword is written as micro 5 on save.
    void* Target_28;
    std::int32_t Field_30;        // +0x30 (micro 6)
    std::int32_t Field_34;        // +0x34 (micro 7), 0x3fffff at construction
};

static_assert(sizeof(InfectionDataPackClass) == 0x38);
static_assert(offsetof(InfectionDataPackClass, Field_08) == 0x08);
static_assert(offsetof(InfectionDataPackClass, Field_10) == 0x10);
static_assert(offsetof(InfectionDataPackClass, Field_18) == 0x18);
static_assert(offsetof(InfectionDataPackClass, Field_1C) == 0x1c);
static_assert(offsetof(InfectionDataPackClass, Field_20) == 0x20);
static_assert(offsetof(InfectionDataPackClass, Target_28) == 0x28);
static_assert(offsetof(InfectionDataPackClass, Field_30) == 0x30);
static_assert(offsetof(InfectionDataPackClass, Field_34) == 0x34);
