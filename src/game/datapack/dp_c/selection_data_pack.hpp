#pragma once
// SelectionDataPackClass (RTTI name): SelectBehaviorClass's data on the game
// object (+0xb0 per behavior_data.cpp). 0x68 bytes. Field names are unknown.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_c/dp_c_common.hpp"

class SelectionDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899918;

    SelectionDataPackClass();   // 0x14055be30
    // 0x14055be70. Not virtual: called directly by its owner.
    ~SelectionDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x14055bfe0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x14055bf50

    // Micro chunks are written directly in the caller's open chunk.
    bool Flag08;                               // micro 0, 1 byte
    // Five pointers released by the destructor (vtable slot 1 each, then null).
    ReferencedObjectClass* Object10;
    ReferencedObjectClass* Object18;
    ReferencedObjectClass* Object20;
    ReferencedObjectClass* Object28;
    ReferencedObjectClass* Object30;
    bool Flag38;                               // micro 1, 1 byte; set to true by the constructor
    std::wstring Text;                         // micro 2, wide string
    bool Flag60;                               // micro 3, 1 byte
};

static_assert(sizeof(SelectionDataPackClass) == 0x68);
static_assert(offsetof(SelectionDataPackClass, Flag08) == 0x08);
static_assert(offsetof(SelectionDataPackClass, Object10) == 0x10);
static_assert(offsetof(SelectionDataPackClass, Object30) == 0x30);
static_assert(offsetof(SelectionDataPackClass, Flag38) == 0x38);
static_assert(offsetof(SelectionDataPackClass, Text) == 0x40);
static_assert(offsetof(SelectionDataPackClass, Flag60) == 0x60);
