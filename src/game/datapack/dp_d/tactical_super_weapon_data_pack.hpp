#pragma once
// TacticalSuperWeaponDataPackClass (RTTI name): TacticalSuperWeaponBehaviorClass's
// data on the game object. 0x58 bytes. Field names are descriptive only; the
// original names are unknown.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class TacticalSuperWeaponDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899a40;

    TacticalSuperWeaponDataPackClass();   // 0x140562270
    // 0x1405622e0. Not virtual. Resets the fields; frees nothing.
    ~TacticalSuperWeaponDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x1405625a0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140562320

    std::uint8_t Flag_08;          // +0x08, chunk 1 micro 0 (1 byte)
    std::uint64_t Saved_10;        // +0x10, micro 1 (8 bytes), resolved by fix-up on load
    // +0x18 is a game object pointer. It is saved as the object's int id at
    // +0x11c (0 when null) and restored through the id pool at 0x140b2f020.
    void* Target_18;
    std::int32_t Value_20;         // +0x20, micro 2
    std::int32_t Value_24;         // +0x24, micro 3
    std::int32_t Value_28;         // +0x28, micro 4
    std::int32_t Value_2c;         // +0x2c, micro 5
    std::int32_t Value_30;         // +0x30, micro 6
    float Float_34;                // +0x34, micro 7 (three floats in one micro chunk)
    float Float_38;                // +0x38
    float Float_3c;                // +0x3c
    float Float_40;                // +0x40, micro 8 (three floats in one micro chunk)
    float Float_44;                // +0x44
    float Float_48;                // +0x48
    std::int32_t Value_4c;         // +0x4c, micro 10
    float Value_50;                // +0x50, micro 11
    std::uint8_t Flag_54;          // +0x54, micro 12 (1 byte)
};

static_assert(sizeof(TacticalSuperWeaponDataPackClass) == 0x58);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Flag_08) == 0x08);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Saved_10) == 0x10);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Target_18) == 0x18);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Value_20) == 0x20);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Value_30) == 0x30);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Float_34) == 0x34);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Float_48) == 0x48);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Value_4c) == 0x4c);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Value_50) == 0x50);
static_assert(offsetof(TacticalSuperWeaponDataPackClass, Flag_54) == 0x54);
