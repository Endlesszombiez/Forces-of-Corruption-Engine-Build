#pragma once
// AmbientSFXDataPackClass (RTTI name): AmbientSFXBehaviorClass's data on the
// game object (+0x128). 0x10 bytes.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class AmbientSFXDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408997e8;

    AmbientSFXDataPackClass();   // 0x140551b30
    // 0x140551b50. Not virtual: GameObjectClass's destructor calls each data
    // pack's destructor directly.
    ~AmbientSFXDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0
    bool Load(ChunkReaderClass* reader) override;   // slot 1

    // Original name unknown; saved in chunk 1, micro chunk 0.
    std::int32_t Value;   // +0x08
};

static_assert(sizeof(AmbientSFXDataPackClass) == 0x10);
static_assert(offsetof(AmbientSFXDataPackClass, Value) == 0x08);
