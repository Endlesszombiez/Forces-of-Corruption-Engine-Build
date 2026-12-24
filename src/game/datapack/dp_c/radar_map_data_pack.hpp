#pragma once
// RadarMapDataPackClass (RTTI name): 0x20 bytes. Field names are unknown.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"

class RadarMapDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140890fc8;

    RadarMapDataPackClass();   // 0x140532990
    // 0x1405329b0. Not virtual: called directly by its owner.
    ~RadarMapDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140532ac0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140532a00

    // +0x08: zeroed by the constructor; never saved or loaded here.
    bool Flag08;
    // +0x10: a pointer to a shared object. Save writes the dword at its +0x18.
    // The destructor releases a global reference when it is set.
    std::uint8_t* Target;
    // +0x18: loaded from chunk 0, micro 0 (see the quirk in Load).
    std::int32_t Value18;
};

static_assert(sizeof(RadarMapDataPackClass) == 0x20);
static_assert(offsetof(RadarMapDataPackClass, Flag08) == 0x08);
static_assert(offsetof(RadarMapDataPackClass, Target) == 0x10);
static_assert(offsetof(RadarMapDataPackClass, Value18) == 0x18);
