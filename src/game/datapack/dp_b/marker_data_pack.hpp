#pragma once
// MarkerDataPackClass (RTTI name): MarkerBehaviorClass's data on the game
// object (+0x1b8). 0x28 bytes: a vtable and one std::string. Vtable 0x140899a60.
// Save and Load are the same bodies as HintDataPackClass (shared2 slots, which
// are registered under Hint), so they are declared here without registration.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/datapack/base_data_pack.hpp"

class MarkerDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899a60;

    MarkerDataPackClass();    // 0x1405628b0
    ~MarkerDataPackClass();   // 0x1405628d0, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x1404ee370 (shared with Hint)
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1404ee2e0 (shared with Hint)

    std::string Name;   // +0x08, 0x20 bytes
};

static_assert(sizeof(MarkerDataPackClass) == 0x28);
static_assert(offsetof(MarkerDataPackClass, Name) == 0x08);
