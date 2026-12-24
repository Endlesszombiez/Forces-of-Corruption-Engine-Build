#pragma once
// DynamicTransformDataPackClass (RTTI name): DynamicTransformBehaviorClass's
// data on the game object (+0x240). 0x60 bytes. Vtable 0x140899ba0.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class DynamicTransformDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899ba0;

    // 0x140564c20. Attachment replaces the first eight values with type data.
    DynamicTransformDataPackClass();
    // 0x140564cb0. Only restores the vtable; not virtual.
    ~DynamicTransformDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140564dc0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140564cc0

    // Original names unknown. All values are saved in chunk 0.
    float Values_08[14];       // +0x08, 0x38 bytes (micro 0)
    float Values_40[5];        // +0x40, 0x14 bytes (micro 1)
    std::int32_t Field_54;     // +0x54 (micro 2)
    std::uint8_t Field_58;     // +0x58 (micro 3)
};

static_assert(sizeof(DynamicTransformDataPackClass) == 0x60);
static_assert(offsetof(DynamicTransformDataPackClass, Values_08) == 0x08);
static_assert(offsetof(DynamicTransformDataPackClass, Values_40) == 0x40);
static_assert(offsetof(DynamicTransformDataPackClass, Field_54) == 0x54);
static_assert(offsetof(DynamicTransformDataPackClass, Field_58) == 0x58);
