#pragma once
// SpecialWeaponDataPackClass (RTTI name): SpecialWeaponBehaviorClass's data on
// the game object. 0x50 bytes. Original names unknown.
//
// Items (+0x30) is an embedded DynamicVectorClass of 8-byte saved identities.
// Its vtable is written by the constructor with the original vtable at
// 0x140800488; its elements are saved in chunk 0 / chunk 6 and queued for
// reference fixup on load.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/io/dynamic_vector.hpp"

class SpecialWeaponDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408756c0;
    static constexpr std::uintptr_t kItemsVTable = 0x140800488;

    SpecialWeaponDataPackClass();   // 0x140491410
    // 0x140491460. Not virtual. Resets the fields and destroys Items
    // (original tail-calls the vector destructor at 0x140046490).
    ~SpecialWeaponDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x1404917f0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140491530

    std::int32_t Value_08;   // +0x08, micro 0
    std::int32_t Value_0c;   // +0x0c, micro 1
    std::int32_t Value_10;   // +0x10, micro 2
    std::int32_t Value_14;   // +0x14, micro 3
    std::int32_t Value_18;   // +0x18, micro 4
    std::int32_t Value_1c;   // +0x1c, micro 5 (constructor value 0x3fffff)
    std::int32_t Value_20;   // +0x20, micro 8 (constructor value 1)
    std::int32_t Value_24;   // +0x24, micro 9
    std::uint8_t Flag_28;    // +0x28, not saved by the original
    DynamicVectorClass<std::uint64_t> Items;   // +0x30, chunk 0 / chunk 6 / micro 4 per element
    std::uint8_t Flag_48;    // +0x48, micro 7 (1 byte)
};

static_assert(sizeof(SpecialWeaponDataPackClass) == 0x50);
static_assert(offsetof(SpecialWeaponDataPackClass, Value_08) == 0x08);
static_assert(offsetof(SpecialWeaponDataPackClass, Value_24) == 0x24);
static_assert(offsetof(SpecialWeaponDataPackClass, Flag_28) == 0x28);
static_assert(offsetof(SpecialWeaponDataPackClass, Items) == 0x30);
static_assert(offsetof(SpecialWeaponDataPackClass, Flag_48) == 0x48);
