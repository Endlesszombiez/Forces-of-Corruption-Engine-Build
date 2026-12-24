#pragma once
// CapturePointDataPackClass (RTTI name): CapturePointBehaviorClass's data on
// the game object (+0x1e0). 0x10 bytes. Save and Load are shared with
// CashPointDataPackClass (bodies at 0x140551e80 and 0x140551de0); they are
// registered here only.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class CapturePointDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899a78;

    CapturePointDataPackClass();   // 0x140562940
    ~CapturePointDataPackClass();  // 0x140562960, vtable write only, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140551e80 (shared)
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140551de0 (shared)

    // Original names unknown. Saved in chunk 1, micro chunks 0 and 1.
    std::int32_t Field_08;   // +0x08, 0xffffffff at construction
    std::int32_t Field_0C;   // +0x0c, 0 at construction
};

static_assert(sizeof(CapturePointDataPackClass) == 0x10);
static_assert(offsetof(CapturePointDataPackClass, Field_08) == 0x08);
static_assert(offsetof(CapturePointDataPackClass, Field_0C) == 0x0c);
