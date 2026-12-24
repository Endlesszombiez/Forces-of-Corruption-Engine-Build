#pragma once
// LightEffectDataPackClass (RTTI name): LightEffectBehaviorClass's data on the
// game object. 0x40 bytes. Field names are unknown; they describe the chunks.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_c/dp_c_common.hpp"

class LightEffectDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087a1b8;

    LightEffectDataPackClass();   // 0x1404ee420
    // 0x1404ee450. Not virtual: GameObjectClass's destructor calls it directly.
    ~LightEffectDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x1404ee660
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1404ee470

    // Chunk 0: one dword.
    std::int32_t Value08;
    // Chunk 1: three dwords.
    std::int32_t Value0C;
    std::int32_t Value10;
    std::int32_t Value14;
    // Chunk 5: three dwords.
    std::int32_t Value18;
    std::int32_t Value1C;
    std::int32_t Value20;
    // Chunks 2, 3 and 4: one dword each.
    std::int32_t Value24;
    std::int32_t Value28;
    std::int32_t Value2C;
    // Chunk 6: a 64-bit value; Load registers a fixup for it when nonzero.
    std::uint64_t Value30;
    // Chunk 7: a pointer slot. Save writes its raw 8 bytes. Load reads 8 bytes
    // into it after releasing the old object, then registers a fixup if nonzero.
    ReferencedObjectClass* Object;
};

static_assert(sizeof(LightEffectDataPackClass) == 0x40);
static_assert(offsetof(LightEffectDataPackClass, Value08) == 0x08);
static_assert(offsetof(LightEffectDataPackClass, Value30) == 0x30);
static_assert(offsetof(LightEffectDataPackClass, Object) == 0x38);
