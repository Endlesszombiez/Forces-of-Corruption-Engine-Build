#pragma once
// CashPointDataPackClass (RTTI name): CashPointBehaviorClass's data on the
// game object (+0x198). 0x10 bytes. Save and Load are the CapturePoint bodies
// (0x140551e80 and 0x140551de0), registered under CapturePointDataPackClass;
// the overrides here repeat the same code without registration.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class CashPointDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899818;

    CashPointDataPackClass();   // 0x140551db0
    ~CashPointDataPackClass();  // 0x140551dd0, vtable write only, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, shared with CapturePoint
    bool Load(ChunkReaderClass* reader) override;   // slot 1, shared with CapturePoint

    // Original names unknown. Saved in chunk 1, micro chunks 0 and 1.
    std::int32_t Field_08;   // +0x08, 0xffffffff at construction
    std::int32_t Field_0C;   // +0x0c, 0 at construction
};

static_assert(sizeof(CashPointDataPackClass) == 0x10);
static_assert(offsetof(CashPointDataPackClass, Field_08) == 0x08);
static_assert(offsetof(CashPointDataPackClass, Field_0C) == 0x0c);
