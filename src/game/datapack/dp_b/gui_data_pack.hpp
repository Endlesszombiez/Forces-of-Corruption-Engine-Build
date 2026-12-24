#pragma once
// GUIDataPackClass (RTTI name): data of SetGUIIndexEventClass (slot 4, an
// event, not a behavior) on the game object (+0x1b0). 0x38 bytes. Vtable
// 0x140899bb8.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class GUIDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899bb8;

    GUIDataPackClass();   // 0x140564ed0
    // 0x140564f00. Not virtual: the owner's destructor calls it directly.
    ~GUIDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140564f80
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140564f10

    // Original names unknown. Saved as flat micro chunks (no outer chunk).
    std::int32_t Field_08;        // +0x08, -1 at construction (micro 0)
    float Field_0C;               // +0x0c, 1.0 at construction; not saved
    std::int32_t Field_10;        // +0x10, zero at construction; not saved
    std::int32_t Field_14;        // +0x14, zero at construction; not saved
    std::int32_t Field_18;        // +0x18, zero at construction; not saved
    std::int32_t Field_1C;        // +0x1c, zero at construction; not saved
    std::int32_t Field_20;        // +0x20, not set by the constructor
    std::int32_t Field_24;        // +0x24, not set by the constructor
    std::int32_t Field_28;        // +0x28, not set by the constructor
    std::int32_t Field_2C;        // +0x2c, zero at construction; not saved
    // +0x30: the constructor writes 0x01000000; byte +0x32 is micro 1 (one byte).
    std::uint8_t Bytes_30[4];
    std::uint8_t Unused_34[4];    // +0x34, never touched
};

static_assert(sizeof(GUIDataPackClass) == 0x38);
static_assert(offsetof(GUIDataPackClass, Field_08) == 0x08);
static_assert(offsetof(GUIDataPackClass, Field_0C) == 0x0c);
static_assert(offsetof(GUIDataPackClass, Field_2C) == 0x2c);
static_assert(offsetof(GUIDataPackClass, Bytes_30) == 0x30);

class GameObjectClass;
namespace game { void Set_Object_GUI_State(GameObjectClass*, std::int32_t); }
